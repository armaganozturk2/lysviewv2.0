# Lysview Dual D05 change notices

Original Lysview by Zephyre195. D05 adaptation by Armağan Öztürk with ChatGPT assistance, published 29 December 2026. See [original copyright notices](NOTICE.txt) and [the project credits](README.md#credits).

Required Notice: Copyright (c) 2026 aaayd (https://github.com/aaayd)

The original application and D05 modifications to the application are distributed under [GNU GPL version 2](LICENSE), without warranty. The [IHU tools](ihu/LICENSE.md), [OpenIHU SDK](ihu/openihu/LICENSE) and [other components](README.md#licences) retain their separate terms. Preserve the applicable licences and notices when redistributing.

## Source and provenance

- [Original 2.0.2](https://github.com/armaganozturk2/lysviewv2.0/tree/517243def330949964a091ffeaaa52421f356426) provides the original dual-display implementation.
- [D05 release source](https://github.com/armaganozturk2/lysviewv2.0/tree/d3e1165efaa0a7013b4677c569ec96087168b166) corresponds to the VBF. [Source archive](https://github.com/armaganozturk2/lysviewv2.0/archive/refs/tags/v2.0.2-D05.zip) includes the build scripts and FFmpeg sources.
- The d05 documentation branch adds dated comments and documentation. No executable logic was changed in that documentation update. The original release files and historical branches remain intact.
- [D05 vehicle photographs](docs/D05.md) supplied by Armağan Öztürk. The images show the original third-party interfaces in use. No ownership of those interfaces is claimed.

## Files modified from 2.0.2 on 29 December 2026

- [README.md](README.md)
- [app.conf](app.conf)
- [build.py](build.py)
- [qml/main.qml](qml/main.qml)
- [view/android.c](view/android.c)
- [view/carplay.c](view/carplay.c)
- [view/display.c](view/display.c)
- [view/main.cpp](view/main.cpp)
- [view/map.c](view/map.c)
- [view/screen.c](view/screen.c)
- [view/shell.cpp](view/shell.cpp)
- [view/unit.h](view/unit.h)
- [view/video.c](view/video.c)

Changes cover the dashboard, package definition, application version, session lifetime, video buffers, decoder shutdown and redraw handling. New files include validation helpers, test sources, pinned build dependencies and vehicle evidence. See the [complete release diff](https://github.com/armaganozturk2/lysviewv2.0/compare/517243def330949964a091ffeaaa52421f356426...d3e1165efaa0a7013b4677c569ec96087168b166).

The upstream notices also describe Auto.exe, BearSSL and a CA bundle. D05 excludes the optional Android Auto and browser applications and their CA bundle. The FFmpeg decoder remains in use for the cluster map.

## CarPlay handoff changes for review, 31 December 2026

This AI-assisted follow-up modifies `view/carplay.c`, `view/shell.cpp` and `qml/main.qml`, and adds `view/handoff.h` and the host tests `tests/handoff.py`, `tests/handoff_worker.c` and `tests/handoff_layout.cpp`. It builds on [JasonPanhz's timing observations and polling suggestion](https://github.com/Zephyre195/lysviewv2.0/issues/14#issuecomment-8239824637) for 2.1.0. The changes here target the D05 branch. The published D05 package and the vehicle observations above predate this work.

Run `python3 tests/handoff.py` from the source root with C11 and C++17 compilers and AddressSanitizer/UndefinedBehaviorSanitizer. The test supplies a virtual clock, phone and system UI. It cannot establish vehicle camera priority, decoder behavior on the unit or a fix for the reported head-unit restart.
