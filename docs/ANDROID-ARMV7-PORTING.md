# Android ARMv7 porting playbook for coding agents

Use this playbook when a native Android game or emulator/recompiler project
needs 32-bit ARM support (`armeabi-v7a`). It is a starting point, not a patch to
apply blindly: inspect the target project's source, dependency versions, ABI
configuration, and installed NDK first. Keep unrelated work and existing ABIs
intact.

## Automatic use in another project

Copy this file and the repository's `AGENTS.md` to the root of a similar
project. For GitHub Copilot in VS Code, also copy
`.github/copilot-instructions.md`. These files tell a supported coding agent to
load the playbook and proceed with the port when it finds it; an agent that
does not load project instructions automatically may need its own project-level
instruction mechanism configured.

## Target outcome

- The Android app packages every required native library for `armeabi-v7a`.
- Existing ABIs continue to build and package unless the user asks to remove
  them.
- Native code and all bundled/prebuilt dependencies are compatible with
  32-bit ARM and the app's minimum Android API.
- The result is built and packaged; installation and gameplay are tested on
  actual ARMv7 hardware when available. State clearly which levels were
  verified.

## 1. Inspect before editing

Find and read the actual project files before deciding what to change:

- Gradle ABI filters, NDK version, CMake version, `minSdk`, flavors, packaging,
  and native build tasks.
- CMake ABI-specific options, compiler flags, imported targets, and all
  third-party native libraries.
- JNI declarations and code that stores pointers or handles in integers.
- Memory allocators, address-space reservations, assembly/intrinsics, SIMD,
  and code inherited from 64-bit-only builds.
- Existing project instructions and local changes. Do not edit generated
  `.cxx`, `build`, or fetched dependency directories as the persistent fix.

Determine whether the project needs ARMv7 only or ARMv7 alongside ARM64 and
other ABIs. Preserve the current set by default. Confirm the installed NDK and
CMake versions rather than introducing a new version requirement without need.

## 2. Configure and audit the ABI

1. Add `armeabi-v7a` to the existing ABI configuration without accidentally
   excluding supported ABIs. In Gradle, check `ndk.abiFilters`, ABI splits,
   product flavors, and any packaging exclusions.
2. Ensure every native library loaded at runtime exists for each selected ABI.
   A universal APK cannot supply a missing ARMv7 `.so`; rebuild that dependency
   for ARMv7 or deliberately exclude/replace the feature.
3. Use the Android NDK toolchain and the normal CMake Android ABI selection.
   Do not force 32-bit builds by adding ad-hoc `-m32` flags.
4. Check whether API-level, CPU-feature, and C++ runtime requirements are
   supported by the app's declared minimum Android version and the ARMv7
   devices being targeted.
5. Keep architecture-specific code behind precise compile-time checks and
   provide a correct scalar/portable path where an instruction is not
   available. Do not assume every `armeabi-v7a` device has an optional CPU
   extension.

## 3. Audit common 64-bit assumptions

Fix issues at their shared abstraction or call site; do not make approximate
or success-shaped fallbacks.

- **Pointer width:** `uintptr_t` is 32-bit on ARMv7. Do not round-trip a
  64-bit integer Vulkan handle (or other non-dispatchable handle) through a
  pointer-sized integer. Use the API's handle representation and its
  architecture macros, such as `VK_USE_64_BIT_PTR_DEFINES`, where applicable.
- **Guest address spaces:** emulators and static recompilers may assume the
  process can reserve a contiguous 4 GiB guest address range. That assumption
  may fail on 32-bit Android. If so, use a deliberate segmented guest-memory
  mapping and a single checked guest-address-to-host-pointer helper. Route
  generated/runtime memory accesses through it; do not truncate host pointers
  or blindly add a guest address to a base pointer.
- **Wide arithmetic:** ARMv7 compilers may not support `unsigned __int128`.
  Replace it only with an exact portable operation (for example a tested
  high-half 64x64 multiply), and test edge values against a reference
  implementation.
- **SIMD/intrinsics:** guard ARM64-only NEON or other ISA-specific code and
  retain a behaviorally equivalent ARMv7/scalar path.
- **File offsets:** large game images and save files may need 64-bit file
  offsets even in a 32-bit process. Check libc feature macros and file APIs;
  do not assume the process pointer width should limit file size.
- **Bionic and API differences:** Android's libc headers, fortified functions,
  and API availability can differ from desktop POSIX. Resolve actual overload
  or availability errors against the selected NDK; avoid broad macro
  substitutions that affect unrelated code.
- **Alignment and aliasing:** x86 guest code can rely on unaligned accesses and
  x86 memory semantics. Keep any compatibility implementation correct on
  ARM; do not assume x86 intrinsics or undefined C++ aliasing behavior is safe.

For fetched dependencies, keep compatibility changes as a versioned patch in
the repository and apply it during configuration/build. Make patch application
fail clearly if it applies neither forward nor in reverse; verify it is
idempotent. Do not patch only the local generated dependency checkout.

## 4. Build and verify

Use the project's documented build entry point and installed tool versions.
On Windows, a common Gradle check is:

```powershell
.\gradlew.bat assembleRelease
```

Use the project's actual task/configuration if it differs. Fix each compile or
link error at its source, then repeat the relevant build. A successful native
compile is not enough: verify the APK contains the intended ABI directories
and all required shared libraries. For example, inspect the APK with
`apkanalyzer files list <apk>` or `jar tf <apk>` and check for
`lib/armeabi-v7a/`.

When a device is available:

1. Confirm it is actually 32-bit ARM (for example, inspect
   `ro.product.cpu.abi` with `adb shell getprop`).
2. Install the APK and launch the app.
3. Exercise the game's boot/loading path and a representative gameplay
   session; check logs for native crashes, missing libraries, and memory
   faults.
4. Report build/package, install/launch, and gameplay results separately.

If no ARMv7 device is available, say so. Do not describe a compile or APK
inspection as proof that gameplay works.

## Reference implementation in this repository

This repository is a working example of the class of project described above:
an Android game with CMake/NDK native code and an Xbox x86 static-recompiler
runtime. Its ABI-specific SDK patch is
[`../patches/armv7-sdk.patch`](../patches/armv7-sdk.patch), and its Android
configuration is in [`../app/build.gradle`](../app/build.gradle) and
[`../CMakeLists.txt`](../CMakeLists.txt). Read those files at the current
revision before reusing any code or assumptions; dependency versions and build
configuration can change.

The project owner reports that the game opens and runs smoothly on an
`armeabi-v7a` device. That runtime result is specific to this project and does
not guarantee compatibility of another game, device, GPU driver, or dependency
set.
