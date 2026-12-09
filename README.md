<div align="center">

<picture>
  <img alt="Unstable Slicer logo" src="resources/images/UnlayeredSlicer.png" width="15%" height="15%">
</picture>

# Unstable Slicer

**An independent, experimental open-source 3D printer slicer combining OrcaSlicer, multiplanar slicing, and bleeding-edge slicing features — with zero telemetry.**

</div>

---

## What is Unstable Slicer?

**Unstable Slicer** is a community/experimental fork derived from [Unlayered Slicer](https://github.com/Unlayered3D/Unlayered-Slicer) and upstream [OrcaSlicer](https://github.com/OrcaSlicer/OrcaSlicer) (synced to OrcaSlicer v2.5.3).

It exists as a fast-moving sandbox for testing and shipping slicing improvements, multiplanar workflows, and experimental print-planning features without waiting on upstream release cycles or being tied to a vendor's cloud/telemetry infrastructure.

> **Not affiliated:** Unstable Slicer is an independent open-source project and is **not** affiliated with, endorsed by, or supported by Unlayered 3D or OrcaSlicer.

## Upgrades

Key upgrades and changes over upstream Unlayered Slicer and OrcaSlicer:

- **OrcaSlicer v2.5.3 upstream sync:** Merged OrcaSlicer v2.5.3 improvements and fixes into the multiplanar slicing codebase.
- **Independent Unstable Slicer branding:** Distinct shifted-slice emblem, splash/About/app icons, `unstable-slicer.exe` / `UnstableSlicer.dll` binaries, and `build/UnstableSlicer/` install layout.
- **Unlayered Slicer settings import:** Import printers, filaments, and user presets directly from Unlayered Slicer (alongside OrcaSlicer, PrusaSlicer, Bambu Studio, and others) without modifying existing configs.
- **Zero Unlayered telemetry or phone-home:** Removed Unlayered usage diagnostics, crash-log uploads, privacy consent prompts, and automatic `unlayered3d.com` version-check pings.
- **Spatial perimeter-group chaining within merged islands:** Chains disconnected perimeter groups by spatial proximity instead of arbitrary order, reducing unnecessary travel moves across merged islands.
- **Per-object prime towers for `ByObject` sequential printing:** Generates and arranges dedicated prime/wipe towers per object in sequential (`ByObject`) multi-material prints, with 3D scene visualization, collision-aware arrangement, and accurate wipe-tower estimates.

## Key Features & Differences

- **Latest OrcaSlicer foundation:** Keeps OrcaSlicer's calibration suite, wall and seam controls, adaptive layer heights, tree supports, multi-material printing, and direct network printing (Klipper, PrusaLink, OctoPrint, Duet, Bambu LAN, etc.).
- **Multiplanar printing:** Split models with cut planes (or Skeleton Cut) and slice each segment along its own build direction, with per-segment supports and hotend collision checks. Enable per printer under **Printer settings ▸ Motion ability ▸ Non-planar printing** (Advanced mode).
- **Experimental slicing enhancements:** Includes ongoing experimental work on path chaining, sequential/multi-material printing, and multiplanar slicing.
- **No telemetry or phone-home:**
  - All Unlayered usage diagnostics (`UsageTelemetry`), crash-log uploads, and privacy-choice prompts have been removed/disabled.
  - Automatic startup version-check pings to `unlayered3d.com` and `X-Unlayered-Install` / `?updated=` / `?choice=` reporting are disabled.
  - Orca Cloud and Bambu Lab cloud sign-in remain removed (Bambu Lab LAN mode is supported via the optional opt-in network plug-in).
- **Easy migration from other slicers:** **File ▸ Import ▸ Import Settings from Other Slicers** imports printers, filaments, and user presets from Unlayered Slicer, OrcaSlicer, PrusaSlicer, Bambu Studio, SuperSlicer, and others without modifying their existing config folders.

## Network Access

Unstable Slicer does not send usage diagnostics, crash reports, or automatic update-check pings to Unlayered 3D or OrcaSlicer. Network requests only occur when you explicitly use an online feature:

- **Printer connections:** Sending prints or monitoring printers on your local network (Klipper, OctoPrint, Duet, PrusaLink, Bambu LAN, etc.).
- **Optional Bambu Lab network plug-in:** Off by default; only downloaded from Bambu Lab if you explicitly opt in under **Preferences ▸ Online**.
- **Optional web apps & printer updates:** Only fetched when you explicitly open a configured web-app URL or trigger a printer firmware/config check.

## Building from Source

The build follows OrcaSlicer's layout: build dependencies once from `deps/`, then configure and build the slicer against them.

### Windows

Install prerequisites (CMake, Perl, Git, Visual Studio) if needed:

```bat
build_win.bat --install-vs ide
```

Build dependencies (once) and the slicer (Ninja Multi-Config uses all available CPU cores automatically):

```bat
build_win.bat -d -x
build_win.bat -s -x -i
```

The installed build is placed in `build\UnstableSlicer\unstable-slicer.exe`. Pass `--no-gettext` to skip rebuilding translation catalogs during routine dev builds, or run `build_win.bat -h` for all options.

To run the unit tests in parallel across all cores:

```powershell
ctest --test-dir build/tests -C Release -j ([Environment]::ProcessorCount) --output-on-failure
```

### Linux

```shell
./build_linux.sh -u      # install system dependencies
./build_linux.sh -dsi    # build dependencies, slicer, and AppImage
```

### macOS

```shell
./build_release_macos.sh -a universal
```

Use `-d` or `-s` to build only the dependencies or only the slicer.

## Klipper Note

If you print through Klipper, adding the following to `printer.cfg` is recommended:

```gcode
[exclude_object]

[gcode_arcs]
resolution: 0.1
```

## Lineage & Credits

Unstable Slicer builds on the work of:

- [Unlayered Slicer](https://github.com/Unlayered3D/Unlayered-Slicer)
- [OrcaSlicer](https://github.com/OrcaSlicer/OrcaSlicer) by SoftFever and contributors
- [Bambu Studio](https://github.com/bambulab/BambuStudio)
- [PrusaSlicer](https://github.com/prusa3d/PrusaSlicer) by Prusa Research
- [Slic3r](https://github.com/slic3r/Slic3r) by Alessandro Ranellucci and the RepRap community

## License

Unstable Slicer is licensed under the **GNU Affero General Public License, version 3 (AGPL-3.0)**. See [LICENSE.txt](LICENSE.txt).

The example page in `resources/web/webapp-example/` and the reference slicing service in `tools/reference-slice-service/` remain MIT licensed. All upstream trademarks remain the property of their respective owners.
