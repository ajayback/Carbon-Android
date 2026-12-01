For Android ABI or native C/C++ changes, read
[`docs/ANDROID-ARMV7-PORTING.md`](../docs/ANDROID-ARMV7-PORTING.md).

When asked to enable 32-bit ARM Android support in this or a similar native
game project, inspect and implement the required changes proactively, adapt the
guide to the project's actual toolchain and dependencies, and validate the
ARMv7 build. Preserve existing ABIs unless asked otherwise. A successful build
does not prove the game runs on a device; report build and runtime evidence
separately.
