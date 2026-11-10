# X11 keyboard modifier event checks

This standalone harness delivers real X11 keyboard events to a `TQApplication` and records `TQKeyEvent::stateAfter()` inside the event handler. XTest input and each app run use a private Xvfb display (`-displayfd`); the active desktop display is not used. The runner requires a configured TQt shared build, Xvfb, XTest development headers/library, a C compiler, and Python 3.

From a configured TQt build tree:

```sh
tests/keyboard/stateafter/run.py --source /path/to/tqt --build /path/to/tqt-build --output /tmp/tqt-stateafter-results
```

The runner compares actual values with the documented `stateAfter()` contract and exits nonzero on mismatches. On current master several cases are expected to fail; those failures are intentional evidence of current behavior, not expected-failure suppression. Logs contain each delivered event's key, pre-event state, and actual `stateAfter()` value. The suite covers ordinary press/release, both physical Control keys, queued delivery, an unmapped physical modifier, live and queued modifier-map changes, synthetic `XSendEvent`, and focus loss/recovery.

The synthetic release while a physical key remains down is recorded against the current physical state. It is not used to settle the semantic policy for synthetic modifier events. The focused regression cases do not replace tests for XKB locked/latched state, grabs, or lost event histories.

Copyright (C) 2026 Trinity Desktop Project. Distributed under the GNU General Public License version 2 or later.
