//! FD 1.9.8.5 CTextProgressCtrl client-area painting (0x411810).
use std::ptr::null_mut;
use windows_sys::Win32::Foundation::RECT;
use windows_sys::Win32::Graphics::Gdi::*;

struct SavedDc(HDC, i32);
impl Drop for SavedDc {
    fn drop(&mut self) {
        unsafe {
            RestoreDC(self.0, self.1);
        }
    }
}
struct Buffer {
    dc: HDC,
    bitmap: HGDIOBJ,
    previous: HGDIOBJ,
}
impl Buffer {
    unsafe fn new(target: HDC, width: i32, height: i32) -> Option<Self> {
        let dc = CreateCompatibleDC(target);
        if dc.is_null() {
            return None;
        }
        let bitmap = CreateCompatibleBitmap(target, width, height);
        if bitmap.is_null() {
            DeleteDC(dc);
            return None;
        }
        let previous = SelectObject(dc, bitmap);
        if previous.is_null() || previous as usize == usize::MAX {
            DeleteObject(bitmap);
            DeleteDC(dc);
            return None;
        }
        Some(Self {
            dc,
            bitmap,
            previous,
        })
    }
}
impl Drop for Buffer {
    fn drop(&mut self) {
        unsafe {
            SelectObject(self.dc, self.previous);
            DeleteObject(self.bitmap);
            DeleteDC(self.dc);
        }
    }
}

fn progress(width: i32, done: usize, total: usize) -> Option<(i32, String)> {
    if width <= 0 || total == 0 {
        return None;
    }
    let ratio = done.min(total) as f64 / total as f64;
    // Match original double arithmetic and truncation, including decimal
    // boundary effects; do not replace this with rounded integer percent.
    Some((
        (f64::from(width) * ratio) as i32,
        format!("{}%", (ratio * 100.) as i32),
    ))
}

/// Paint the original system-color progress bar and centered inverse-color text.
/// `rect` is the client rectangle in pixels; this function adds no border.
/// A zero `total` does not paint, matching the original empty-range check.
///
/// # Safety
/// `hdc` must be valid and exclusively accessed during this call. The caller
/// owns the DC and bitmap and must pair BeginPaint/EndPaint outside this function.
pub unsafe fn draw(hdc: HDC, rect: RECT, done: usize, total: usize) {
    let width = rect.right.saturating_sub(rect.left);
    let height = rect.bottom.saturating_sub(rect.top);
    let Some((split, label)) = progress(width, done, total) else {
        return;
    };
    if hdc.is_null() || height <= 0 {
        return;
    }
    let saved = SaveDC(hdc);
    if saved == 0 {
        return;
    }
    let _restore = SavedDc(hdc, saved);
    SetMapMode(hdc, MM_TEXT);
    SetWindowOrgEx(hdc, 0, 0, null_mut());
    SetViewportOrgEx(hdc, 0, 0, null_mut());
    IntersectClipRect(hdc, rect.left, rect.top, rect.right, rect.bottom);
    let Some(buffer) = Buffer::new(hdc, width, height) else {
        return;
    };
    let canvas = RECT {
        left: 0,
        top: 0,
        right: width,
        bottom: height,
    };
    let filled = RECT {
        right: split,
        ..canvas
    };
    let empty = RECT {
        left: split,
        ..canvas
    };
    // 0x411250: fill/text on empty use COLOR_HIGHLIGHT(13); the other two
    // colors use COLOR_WINDOW(5), not COLOR_HIGHLIGHTTEXT or hard-coded white.
    FillRect(buffer.dc, &filled, GetSysColorBrush(COLOR_HIGHLIGHT));
    FillRect(buffer.dc, &empty, GetSysColorBrush(COLOR_WINDOW));
    SetBkMode(buffer.dc, TRANSPARENT as i32);
    // The original CMemDC creates a fresh compatible DC and never replaces
    // its default SYSTEM_FONT. It does not inherit the dialog control's font.
    SelectObject(buffer.dc, GetStockObject(SYSTEM_FONT));
    let text: Vec<u16> = label.encode_utf16().collect();
    for (clip, color) in [
        (filled, GetSysColor(COLOR_WINDOW)),
        (empty, GetSysColor(COLOR_HIGHLIGHT)),
    ] {
        let saved = SaveDC(buffer.dc);
        if saved == 0 {
            continue;
        }
        {
            let _clip_restore = SavedDc(buffer.dc, saved);
            IntersectClipRect(buffer.dc, clip.left, clip.top, clip.right, clip.bottom);
            SetTextColor(buffer.dc, color);
            let mut bounds = canvas;
            DrawTextW(
                buffer.dc,
                text.as_ptr(),
                text.len() as i32,
                &mut bounds,
                DT_CENTER | DT_VCENTER | DT_SINGLELINE,
            ); // Original flags = 37.
        }
    }
    BitBlt(
        hdc, rect.left, rect.top, width, height, buffer.dc, 0, 0, SRCCOPY,
    );
}

#[cfg(test)]
mod tests {
    use super::*;
    #[test]
    fn percentage_is_truncated_and_range_is_checked() {
        assert_eq!(progress(300, 1, 3), Some((100, "33%".into())));
        assert_eq!(progress(300, 2, 3), Some((200, "66%".into())));
        assert_eq!(progress(300, 29, 100), Some((87, "28%".into())));
        assert_eq!(progress(300, 101, 100), Some((300, "100%".into())));
        assert_eq!(progress(300, 0, 0), None);
        assert_eq!(progress(0, 1, 10), None);
        assert_eq!(
            progress(300, usize::MAX, usize::MAX),
            Some((300, "100%".into()))
        );
    }
    #[test]
    fn actual_gdi_colors_text_split_border_and_state() {
        unsafe {
            let dc = CreateCompatibleDC(null_mut());
            assert!(!dc.is_null());
            let mut info: BITMAPINFO = std::mem::zeroed();
            info.bmiHeader.biSize = std::mem::size_of::<BITMAPINFOHEADER>() as u32;
            info.bmiHeader.biWidth = 320;
            info.bmiHeader.biHeight = -50;
            info.bmiHeader.biPlanes = 1;
            info.bmiHeader.biBitCount = 32;
            let mut pixels = null_mut();
            let bitmap = CreateDIBSection(dc, &info, DIB_RGB_COLORS, &mut pixels, null_mut(), 0);
            assert!(!bitmap.is_null());
            let old_bitmap = SelectObject(dc, bitmap);
            let before_font = GetCurrentObject(dc, OBJ_FONT as u32);
            let before_pen = GetCurrentObject(dc, OBJ_PEN as u32);
            let original_color = SetTextColor(dc, 0x123456);
            let r = RECT {
                left: 10,
                top: 10,
                right: 310,
                bottom: 40,
            };
            let highlight = GetSysColor(COLOR_HIGHLIGHT);
            let window = GetSysColor(COLOR_WINDOW);
            for _ in 0..100 {
                draw(dc, r, 50, 100);
            }
            GdiFlush();
            // The client area is filled to its edge: no invented border/inset.
            assert_eq!(GetPixel(dc, 10, 10), highlight);
            assert_eq!(GetPixel(dc, 159, 10), highlight);
            assert_eq!(GetPixel(dc, 160, 10), window);
            assert_eq!(GetPixel(dc, 309, 39), window);
            assert_eq!(GetPixel(dc, 5, 5), 0);
            // Both halves of the same centered label have inverse foreground.
            assert!((130..160).any(|x| (13..37).any(|y| GetPixel(dc, x, y) == window)));
            assert!((160..190).any(|x| (13..37).any(|y| GetPixel(dc, x, y) == highlight)));
            assert_eq!(GetCurrentObject(dc, OBJ_FONT as u32), before_font);
            assert_eq!(GetCurrentObject(dc, OBJ_PEN as u32), before_pen);
            assert_eq!(GetTextColor(dc), 0x123456);
            assert_eq!(GetMapMode(dc), MM_TEXT);
            draw(dc, r, 0, 100);
            GdiFlush();
            assert_eq!(GetPixel(dc, 10, 10), window);
            draw(dc, r, 100, 100);
            GdiFlush();
            assert_eq!(GetPixel(dc, 309, 39), highlight);
            draw(dc, r, 0, 0);
            GdiFlush();
            assert_eq!(GetPixel(dc, 309, 39), highlight); // Empty range does not paint.
            SetTextColor(dc, original_color);
            SelectObject(dc, old_bitmap);
            assert_ne!(DeleteObject(bitmap), 0);
            assert_ne!(DeleteDC(dc), 0);
        }
    }
}
