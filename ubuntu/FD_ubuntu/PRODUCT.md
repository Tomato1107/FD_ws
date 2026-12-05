# FD Ubuntu

Independent Ubuntu 22.04 x86_64 desktop adaptation of FD 1.9.8.5. It reuses the verified Rust protocol, firmware, parameters, recording and worker implementation from the Windows reconstruction as a copied baseline. It never launches FD.exe, Python or Wine.

Scope: SCServo, PWM and Modbus; serial discovery; movement and feedback; eight plots and CSV; parameter files; firmware; Chinese and English. The three working pages remain Debug, Programming and Firmware. Hardware compatibility remains subject to physical-device validation.

Boundary: all source, dependencies, Linux settings, build caches and packages are separate from FD_rust, FD_python and FD1985-250729. Windows sources and executables are read-only references in this task.
