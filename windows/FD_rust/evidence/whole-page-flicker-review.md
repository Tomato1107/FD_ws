# Whole-page flicker review — 2026-11-16

Read-only source and retained-evidence review. No source changes, build, hardware, desktop interaction, original process, or Frida operation. This review does not identify the observed whole-page flicker's final cause.

## Findings

1. **No explicit whole-page refresh loop found.** All six production invalidation sites in `native.rs` target the plot (1250) or progress (1121), with `erase = FALSE`. Feedback changes actual value/status labels and invalidates the plot for each new time sample. Empty drains only call guarded text/enable helpers. `ShowWindow` occurs at initialization, page selection, and a user keyboard action; `MoveWindow` is initialization only. `UpdateWindow` is startup only. Paint callbacks have paired `BeginPaint`/`EndPaint`, read control state, and neither invalidate nor call `UpdateWindow`. `WM_CTLCOLORSTATIC` changes DC color/mode only. There is no explicit paint self-loop in these paths.

2. **Movement still causes real enable-state churn.** `WM_HSCROLL` on 1105 → `queue(Command::Move)` sets `busy = true` and calls `update_enabled`; `Event::Done` clears busy/moving; the end of `drain` calls `update_enabled` again. When no next pending motion is immediately queued, the main device list 1172, open/search buttons, debug Set/torque/sweep/step buttons, and other page controls switch disabled/enabled per completed command. Equality guards do not suppress actual state changes. This can produce visible control changes while dragging. Feedback alone does not toggle busy. During a continuously pending motion chain, the next queue can keep busy true before the final update, so this is not guaranteed to toggle on every event. It cannot explain continuous idle flicker without commands.

3. **The confirmed graph pre-clear remains a separate mechanism.** At the start of this review `native_plot::draw_with_position_scale` wrote white directly to the target DC before allocating/rendering the offscreen bitmap. That exposes a blank graph before the final `StretchBlt` and is being fixed separately. Retained original `0x4143e0.c` renders through `0x4141e0` to its stored memory DC, then blits; `0x413240.c` fills the supplied render DC. This is static evidence of a graph paint-path difference, not proof that all-page flashing has the same cause.

4. **A busy queue can defer paint, but no ordinary-feedback starvation is established.** `drain` uses `while try_recv` without a per-dispatch event limit. A sustained producer faster than the consumer could delay returning to the message loop; normal feedback is approximately 50 ms and invalidation requests coalesce. This is a bounded-source review observation, not measured starvation, repeated whole-page invalidation, or grounds for changing scheduling here.

## Window styles and compatibility

The extracted original resources (`ui-resources.json`, original SHA-256 `8518f15ba9e2499996f4ba4571452c4cac465257a866e6a72edee5af7b28209a`) contain the same styles for both languages:

| Window | Style | Extended style |
|---|---|---|
| Main 130 | `0x90CA00C4` | `0` |
| Tab 1010 | `0x50000500` | `0` |
| Debug 131 | `0x40080040` | `0` |
| Program 103 | `0x40000040` | `0` |
| Upgrade 129 | `0x40080044` | `0` |

None has `WS_CLIPCHILDREN` (`0x02000000`); none has `WS_EX_COMPOSITED` (`0x02000000` in extended style). The code constructs pages as children of the tab. Resource absence alone cannot explain a difference from original FD: the source templates are the original templates. Retained `0x405570.c` shows the same parent/30-pixel offset setup, and no explicit clipping/compositing addition in that initialization routine. Framework behavior and runtime class flags are not established by the resource table.

**WS_CLIPCHILDREN:** Adding it to the main/tab/page containers excludes child rectangles from those containers' own drawing. This can prevent a parent erase from covering child pixels, if that erase actually occurs. It does not buffer a child control's own erase/repaint and does not suppress real WM_ENABLE/WM_SETTEXT changes. Do not apply `WS_CLIPSIBLINGS` indiscriminately: original group boxes overlap sibling controls by design. Verify group-box interiors, tab borders, hidden-page switches, and background gaps after any container-style change. Returning success from page WM_ERASEBKGND without painting is not an equivalent fix; the page does not itself repaint every uncovered pixel.

**WS_EX_COMPOSITED:** Applying it to the main container asks Windows to compose descendant painting in a backing surface. Source inspection found no custom `RegisterClass`, no requested `CS_OWNDC`/`CS_CLASSDC`, no cached window DC, and no long-lived `GetDC` acquisition. Plot/progress acquire a paint DC and finish it in the same callback; their `CreateCompatibleDC` objects are memory DCs, not class/own window DCs. Thus there is no source-level conflict identified with composition. This is not a runtime class-style verification: check the actual class-style flags, including own/class/parent DC use, before claiming compatibility. Composition also changes descendant paint ordering and can add copy/latency overhead. Test overlapping group boxes, read-only statics, tab pages, combo popup interaction, list selection, and graph cadence. Existing separate popup/dialog windows are not automatically part of the main descendant buffer. Do not add `WS_EX_TRANSPARENT` as a generic companion; it changes sibling paint ordering and is not required for ordinary opaque controls.

## Recommended decision boundary

Keep the graph correction and no-op update fixes. Treat container clipping/composition as candidates for a real-window A/B check, not a proven fix from this review. If flicker is only during slider motion, inspect the actual busy-state enable transitions first. If it persists with no worker events, the reviewed feedback/Done paths do not account for it. Capture parent/tab/page WM_PAINT and WM_ERASEBKGND plus control WM_ENABLE during the reported condition; hidden-window invalidation counters cannot establish visible flicker. The retained `timer-systematic-audit.md` correctly limits its 2,400 no-op timer checks to control-write and explicit-invalidation counts.

No implementation recommendation here removes safety gating or the single serial owner. The parent agent owns source edits and native validation.
