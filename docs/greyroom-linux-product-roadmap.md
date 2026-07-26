# Greyroom: Linux Photo Editor Product Roadmap

_Draft: 26 July 2026_

## Decision summary

Build **Greyroom** as a local-first, single-user Linux photo editor inspired by
Darkroom's speed and continuity, but designed around Linux folders rather than
Apple Photos.

The core promise is:

> Open a folder and move from photo selection to a finished export without an
> import ceremony, a cloud account, or fear of altering the original.

The first release should be a focused photo workflow, not a Lightroom,
Photoshop, or Darkroom feature clone. Video, cloud sync, social features,
generative AI, and a large catalog system are deliberately out of scope until
the core editing loop is fast and trustworthy.

## Feasibility verdict

**Yes, this product is feasible if “edit any image” means a Darkroom-like photo
developer:** broad camera RAW support plus JPEG, PNG, TIFF, and other common
photographic formats; global correction and styling; crop; presets; masks;
healing; and reliable export.

It is not realistic to promise literally every image file or to build both a
best-in-class RAW developer and a complete GIMP replacement in the first
product:

- New, unusual, encrypted, or partially supported camera RAW variants will
  always require explicit decoder support.
- A photo developer does not initially provide arbitrary layers, painting,
  typography, illustration, or compositing. Those remain a handoff to GIMP or
  another pixel editor.
- LibRaw alone is a decoder, not a complete best-in-class development pipeline.
  The product must reuse a mature open-source RAW engine or it will spend years
  reproducing demosaicing, highlight recovery, denoise, lens correction,
  camera profiles, processing order, and color science.

GIMP follows the same separation: it does not natively develop most camera RAW
formats and instead hands them to a RAW developer such as darktable or
RawTherapee. ([GIMP image-format documentation](https://developer.gimp.org/core/standards/images/),
[GIMP FAQ](https://www.gimp.org/docs/userfaq.html))

The recommended product boundary is therefore:

> Greyroom develops and finishes photographs; GIMP remains available for
> free-form pixel construction.

## Product principles

1. **The folder is the library.** Users browse files where they already live.
   Opening a folder must not copy or relocate media.
2. **Originals are immutable.** Every edit is non-destructive and recoverable.
3. **One continuous workspace.** Grid, filmstrip, image, tools, comparison, and
   export belong to one predictable desktop flow.
4. **Immediate feedback.** Navigation and slider changes must feel direct;
   expensive processing happens outside the UI thread.
5. **Keyboard first, mouse complete.** Every high-frequency action has a
   shortcut, but nothing requires memorizing one.
6. **Local and private by default.** No account, analytics, or network
   dependency is required for personal use.
7. **Export correctness outranks feature count.** A smaller editor whose export
   matches its preview is more useful than a larger unreliable one.

## What to borrow from Darkroom

| Darkroom lesson | Linux adaptation |
|---|---|
| No-import access to Apple Photos | Open a directory or mounted drive in place |
| Library → cull → edit → export loop | Folder grid → flag/rate → edit → export copy |
| Non-destructive adjustment stack | Human-readable sidecar beside the image |
| Consistent, low-friction editing surface | One desktop window with persistent context |
| Presets, copy/paste, and batch actions | Reusable local recipes with selective paste |
| Fast before/after comparison | Hold a key or button to reveal the original |
| Native platform behavior | Linux file picker, drag-and-drop, portals, system theme |

Do not copy Darkroom's name, icons, exact layout, visual assets, or distinctive
interaction details. Copy the product principle—removing workflow friction—not
the trade dress.

## Target user and jobs

### Primary user

A single photographer using a Linux desktop or laptop, keeping JPEG, TIFF, and
RAW files in ordinary folders on internal or removable storage.

### Core jobs to be done

- “Let me open yesterday's shoot and start reviewing immediately.”
- “Help me find the keepers without moving or duplicating my files.”
- “Let me correct and style a photo without damaging the original.”
- “Make the same look easy to reuse across a set.”
- “Give me an export I can trust, with predictable size, format, and metadata.”
- “Remember my work when I return, without requiring an account or cloud.”

### Explicit non-users for the first release

- Multi-user studios needing shared catalogs and permissions
- Tethered capture workflows
- Video editors
- Layer-heavy compositing and graphic-design users
- Users expecting mobile or cross-device synchronization

## Product map

```mermaid
flowchart LR
    A["Folders and mounted drives"] --> B["Browse<br/>grid, metadata, filmstrip"]
    B --> C["Cull<br/>flag, reject, rate"]
    C --> D["Edit<br/>tone, color, crop, curves"]
    D --> E["Reuse<br/>preset, copy/paste, batch"]
    E --> F["Export<br/>format, size, metadata"]

    G["Sidecar edit document"] --- D
    G --- E
    H["Rebuildable thumbnail cache"] --- B
    I["Immutable original"] --- A
    I --- F
```

### State model

| State | Source of truth | Rule |
|---|---|---|
| Original media | User's file | Never modify it |
| Edit recipe | `photo.ext.greyroom.json` sidecar | Portable, versioned, human-readable |
| Ratings/flags | Sidecar initially | Keep portable with the photo |
| Thumbnail/preview | XDG cache directory | Derived and safe to delete |
| Folder index/search data | Optional local database | Rebuildable; never the only copy |
| Export | New user-selected file | Render from original + current edit recipe |

## Seamless desktop interaction model

The default workspace should have four stable regions:

- **Left:** folders, recent locations, and saved collections
- **Center:** large image canvas
- **Right:** editing inspector
- **Bottom:** filmstrip for rapid movement through the current folder

The grid replaces the canvas when browsing, rather than opening a separate
“library application.” The inspector remembers the last open tool. Export is a
panel, not a wizard.

High-frequency shortcuts:

| Action | Default |
|---|---|
| Previous / next photo | `J` / `K` or arrow keys |
| Flag / reject / clear | `P` / `X` / `U` |
| Grid / single image | `G` / `Enter` |
| Hold to view original | `Space` |
| Copy / paste adjustments | `Ctrl+C` / `Ctrl+Shift+V` |
| Reset current tool | Double-click control |
| Export | `Ctrl+E` |

Shortcuts are provisional and should be tested against common Linux desktop
conventions before being frozen.

## Outcome-based roadmap

The sequence is more important than calendar dates. For a solo personal
project, each phase ends with a usable workflow and an explicit exit test.

### Phase 0 — Product kernel

**Outcome:** Prove that the RAW engine, file, edit, preview, and export model is
safe before designing the full application around it.

**POC checkpoint (2026-07-26):** The decoder-only LibRaw baseline is now
implemented through KDE's Qt RAW plugin. It proves folder opening, one exposure
edit, versioned sidecars, immutable-original guards, shared preview/export
adjustments, corrupt-sidecar recovery, and atomic export on generated PNG and a
public DNG. Phase 0 remains open: the mature-engine comparison, camera-specific
reference set, color pipeline, caching/latency work, and RawTherapee or
darktable integration are not complete.

Build:

- A reference set of the user's real JPEG, PNG, TIFF, and RAW files from every
  camera that matters to the user
- A time-boxed engine spike comparing:
  - a persistent integration around RawTherapee's `rtengine`,
  - a darktable pixel-pipeline integration or CLI bridge,
  - and a decoder-only LibRaw baseline to demonstrate what it does not provide
- One exposure adjustment rendered interactively and exported through the
  chosen mature RAW pipeline
- Versioned sidecar schema for exposure, contrast, rotation, and crop
- Immutable-original guard
- Preview/export comparison harness
- Performance measurements for open, next-image, slider, and export latency
- Written recovery behavior for corrupt sidecars and interrupted exports

Exit criteria:

- The application cannot overwrite an original through its normal code path.
- A sidecar can be deleted to return to the untouched original.
- Reopening one JPEG and one representative RAW reproduces the same preview and
  export.
- A failed export leaves no corrupt destination file.
- The selected engine has acceptable licensing, build reproducibility, camera
  coverage, interactive-preview latency, and a credible upgrade path.

### Phase 1 — First useful edit

**Outcome:** Complete the entire workflow on ordinary raster images and the
user's primary camera RAW format.

Build:

- Open a folder without importing or copying
- Thumbnail grid and bottom filmstrip
- JPEG, PNG, TIFF, and the primary camera RAW format with EXIF orientation
- Embedded RAW preview for fast browsing and full development on entering Edit
- Select, zoom, pan, and navigate
- Exposure, contrast, saturation, temperature/tint, highlights, and shadows
- Rotate, straighten, crop, and common aspect ratios
- Before/after, undo/redo, reset, and autosaved sidecar edits
- Export Copy to JPEG, PNG, or TIFF
- Basic output quality and metadata controls

Exit criteria:

- A 20-photo personal set containing both rendered and RAW files can be
  browsed, edited, closed, reopened, and exported without data loss.
- Cached next-photo navigation feels immediate.
- Exported appearance matches the application preview on the reference set.
- No modal dialog interrupts ordinary editing.

### Phase 2 — Daily-driver workflow

**Outcome:** Make Greyroom faster than using separate viewer and editor apps.

Build:

- Folder history, favorites, and removable-drive handling
- File-system watching for added, renamed, moved, and deleted files
- Flag, reject, star rating, and filters
- Histogram and clipping indicators
- Presets
- Selective copy/paste of adjustment categories
- Multi-selection and batch export
- Background thumbnail generation and adjacent-image prefetch
- Complete keyboard navigation and command palette
- Crash recovery and automatic sidecar backup

Exit criteria:

- A folder of at least 500 mixed-size images remains responsive.
- A cull-and-edit pass can be completed without touching the mouse.
- Batch exports are deterministic and report per-file failures.
- Disconnecting a removable drive does not lose edit state or freeze the UI.

### Phase 3 — Broad RAW and color confidence

**Outcome:** Trust Greyroom for serious camera files and color-critical output.

Build:

- Broaden RAW support from the primary camera to the engine's tested camera
  matrix
- Camera white balance plus eyedropper white balance
- Working-space and display ICC color management
- Tone curve, black/white point, clarity, sharpen, and denoise
- Per-channel HSL or selective color
- Lens correction using available profile data
- Soft-proofing or export-profile preview
- Exact pixel dimensions, DPI metadata, output profile, and overwrite policy

Exit criteria:

- The supported-camera matrix is explicit rather than implied.
- Preview and export are color-consistent across the reference monitors/files.
- Unsupported or partially supported RAW files fail clearly and safely.
- Cold RAW open and cached reopen meet defined performance budgets.

### Phase 4 — Precision editing

**Outcome:** Reduce round-trips to another editor for localized correction.

Build:

- Linear and radial masks
- Brush add, subtract, feather, and opacity
- Local exposure, tone, color, clarity, and saturation
- Spot removal/heal
- Mask overlay and mask-specific undo
- Optional offline subject/sky segmentation only after manual masks are solid
- GPU acceleration only where profiling shows it is needed

Exit criteria:

- A user can repair a mask manually; automatic selection is never a dead end.
- Local adjustments remain editable in sidecars and reproduce after upgrades.
- Brush interaction remains smooth on the target Linux hardware.

### Phase 5 — Optional expansion

Only pursue these after the personal daily-driver loop is stable:

- Folder collections and full-text metadata search
- Geotag and richer EXIF/IPTC editing
- Print workflow
- Plugin/LUT support
- Panorama or HDR merge
- Local network or self-hosted edit synchronization
- Flatpak/AppImage packaging for use across multiple Linux machines

## Priority cut

| Priority | Capabilities |
|---|---|
| Must have | Folder-first browsing, the user's primary camera RAW format, common raster formats, immutable originals, sidecars, fast preview, core tone/color, crop/rotate, before/after, undo, reliable export |
| Should have | Broader tested RAW coverage, histogram, culling, presets, copy/paste, batch export, color management, keyboard workflow |
| Later | Local masks, healing, denoise refinement, metadata search, plugins |
| Not planned initially | Video, cloud account, collaboration, social feed, generative fill, mobile apps, subscription system |

## Recommended technical direction

This is an implementation recommendation, not a product requirement:

- **Application language and build:** C++20 with CMake and Ninja. Keeping the
  application controller, background workers, and adopted RAW engine in C++
  avoids a JavaScript → Rust → C++ bridge in the highest-frequency preview
  path.
- **Interface:** Qt 6 Quick/QML with Qt Quick Controls. QML provides the
  declarative UI layer needed for a carefully designed, responsive interface,
  while the Qt Quick scene graph provides full-scene hardware acceleration.
  The image canvas should be a custom texture-backed Qt Quick item; large image
  buffers must not be copied through QML properties.
  ([Qt UI technologies](https://doc.qt.io/qt-6/topics-ui.html),
  [Qt graphics](https://doc.qt.io/qt-6/topics-graphics.html))
- **RAW processing engine:** Start from RawTherapee's `rtengine` or a maintained
  Greyroom fork of it. RawTherapee separates its C++ processing code under
  `rtengine` from its GTK front end, provides advanced demosaicing and
  development controls, and is GPLv3. Greyroom can therefore remain fully open
  source while building a substantially simpler interface over mature imaging
  work. This is an engineering integration, not a guaranteed stable public API,
  so it must be validated in Phase 0.
  ([RawTherapee repository](https://github.com/RawTherapee/RawTherapee),
  [RawTherapee pipeline](https://rawpedia.rawtherapee.com/Toolchain_Pipeline))
- **Fallback engine path:** darktable already provides a scene-referred
  processing pipeline, extensive corrective/creative modules, XMP sidecars,
  and a CLI capable of applying a history stack during export. Its GPLv3 code
  is another credible base, although embedding its core may be more tightly
  coupled to the full application.
  ([darktable repository](https://github.com/darktable-org/darktable),
  [darktable CLI](https://docs.darktable.org/usermanual/development/en/special-topics/program-invocation/darktable-cli/))
- **Raster utility path:** Use libvips for thumbnail/cache work and ordinary
  raster I/O where it complements the chosen RAW engine. Do not make libvips
  plus LibRaw the primary photographic pipeline. libvips is demand-driven,
  horizontally threaded, and designed for low memory use.
  ([libvips](https://www.libvips.org/))
- **RAW decoding fallback:** Keep LibRaw behind an adapter for file inspection or
  formats not supplied by the selected engine, not as the entire development
  stack. LibRaw provides a unified camera-RAW decoding interface and publishes
  its supported-camera matrix. ([LibRaw](https://www.libraw.org/docs))
- **Color:** Prefer the selected engine's established color pipeline; use
  Little CMS for ICC transforms where needed. It is an open-source,
  small-footprint color-management engine focused on accuracy and performance.
  ([Little CMS](https://littlecms.com/))
- **Index/cache:** SQLite only for rebuildable search and cache metadata, never
  as the sole home of edits. SQLite is self-contained and appropriate for local
  application data. ([SQLite](https://www.sqlite.org/index.html))
- **Metadata and lens data:** Use Exiv2 for EXIF/IPTC/XMP metadata and Lensfun
  for profile-based lens correction where these responsibilities are not
  already handled by the adopted engine.
- **Packaging:** Develop and profile as a native build first. Add Flatpak as the
  primary distributable and AppImage as a portable alternative only after file
  portals, removable drives, ICC profiles, and GPU behavior have been verified.
- **License:** GPLv3 for Greyroom as a whole when incorporating RawTherapee or
  darktable GPLv3 code. Qt's open-source licensing includes LGPLv3 and GPLv3
  options, which are compatible with an open-source Greyroom when their
  obligations are followed.
  ([Qt open-source licensing](https://www.qt.io/development/download-open-source))

Keep the adopted processing engine behind a narrow C++ interface:

```text
open(original) -> set(edit recipe) -> preview(size, profile)
                                 \----> export(format, size, profile, metadata)
```

The preview and export paths must use the same adjustment definitions. Separate
implementations are a common source of “looked right in the app, exported
wrong” failures.

The engine runs in-process on dedicated worker threads. Do not launch a fresh
command-line process for every slider movement. A CLI bridge is useful for the
first engine spike, but a seamless interactive editor needs cached image state
and incremental preview work.

## Quality and performance guardrails

Treat these as initial budgets to test on the actual Linux machine, not public
promises:

| Measure | Initial target |
|---|---:|
| Cached JPEG next-image preview | p95 under 150 ms |
| Cached RAW next-image preview | p95 under 350 ms |
| Slider-to-preview response | visible feedback under 50 ms |
| UI frame rate while adjusting | aim for 60 fps |
| Autosave | within 500 ms after adjustment settles |
| Export correctness | 100% pass on the reference corpus |
| Original-file mutations | 0 |
| Recoverable interrupted exports | 100% |

## Main risks and controls

| Risk | Control |
|---|---|
| Preview and export diverge | One adjustment graph and golden-image tests |
| RAW support becomes endless | Publish a tested-camera matrix; fail explicitly |
| Color looks different outside the app | Add ICC management before advanced effects |
| Large files block the interface | Worker queue, tiled/downsampled previews, prefetch |
| Sidecars clutter folders | Make location configurable, but keep portable sidecars as default |
| File moves orphan edits | Store file identity hints and offer sidecar relinking |
| Removable-drive failure corrupts work | Atomic sidecar/export writes and recovery copies |
| Scope expands into Lightroom | Enforce the priority cut and phase exit criteria |
| Webview/Linux visual differences | Test on the actual target distro and desktop early |

## Personal-use success scorecard

The north-star measure is:

> Percentage of editing sessions completed from folder open to successful
> export without leaving Greyroom.

Supporting measures:

- Median time from folder open to first meaningful edit
- Median time to cull and edit a representative 20-photo set
- Export success and preview/export match rate
- Crash-free sessions and recovered edits
- Share of sessions using presets, copy/paste, or batch export
- Number of times another app is opened to finish an edit, with the missing
  capability recorded

## First build ticket

Create one vertical slice:

1. Open a folder.
2. Display thumbnails.
3. Select one JPEG and one RAW from the user's primary camera.
4. Adjust exposure.
5. Hold `Space` to compare with the original.
6. Autosave the adjustment to a sidecar.
7. Export both inputs as new JPEG files through the same processing engine used
   for preview.
8. Close and reopen the app and reproduce the edit.

Do not add masks, a database, AI, or multiple UI themes to this ticket. If this
slice feels slow, visually inconsistent, or unsafe, every later feature will
amplify the problem.
