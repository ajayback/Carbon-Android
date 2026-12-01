# Repository instructions

When working on Android support in this repository, read
[`docs/ANDROID-ARMV7-PORTING.md`](docs/ANDROID-ARMV7-PORTING.md) before changing
the ABI, native build, or SDK compatibility code.

If asked to add 32-bit Android support to this or a similar native Android game
project, treat that as an implementation request: inspect the project, adapt
the porting guide to its actual build and dependencies, make the changes, and
run the available ARMv7 build checks without waiting for a second prompt.
Preserve existing ABIs unless the request explicitly says otherwise. Do not
claim runtime compatibility based on compilation alone.
