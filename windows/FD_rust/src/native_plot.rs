//! Native GDI renderer for the FD feedback graph. Values are already in plot units.
use std::ptr::null_mut;
use windows_sys::Win32::Foundation::{POINT, RECT};
use windows_sys::Win32::Graphics::Gdi::*;

#[derive(Clone)]
pub struct PlotSample {
    /// Position, target, torque, speed, current, temperature, voltage, goal speed.
    pub values: [f64; 8],
}

// COLORREF is 0x00BBGGRR. These are the eight colors in FD 1.9.8.5 (0x4141e0).
const COLORS: [u32; 8] = [
    0, 0xff0000, 0x0000ff, 0x00ff00, 0xffff00, 0x008080, 0x800080, 0x00ffff,
];
// Original overpainting order, expressed in PlotSample order.
const PAINT_ORDER: [usize; 8] = [0, 2, 3, 1, 7, 4, 6, 5];

struct Geometry {
    rect: RECT,
    scale_y: f32,
}
impl Geometry {
    fn new(rect: RECT) -> Option<Self> {
        if rect.right <= rect.left || rect.bottom <= rect.top {
            return None;
        }
        Some(Self {
            rect,
            scale_y: (f64::from(rect.bottom - rect.top) / 4400.) as f32,
        })
    }
    fn y(&self, value: f64) -> f64 {
        f64::from(self.rect.bottom - 25) - (value * f64::from(self.scale_y)).trunc()
    }
    fn step(&self, scale: usize) -> f64 {
        scale.max(1) as f64
    }
    fn x(&self, age: usize, offset: usize, scale: usize) -> f64 {
        f64::from(self.rect.right) + offset as f64 - age as f64 * self.step(scale)
    }
    fn visible_ages(&self, len: usize, offset: usize, scale: usize) -> std::ops::Range<usize> {
        let first = (offset / scale.max(1)).saturating_sub(1).min(len);
        let width = f64::from(self.rect.right - self.rect.left);
        let count = (width / self.step(scale)).ceil() as usize;
        first..first.saturating_add(count).saturating_add(4).min(len)
    }
    fn grid_step(&self) -> i32 {
        (f64::from(self.scale_y) * 400.) as i32
    }
    fn font_height(&self, dpi: i32) -> i32 {
        let decipoints = (f64::from(self.scale_y) * 300. * 4.) as i32;
        ((i64::from(decipoints) * i64::from(dpi) + 360) / 720).max(1) as i32
    }
}
struct OwnedDc(HDC);
impl Drop for OwnedDc {
    fn drop(&mut self) {
        unsafe {
            DeleteDC(self.0);
        }
    }
}

struct SavedDc(HDC, i32);
impl Drop for SavedDc {
    fn drop(&mut self) {
        unsafe {
            RestoreDC(self.0, self.1);
        }
    }
}
struct SelectedObject {
    dc: HDC,
    object: HGDIOBJ,
    previous: HGDIOBJ,
}
impl SelectedObject {
    unsafe fn new(dc: HDC, object: HGDIOBJ) -> Option<Self> {
        if object.is_null() {
            return None;
        }
        let previous = SelectObject(dc, object);
        if previous.is_null() || previous as usize == usize::MAX {
            DeleteObject(object);
            return None;
        }
        Some(Self {
            dc,
            object,
            previous,
        })
    }
}
impl Drop for SelectedObject {
    fn drop(&mut self) {
        unsafe {
            SelectObject(self.dc, self.previous);
            DeleteObject(self.object);
        }
    }
}

/// Draw the default position scale (1). Samples must be ordered oldest to newest.
/// `scale` is the original horizontal step in 0.1 mm logical units, default 8.
/// `offset` is a positive horizontal translation in the same units, default 0.
/// Each nonzero `upper`/`lower` draws a pair of symmetric reference lines.
///
/// # Safety
/// `hdc` must be a valid, exclusively accessed GDI drawing context. `rect` is in
/// client pixels. The caller owns the DC and its bitmap; neither is deleted.
#[allow(clippy::too_many_arguments)]
pub unsafe fn draw(
    hdc: HDC,
    rect: RECT,
    samples: &[PlotSample],
    enabled: &[bool; 8],
    offset: usize,
    scale: usize,
    upper: i32,
    lower: i32,
) {
    draw_with_position_scale(hdc, rect, samples, enabled, offset, scale, upper, lower, 1);
}

/// As `draw`, but left-axis labels are divided by the device's position scale.
/// Samples remain pre-scaled: this argument changes labels only.
///
/// # Safety
/// The same GDI context requirements as `draw` apply.
#[allow(clippy::too_many_arguments)]
pub unsafe fn draw_with_position_scale(
    hdc: HDC,
    rect: RECT,
    samples: &[PlotSample],
    enabled: &[bool; 8],
    offset: usize,
    scale: usize,
    upper: i32,
    lower: i32,
    position_scale: i32,
) {
    if hdc.is_null() {
        return;
    }
    let width = rect.right.saturating_sub(rect.left);
    let height = rect.bottom.saturating_sub(rect.top);
    if width <= 0 || height <= 0 {
        return;
    }
    let saved = SaveDC(hdc);
    if saved == 0 {
        return;
    }
    let _restore = SavedDc(hdc, saved);
    SetMapMode(hdc, MM_LOMETRIC);
    SetWindowOrgEx(hdc, 0, 0, null_mut());
    SetViewportOrgEx(hdc, 0, 0, null_mut());
    let mut size = POINT {
        x: width,
        y: height,
    };
    if DPtoLP(hdc, &mut size, 1) == 0 {
        return;
    }
    let canvas_rect = RECT {
        left: 0,
        top: 0,
        right: size.x,
        bottom: size.y.saturating_neg(),
    };
    let Some(g) = Geometry::new(canvas_rect) else {
        return;
    };
    SetMapMode(hdc, MM_TEXT);
    IntersectClipRect(hdc, rect.left, rect.top, rect.right, rect.bottom);
    // Present only the completed memory bitmap; clearing the output first flashes white.
    let memory = OwnedDc(CreateCompatibleDC(hdc));
    if memory.0.is_null() {
        FillRect(hdc, &rect, GetStockObject(WHITE_BRUSH));
        return;
    }
    let Some(_bitmap) = SelectedObject::new(
        memory.0,
        CreateCompatibleBitmap(hdc, g.rect.right, g.rect.bottom),
    ) else {
        FillRect(hdc, &rect, GetStockObject(WHITE_BRUSH));
        return;
    };
    render(
        memory.0,
        &g,
        samples,
        enabled,
        offset,
        scale,
        upper,
        lower,
        position_scale,
    );
    SetStretchBltMode(hdc, HALFTONE);
    SetBrushOrgEx(hdc, 0, 0, null_mut());
    if StretchBlt(
        hdc,
        rect.left,
        rect.top,
        width,
        height,
        memory.0,
        0,
        0,
        g.rect.right,
        g.rect.bottom,
        SRCCOPY,
    ) == 0
    {
        FillRect(hdc, &rect, GetStockObject(WHITE_BRUSH));
    }
}

#[allow(clippy::too_many_arguments)]
unsafe fn render(
    hdc: HDC,
    g: &Geometry,
    samples: &[PlotSample],
    enabled: &[bool; 8],
    offset: usize,
    scale: usize,
    upper: i32,
    lower: i32,
    position_scale: i32,
) {
    let rect = g.rect;
    FillRect(hdc, &rect, GetStockObject(WHITE_BRUSH));
    SetBkMode(hdc, OPAQUE as i32);
    SetBkColor(hdc, 0xffffff);
    SetTextColor(hdc, 0);
    SetTextAlign(hdc, TA_LEFT | TA_TOP | TA_NOUPDATECP);
    // 0x4132a0 stores decipoints=int(scale_y*300*4); CreatePointFont converts
    // those to pixels on the large memory bitmap, not the display bitmap.
    let font_name: Vec<u16> = "Arial\0".encode_utf16().collect();
    let font = SelectedObject::new(
        hdc,
        CreateFontW(
            -g.font_height(GetDeviceCaps(hdc, LOGPIXELSY as i32)),
            0,
            0,
            0,
            FW_NORMAL as i32,
            0,
            0,
            0,
            DEFAULT_CHARSET as u32,
            OUT_DEFAULT_PRECIS as u32,
            CLIP_DEFAULT_PRECIS as u32,
            DEFAULT_QUALITY as u32,
            DEFAULT_PITCH as u32,
            font_name.as_ptr(),
        ),
    );
    if font.is_none() {
        SelectObject(hdc, GetStockObject(DEFAULT_GUI_FONT));
    }
    if let Some(_pen) = SelectedObject::new(hdc, CreatePen(PS_DASH, 1, 0)) {
        let step_y = g.grid_step().max(1);
        let mut row = 0;
        let mut tick = 0;
        while row < rect.bottom {
            let y = rect.bottom - 25 - row;
            MoveToEx(hdc, 0, y, null_mut());
            LineTo(hdc, rect.right, y);
            text(
                hdc,
                &(tick * 400 / position_scale.max(1)).to_string(),
                0,
                y - 25,
            );
            text(
                hdc,
                &((tick * 400 - 2000) / 2).to_string(),
                rect.right - 70,
                y - 25,
            );
            row += step_y;
            tick += 1;
        }
        let step_x = g.step(scale) * 10.;
        for column in 0..(f64::from(rect.right) / step_x).ceil() as usize {
            let x = (f64::from(rect.right) - column as f64 * step_x) as i32;
            MoveToEx(hdc, x, 0, null_mut());
            LineTo(hdc, x, rect.bottom);
        }
    }
    if upper != 0 || lower != 0 {
        if let Some(_pen) = SelectedObject::new(hdc, CreatePen(PS_SOLID, 5, 0xff00ff)) {
            for value in [upper, lower]
                .into_iter()
                .map(|v| v as i16)
                .filter(|v| *v != 0)
            {
                // The edit handlers narrow to signed 16 bits before installing both signs.

                for signed in [value, value.wrapping_neg()] {
                    let y = g.y(2000. + 2. * f64::from(signed));
                    segment(
                        hdc,
                        rect,
                        (f64::from(rect.left), y),
                        (f64::from(rect.right - 1), y),
                    );
                }
            }
        }
    }
    let ages = g.visible_ages(samples.len(), offset, scale);
    for channel in PAINT_ORDER {
        if !enabled[channel] {
            continue;
        }
        let Some(_pen) = SelectedObject::new(hdc, CreatePen(PS_SOLID, 3, COLORS[channel])) else {
            continue;
        };
        let mut previous = None;
        for age in ages.clone() {
            let value = samples[samples.len() - 1 - age].values[channel];
            let point = (g.x(age, offset, scale), g.y(value));
            if !point.0.is_finite() || !point.1.is_finite() {
                previous = None;
                continue;
            }
            if let Some((start, prior_value)) = previous {
                if crate::plot_continuity::connect(channel, prior_value, value) {
                    segment(hdc, rect, start, point);
                }
            }
            previous = Some((point, value));
        }
    }
}

unsafe fn text(hdc: HDC, value: &str, x: i32, y: i32) {
    let wide: Vec<u16> = value.encode_utf16().collect();
    TextOutW(hdc, x, y, wide.as_ptr(), wide.len() as i32);
}

// Clip before converting to GDI integers, so an out-of-range sample never wraps
// around the graph. A missing/NaN sample is handled as a gap by the caller.
fn clip(rect: RECT, a: (f64, f64), b: (f64, f64)) -> Option<(POINT, POINT)> {
    let (dx, dy) = (b.0 - a.0, b.1 - a.1);
    if ![a.0, a.1, b.0, b.1, dx, dy].iter().all(|v| v.is_finite()) {
        return None;
    }
    let (mut enter, mut leave) = (0_f64, 1_f64);
    for (p, q) in [
        (-dx, a.0 - f64::from(rect.left)),
        (dx, f64::from(rect.right - 1) - a.0),
        (-dy, a.1 - f64::from(rect.top)),
        (dy, f64::from(rect.bottom - 1) - a.1),
    ] {
        if p == 0. {
            if q < 0. {
                return None;
            }
        } else if p < 0. {
            enter = enter.max(q / p);
        } else {
            leave = leave.min(q / p);
        }
        if enter > leave {
            return None;
        }
    }
    let point = |t: f64| POINT {
        x: (a.0 + t * dx)
            .round()
            .clamp(f64::from(rect.left), f64::from(rect.right - 1)) as i32,
        y: (a.1 + t * dy)
            .round()
            .clamp(f64::from(rect.top), f64::from(rect.bottom - 1)) as i32,
    };
    Some((point(enter), point(leave)))
}
unsafe fn segment(hdc: HDC, rect: RECT, a: (f64, f64), b: (f64, f64)) {
    if let Some((a, b)) = clip(rect, a, b) {
        MoveToEx(hdc, a.x, a.y, null_mut());
        LineTo(hdc, b.x, b.y);
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    #[test]
    fn original_coordinates_font_and_history_window() {
        let g = Geometry::new(RECT {
            left: 0,
            top: 0,
            right: 1574,
            bottom: 804,
        })
        .unwrap();
        assert_eq!(g.y(0.), 779.);
        assert_eq!(g.y(4000.), 49.);
        assert_eq!(g.grid_step(), 73);
        assert_eq!(g.font_height(96), 29);
        assert_eq!(g.step(8) * 10., 80.);
        assert_eq!(g.x(10, 80, 8), 1574.);
        let ages = g.visible_ages(1000, 800, 8);
        assert_eq!(ages.start, 99);
        assert!(g.x(ages.start, 800, 8) > 1574.);
        assert!(g.x(ages.end - 1, 800, 8) < 0.);
        assert!(g.visible_ages(1, usize::MAX, 1).is_empty());
        assert!(Geometry::new(RECT {
            left: 0,
            top: 0,
            right: 0,
            bottom: 0
        })
        .is_none());
    }
    #[test]
    fn clipping_retains_crossing_segment_and_rejects_missing_data() {
        let r = RECT {
            left: 0,
            top: 0,
            right: 100,
            bottom: 100,
        };
        let (a, b) = clip(r, (-100., -100.), (200., 200.)).unwrap();
        assert_eq!((a.x, a.y, b.x, b.y), (0, 0, 99, 99));
        assert!(clip(r, (1., -10.), (90., -10.)).is_none());
        assert!(clip(r, (f64::NAN, 1.), (90., 50.)).is_none());
        assert!(clip(r, (1., 1.), (90., f64::INFINITY)).is_none());
    }
    unsafe fn bitmap(dc: HDC, width: i32, height: i32) -> (HGDIOBJ, HGDIOBJ) {
        let mut info: BITMAPINFO = std::mem::zeroed();
        info.bmiHeader.biSize = std::mem::size_of::<BITMAPINFOHEADER>() as u32;
        info.bmiHeader.biWidth = width;
        info.bmiHeader.biHeight = -height;
        info.bmiHeader.biPlanes = 1;
        info.bmiHeader.biBitCount = 32;
        let mut bits = null_mut();
        let b = CreateDIBSection(dc, &info, DIB_RGB_COLORS, &mut bits, null_mut(), 0);
        assert!(!b.is_null());
        (b, SelectObject(dc, b))
    }
    #[test]
    fn memory_dc_uses_original_grid_colors_and_handles_gaps() {
        unsafe {
            let dc = CreateCompatibleDC(null_mut());
            assert!(!dc.is_null());
            let (b, old) = bitmap(dc, 1574, 804);
            let g = Geometry::new(RECT {
                left: 0,
                top: 0,
                right: 1574,
                bottom: 804,
            })
            .unwrap();
            let enabled = [true, false, false, false, false, false, false, false];
            let samples = vec![PlotSample { values: [2200.; 8] }; 250];
            for channel in 0..8 {
                let mut selected = [false; 8];
                selected[channel] = true;
                render(dc, &g, &samples, &selected, 0, 8, 0, 0, 1);
                GdiFlush();
                assert_eq!(
                    GetPixel(dc, 400, g.y(2200.) as i32),
                    COLORS[channel],
                    "channel {channel}"
                );
            }
            render(dc, &g, &[], &enabled, 0, 8, 0, 0, 1);
            GdiFlush();
            assert!((100..120).any(|x| GetPixel(dc, x, g.rect.bottom - 25 - g.grid_step()) == 0));
            assert_eq!(GetPixel(dc, 400, g.y(2200.) as i32), 0xffffff);
            let mut gaps = samples.clone();
            for age in 138..=142 {
                gaps[249 - age].values[0] = f64::NAN;
            }
            render(dc, &g, &gaps, &enabled, 0, 8, 0, 0, 1);
            GdiFlush();
            assert_eq!(
                GetPixel(dc, g.x(140, 0, 8) as i32 + 4, g.y(2200.) as i32),
                0xffffff
            );
            assert_eq!(GetPixel(dc, 400, g.y(2200.) as i32), 0);
            render(dc, &g, &[], &enabled, 0, 8, 800, 0, 1);
            GdiFlush();
            for value in [3600., 400.] {
                assert_eq!(GetPixel(dc, 400, g.y(value) as i32), 0xff00ff);
            }
            SelectObject(dc, old);
            assert_ne!(DeleteObject(b), 0);
            assert_ne!(DeleteDC(dc), 0);
        }
    }
    #[test]
    fn output_records_only_the_completed_frame_without_an_intermediate_clear() {
        unsafe {
            let reference = CreateCompatibleDC(null_mut());
            assert!(!reference.is_null());
            let (bitmap, previous) = bitmap(reference, 640, 340);
            let recording = CreateEnhMetaFileW(reference, null_mut(), null_mut(), null_mut());
            assert!(!recording.is_null());
            draw(
                recording,
                RECT {
                    left: 10,
                    top: 10,
                    right: 605,
                    bottom: 314,
                },
                &vec![PlotSample { values: [2200.; 8] }; 2],
                &[true; 8],
                0,
                8,
                0,
                0,
            );
            let metafile = CloseEnhMetaFile(recording);
            assert!(!metafile.is_null());
            let count = GetEnhMetaFileBits(metafile, 0, null_mut());
            let mut bytes = vec![0u8; count as usize];
            assert_eq!(
                GetEnhMetaFileBits(metafile, count, bytes.as_mut_ptr()),
                count
            );
            assert_ne!(DeleteEnhMetaFile(metafile), 0);
            SelectObject(reference, previous);
            assert_ne!(DeleteObject(bitmap), 0);
            assert_ne!(DeleteDC(reference), 0);
            let mut records = Vec::new();
            let mut offset = 0;
            while offset < bytes.len() {
                let kind = u32::from_le_bytes(bytes[offset..offset + 4].try_into().unwrap());
                let length =
                    u32::from_le_bytes(bytes[offset + 4..offset + 8].try_into().unwrap()) as usize;
                assert!(length >= 8 && offset + length <= bytes.len());
                records.push(kind);
                offset += length;
            }
            let drawing: Vec<_> = records
                .iter()
                .copied()
                .filter(|kind| {
                    [
                        EMR_BITBLT,
                        EMR_STRETCHBLT,
                        EMR_STRETCHDIBITS,
                        EMR_RECTANGLE,
                        EMR_POLYPOLYGON,
                        EMR_POLYPOLYGON16,
                        EMR_POLYGON,
                        EMR_POLYGON16,
                        EMR_FILLRGN,
                        EMR_FILLPATH,
                    ]
                    .contains(kind)
                })
                .collect();
            eprintln!("destination EMF records={records:?}; drawing records={drawing:?}");
            assert_eq!(
                drawing,
                [EMR_STRETCHBLT],
                "present the completed frame once"
            );
        }
    }
    #[test]
    fn output_dc_restored_after_original_halftone_pipeline() {
        unsafe {
            let dc = CreateCompatibleDC(null_mut());
            assert!(!dc.is_null());
            let (b, old) = bitmap(dc, 640, 340);
            let r = RECT {
                left: 10,
                top: 10,
                right: 605,
                bottom: 314,
            };
            let before_font = GetCurrentObject(dc, OBJ_FONT as u32);
            let before_pen = GetCurrentObject(dc, OBJ_PEN as u32);
            let before_color = SetTextColor(dc, 0x123456);
            let stretch = GetStretchBltMode(dc);
            let enabled = [true, false, false, false, false, false, false, false];
            let samples = vec![PlotSample { values: [2200.; 8] }; 250];
            for _ in 0..100 {
                draw(dc, r, &samples, &enabled, 0, 8, 0, 0);
            }
            GdiFlush();
            assert_eq!(GetCurrentObject(dc, OBJ_FONT as u32), before_font);
            assert_eq!(GetCurrentObject(dc, OBJ_PEN as u32), before_pen);
            assert_eq!(GetTextColor(dc), 0x123456);
            assert_eq!(GetMapMode(dc), MM_TEXT);
            assert_eq!(GetStretchBltMode(dc), stretch);
            assert_eq!(GetPixel(dc, 5, 5), 0);
            let has_curve = (150..156).any(|y| GetPixel(dc, 160, y) < 0x808080);
            assert!(has_curve);
            draw(dc, r, &[], &enabled, 0, 8, 0, 0);
            GdiFlush();
            assert!((150..156).all(|y| GetPixel(dc, 160, y) == 0xffffff));
            SetTextColor(dc, before_color);
            SelectObject(dc, old);
            assert_ne!(DeleteObject(b), 0);
            assert_ne!(DeleteDC(dc), 0);
        }
    }
}
