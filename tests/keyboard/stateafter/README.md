# X11 keyboard modifier event checks

This standalone harness delivers real X11 keyboard events to a `TQApplication` and records `TQKeyEvent::stateAfter()` inside the event handler. XTest input and each app run use a private Xvfb display (`-displayfd`); the active desktop display is not used. The runner requires a configured TQt shared build, Xvfb, XTest development headers/library, a C compiler, and Python 3.

From a configured TQt build tree:

```sh
tests/keyboard/stateafter/run.py --source /path/to/tqt --build /path/to/tqt-build --output /tmp/tqt-stateafter-results
```

The default is strict mode: the runner compares actual values with the documented `stateAfter()` contract and exits nonzero on every mismatch. On current master, four assertions fail. For a baseline-only run, `--allow-known-master-failures` reports XFAIL only when those four cases exactly match their recorded master outputs; any different failure still fails, and an unexpected pass is XPASS and fails so that the run can be repeated in strict mode. This option is not a substitute for strict validation of a fix. Logs contain each delivered event's key, pre-event state, and actual `stateAfter()` value. The suite covers ordinary press/release, both physical Control keys, queued delivery, an unmapped physical modifier, live and queued modifier-map changes, synthetic `XSendEvent`, and focus loss/recovery.

The runner needs Python 3, a configured shared TQt build, `tqmake`, `make`, a C compiler, Xvfb, X11 development headers, and XTest development headers/library. Every case starts a fresh Xvfb server using `-displayfd`; it does not use the active desktop display. A case that cannot start its X server or helper exits as an error rather than being counted as a behavioral mismatch. Run the strict command above for a fix; use the optional mode only to record the known baseline and retain its logs. No repository-wide test target currently includes this standalone harness.

The synthetic release while a physical key remains down is recorded against the current physical state. It is not used to settle the semantic policy for synthetic modifier events. The focused regression cases do not replace tests for XKB locked/latched state, grabs, or lost event histories.

Copyright (C) 2026 Trinity Desktop Project. Distributed under the GNU General Public License version 2 or later.
