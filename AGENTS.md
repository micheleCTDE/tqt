<!-- agents-md-meta
module: tqt
tree: main/dependencies/tqt/AGENTS.md
dependencies: none
consumers: 16
-->

# AGENTS.md — tqt

## Purpose

`TQt` is the Qt 3.5-derived C++ GUI toolkit maintained by the Trinity Desktop
project. It supplies the widget set, the meta-object system and the renamed build
tools used throughout TDE. TQt is a root dependency: it has no TDE module
dependencies of its own and is consumed by 16 modules, including core libraries and
applications. Changes to public headers, `tqmoc` or the build tools affect the whole
desktop, so preserve source and binary compatibility.

## Role in the TDE source tree

This repository lives at `main/dependencies/tqt` in the TDE source tree. Its parent
folder guide is [main/dependencies/AGENTS.md](../AGENTS.md). The authoritative module
graph is
[main/.metadata/tde_module_dependencies.json](../../.metadata/tde_module_dependencies.json).
Its consumers include `arts`, `avahi-tqt`, `dbus-1-tqt`, `tdelibs` and `tqscintilla`,
so changes here must remain compatible with both qmake-built and CMake-built modules.

## Layout

- [README.md](README.md) — project overview and contribution information;
  [FAQ](FAQ) — upstream questions and answers.
- [INSTALL](INSTALL) — the historical upstream installation text for Qt 3.3.8;
  [changes-3.5](changes-3.5) is the current release note file, while
  [changes-3.3.8](changes-3.3.8) and the other `changes-3.3.8*` files are historical
  upstream notes. Do not treat the old instructions as current TDE guidance.
- [configure](configure) — platform and feature probe; it reads the checks under
  `config.tests/` and generates the build configuration, including the top-level
  [Makefile](Makefile). It explicitly unsets `TQTDIR` because that variable may
  point at an old or system-wide TQt installation, so do not instruct readers to
  set it.
- [Makefile](Makefile) — the top-level driver: it builds the renamed `qmake` and
  `tqmoc` tools, the library in `src/`, then `tools/` and `plugins/`, and finally the
  `examples/` and `tutorial/` trees.
- [src/qt.pro](src/qt.pro) — the library project entrypoint; its `thread` block
  selects the `tqt-mt` target and defines `TQT_THREAD_SUPPORT`.
  [qmake/Makefile.unix](qmake/Makefile.unix) builds and installs `tqmake`, and the
  per-platform `mkspecs/` specifications, such as
  [mkspecs/linux-g++/qmake.conf](mkspecs/linux-g++/qmake.conf), name the renamed
  `tqmoc` and `tquic` tools explicitly.
- `include/` — public `tq*.h` headers such as
  [tqapplication.h](include/tqapplication.h), with internal headers under
  `include/private/`; `src/` holds the kernel, gui, styles, codecs, network and
  moc sources.
- `tools/` — assistant, designer, linguist, `msg2tqm`, `qtconfig`, `tqconfig` and
  `tqtmergetr`; `plugins/src/` — image formats, codecs, input methods, SQL drivers
  and styles; `config.tests/` — configure-time feature probes such as
  [stl.test](config.tests/unix/stl.test).
- `translations/`, `examples/`, `tutorial/`, `doc/`, `bin/` and `lib/` hold
  translations, sample programs, tutorials, documentation, helper scripts such as
  [tqtfindtr](bin/tqtfindtr) and build output. Licensing terms are split across
  [LICENSE.GPL2](LICENSE.GPL2), [LICENSE.GPL3](LICENSE.GPL3) and
  [LICENSE.QPL](LICENSE.QPL).
- Deliberately absent: there is no root `CMakeLists.txt`, no CI configuration, no
  linter or formatter, and no unit-test suite. In-tree packaging metadata is absent
  too; it is maintained in the separate `packaging` repository.

## Build and verify

TQt uses its own qmake-based build rather than CMake. The upstream flow is to run
`configure`, then `make`, then `make install`; exact configure flags for a
distribution build are defined by `debian/rules` in the separate `packaging`
repository, and the complete local option list comes from `configure -help`. Do not
invent a local invocation or copy historical absolute installation paths out of
`INSTALL`.

Build variants matter to consumers: `-shared` and `-static` select the library
form, `-debug` and `-release` select optimisation, and the thread variant selects
`tqt-mt` with `TQT_THREAD_SUPPORT`. The renamed tools `tqmake`, `tqmoc` and `tquic`
must be on `PATH` for downstream qmake projects. There is no `make check` target:
`config.tests/` covers configure-time feature detection, and the `examples/` and
`tutorial/` programs are compiled as part of the build and serve as smoke tests.

## Conventions

- Public API lives in `include/` with the `tq` prefix; internal classes belong in
  `include/private/`. Keep header guards, class layouts and exported symbol names
  stable unless a change is explicitly ABI-breaking.
- Preserve the historical Qt 3 coding style, including spaced parentheses,
  `TQ`-prefixed types and moc-friendly declarations, so `tqmoc` and downstream code
  keep working.
- Keep licensing headers intact: this tree mixes GPL version 2, GPL version 3 and
  QPL licensed files.
- Add new configure-time feature checks under `config.tests/` and wire them from
  `configure`, rather than hard-coding platform assumptions in the build files.
  When a platform spec needs the renamed toolchain, update the relevant
  `mkspecs/` qmake configuration.
- Treat generated and ignored artifacts as uncommittable: [.gitignore](.gitignore)
  lists the generated `Makefile`, `config.status`, `.qmake.cache`, object files,
  moc and ui output, built binaries under `lib/`, `bin/` and `examples/`, and the
  compiled test programs under `config.tests/`.

## Dependencies

This module has no direct TDE module dependencies recorded in the authoritative graph.

If this module gains dependencies later, or if a dependency guide links to further dependencies, follow those links and continue recursively.

Authoritative dependency graph: [main/.metadata/tde_module_dependencies.json](../../.metadata/tde_module_dependencies.json).
