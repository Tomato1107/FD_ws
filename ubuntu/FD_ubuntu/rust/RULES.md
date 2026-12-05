# Port rules

Behavior the port must keep exactly, learned from corrections. Every agent prompt rust-anything writes includes these rules. Edit them by hand, or add one with `rust-anything rules --add`.

- Keep Ubuntu source, build output, settings, and releases separate from Windows originals and reconstructions.
- UI completion requires real rendered Chinese and English text and actual GUI interactions through the production worker. Empty-window screenshots and unit tests alone do not establish functional completion.
- Validate the installed package in an independent Ubuntu 22.04 desktop guest. Record simulated-device coverage separately from physical hardware coverage. Preserve original controls, fields, defaults, and error/recovery behavior.
