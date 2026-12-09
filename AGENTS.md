# Agent Guidelines for Unstable Slicer

## Parallel Builds and Tests

Always use **all available CPU cores** when building and running tests:

- **Building (Ninja / CMake):**
  - Ninja uses all available cores by default (`cores + 2`); do not artificially restrict `-j` / `--jobs` unless debugging a specific race or OOM.
  - When invoking `cmake --build` directly (especially with MSBuild / Visual Studio generators), always pass `--parallel` (e.g., `cmake --build build --config Release --parallel`).
  - On Windows with `build_win.bat`, prefer Ninja Multi-Config (`-x`) so compilation fans out across all logical processors automatically:
    ```bat
    build_win.bat -s -x -i
    ```
    Add `--no-gettext` to skip regenerating localization catalogs during routine dev builds.

- **Running Tests (`ctest`):**
  - Always run tests in parallel across all available cores using `--parallel` / `-j`:
    - PowerShell: `ctest --test-dir build/tests -C Release -j ([Environment]::ProcessorCount) --output-on-failure`
    - Bash / Linux / macOS: `ctest --test-dir build/tests -C Release -j "$(nproc)" --output-on-failure`
    - Or set `CTEST_PARALLEL_LEVEL` to the core count before invoking `build_win.bat --run-tests`.

## Build & Install Outputs

- Windows CMake project name: `UnstableSlicer` (`UnstableSlicer.sln` / `UnstableSlicer.slnx`).
- Default install prefix: `build/UnstableSlicer/` (`unstable-slicer.exe` + `UnstableSlicer.dll`).
