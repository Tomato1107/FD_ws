# Plot intermediate-clear fix — 2026-11-16

## Confirmed cause and scope

`native_plot.rs::draw_with_position_scale` previously called `FillRect` on the destination DC before creating and drawing its memory bitmap. It later called `StretchBlt` to present the complete graph. Every successful draw therefore submitted a white output stage followed by the finished graph.

The fix removes the destination clear from the successful path. `render` still fills the memory bitmap white and draws the same grid, labels, reference lines and eight channel curves. The HALFTONE StretchBlt, logical geometry, destination clip, brush origin and saved DC restoration are unchanged.

Only `src/native_plot.rs` and its tests were changed for this task. This does not establish that the entire native page's visible flicker is resolved; parent/child painting is being investigated separately.

## Actual GDI ordering evidence

The new regression draws the real function to an in-memory enhanced metafile DC backed by a compatible reference DC, obtains its recorded bytes with GetEnhMetaFileBits, and parses record type/length fields. It does not replace GDI with mocks or count only source-level helper calls.

|Destination operation records|Before|After|
|---|---|---|
|Drawing records|76, 77|77|
|Meaning|EMR_BITBLT for the white clear, then EMR_STRETCHBLT for the completed graph|Only EMR_STRETCHBLT for the completed graph|

The regression asserts one final frame transfer and no preceding bitmap/polygon/rectangle/fill drawing operation. Before the fix it failed with `left: [76, 77], right: [77]`; after the fix it passes. Complete destination record sequences are retained in:

- `evidence/plot-flicker-stage2-before.txt`
- `evidence/plot-flicker-stage2-after.txt`

This is real GDI operation-order evidence. It is not a screen recording, frame-timing measurement or a claim that the user saw the intermediate clear during this test.

## Failure and cleanup behavior

If CreateCompatibleDC or bitmap creation/selection fails, the destination receives the same clipped white fallback as before. If StretchBlt returns failure, it now explicitly clears the destination white; previously the earlier clear supplied that background. Failures before reaching drawing, including null DC, empty rectangle, SaveDC failure or invalid geometry, retain their existing early-return behavior.

OwnedDc, SelectedObject and SavedDc continue to release the memory DC/bitmap and restore the output DC state. Existing actual GDI tests verify that 100 draw calls retain the caller's font, pen, color, map mode and stretch mode, preserve pixels outside the target rectangle, draw the expected curve and clear old curves when samples become empty. Existing memory-DC tests verify all eight curve colors, grid lines, gaps and reference-line pixels.

Resource-allocation and StretchBlt failure branches were reviewed but not forced through resource exhaustion or API detouring. No additional failure-injection framework was introduced.

## Validation

Command: `cargo test --manifest-path FD_rust/Cargo.toml --release native_plot::tests:: -- --nocapture`

Result: **5 passed, 0 failed, 101 filtered out**. The test executable compiled successfully with existing unused-code warnings. The parent task owns the merged full-suite run and final release build; no final release executable or delivery copy was produced by this subtask.

`src/native_plot.rs` SHA-256: `eb813a1eb0d8a30a6ae3fb2f11be9ec3eca6b6d1d732952e2d25b0457f559a5f`.

No hardware, COM5, original UI, Frida, or desktop automation was used.
