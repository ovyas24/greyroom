# ADR-0001: Native Qt and a mature RAW engine

- **Status:** Accepted
- **Date:** 2026-07-26

## Context

Greyroom targets a responsive, resource-conscious Linux photo workflow with
broad camera RAW support. RAW development requires substantially more than file
decoding: demosaicing, camera color data, white balance, highlight recovery,
denoise, lens correction, processing order, color management, preview caching,
and consistent export.

The first roadmap draft considered a Tauri UI backed by Rust and C++ imaging
libraries. The selected RAW candidate, RawTherapee's `rtengine`, is C++.
Crossing JavaScript, Rust, and C++ boundaries on every interactive adjustment
would increase integration and debugging cost without adding product value.

## Decision

- Build the application in C++20.
- Build the interface with Qt 6 Quick/QML and Qt Quick Controls.
- Evaluate RawTherapee's GPLv3 `rtengine` as the preferred processing
  foundation in a time-boxed Phase 0 spike.
- Keep a narrow Greyroom-owned `ImageEngine` interface between application
  state and engine-specific types.
- Use the same engine and adjustment definitions for interactive preview and
  final export.
- Keep all image work off the UI thread.
- License Greyroom under GPL-3.0-or-later.

## Consequences

### Positive

- Direct C++ integration with the preferred RAW engine
- GPU-accelerated declarative UI through the Qt Quick scene graph
- Fewer language and memory-ownership boundaries
- A license compatible with the intended open-source product
- A clear seam for replacing or updating the engine

### Negative

- Greyroom must track a potentially unstable internal `rtengine` interface.
- The team must be comfortable with both modern C++ and QML.
- Qt packaging and plugins must be handled carefully across Linux
  distributions.
- Incorporating GPLv3 engine code fixes the distributed application's license
  to a GPL-compatible model.

## Dependency due diligence

The initial Qt dependency was checked on 2026-07-26:

- **Purpose:** Qt Core, GUI, QML, Quick, and Quick Controls provide the native
  application lifecycle and hardware-accelerated interface.
- **Linux availability:** the shell built and started with the system Qt 6.11.1
  packages on the owner's x86-64 CachyOS/Arch Linux machine. Qt also documents
  supported Linux desktop configurations.
- **Maintenance:** Qt 6.11 has current framework, installation, and supported
  platform documentation. The project requires Qt 6.5 or newer so distribution
  packages can be used, but every release must record the exact build version.
- **License:** the selected Qt modules are available under Qt's open-source
  LGPLv3/GPLv3 model. Greyroom is GPL-3.0-or-later and dynamically links the
  system libraries; release packaging must preserve Qt license notices and the
  user's ability to replace LGPL-covered libraries.

References:

- <https://doc.qt.io/qt-6/supported-platforms.html>
- <https://doc.qt.io/qt-6/licensing.html>
- <https://www.qt.io/development/open-source-lgpl-obligations>

## Rejected alternatives

- **LibRaw plus a new processing pipeline:** decoding is available, but
  best-in-class development quality would require reproducing years of image
  and color-science work.
- **Tauri + TypeScript + Rust + C++ worker:** viable, but adds two language
  boundaries to the interactive path.
- **Electron:** larger runtime footprint and no advantage for the native C++
  processing integration.
- **RawTherapee CLI for every adjustment:** acceptable for a spike or batch
  export, but process startup and lost cache state are incompatible with
  seamless slider feedback.
