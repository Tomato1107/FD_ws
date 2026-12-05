# Offline comparison evidence

The Python scripts were copied from the Windows reconstruction's verification sources. They execute bounded routines from the original x86 FD.exe in Unicorn, with OS, serial and UI functions replaced by explicit stubs. They run Linux examples that import the **actual Ubuntu library**. Neither FD.exe nor a servo is launched.

Build examples on Ubuntu: `cargo build --examples --locked`. Install `pefile==2024.8.26` and `unicorn==2.1.4` into an isolated Python environment. Run each script with the original FD.exe path and the matching Linux example binary:

| Script | Linux example |
| --- | --- |
| compare_protocol.py | protocol_compare |
| compare_device.py | device_compare |
| compare_firmware.py | firmware_compare |
| compare_firmware_loop.py | firmware_loop |

The original FD.exe must have SHA256 `8518f15ba9e2499996f4ba4571452c4cac465257a866e6a72edee5af7b28209a`. It is an external read-only reference and is excluded from Ubuntu packages. These checks cover their listed routines and vectors, not full application or hardware equivalence.
