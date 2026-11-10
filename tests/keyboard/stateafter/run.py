#!/usr/bin/env python3
# Copyright (C) 2026 Trinity Desktop Project
# Distributed under the terms of the GNU General Public License version 2 or later.
"""Run real-TQt X11 keyboard modifier checks against an isolated build."""
import argparse
import os
from pathlib import Path
import re
import subprocess
import tempfile
import time

HERE = Path(__file__).resolve().parent
CONTROL, ALT = 0x200, 0x400
EVENT = re.compile(r"APP_EVENT (press|release) key=(\d+) state=0x([0-9a-f]+) after=0x([0-9a-f]+) auto=(\d+)")
BUILD = None


def execute(argv, *, env=None, cwd=None, output=None, timeout=60):
    with (output.open("w") if output else open(os.devnull, "w")) as log:
        return subprocess.run(argv, env=env, cwd=cwd, stdout=log,
                              stderr=subprocess.STDOUT, timeout=timeout, check=True)


def environment(display=None, **extra):
    env = {k: v for k, v in os.environ.items()
           if k not in ("DISPLAY", "XAUTHORITY", "TQT_KEYEVENT_DIAG")
           and not k.startswith("TQT_TEST_")}
    if display:
        env["DISPLAY"] = display
    env.update(extra)
    return env


def start_xvfb(log_path):
    log = log_path.open("w")
    proc = subprocess.Popen(["Xvfb", "-displayfd", "1", "-screen", "0", "800x600x24",
                             "-nolisten", "tcp", "-ac"], stdout=subprocess.PIPE,
                            stderr=log, text=True, bufsize=1)
    number = proc.stdout.readline().strip()
    if not number.isdigit():
        proc.terminate()
        proc.wait(timeout=3)
        log.close()
        raise RuntimeError(f"Xvfb failed; inspect {log_path}")
    return proc, ":" + number, log


def wait_file(path, process, timeout=10):
    deadline = time.monotonic() + timeout
    while time.monotonic() < deadline:
        if path.exists():
            return
        if process.poll() is not None:
            raise RuntimeError(f"test app exited early ({process.returncode})")
        time.sleep(.02)
    raise TimeoutError(f"timed out waiting for {path}")


def run_driver(display, exe, log_path, *args):
    with log_path.open("a") as log:
        subprocess.run([str(exe), *args], env=environment(display), stdout=log,
                       stderr=subprocess.STDOUT, timeout=20, check=True)


def parse_events(path):
    found = []
    for line in path.read_text(errors="replace").splitlines():
        match = EVENT.search(line)
        if match:
            kind, key, state, after, repeat = match.groups()
            found.append({"kind": kind, "key": int(key), "state": int(state, 16),
                          "after": int(after, 16), "repeat": bool(int(repeat))})
    return found


def start_case(app, driver, out, name, count, sequence=None, delay=160,
               block=False, setup=None, pre=None):
    app_log, driver_log = out / f"{name}.log", out / f"{name}.driver.log"
    ready, blocked = out / f"{name}.ready", out / f"{name}.blocking"
    for path in (ready, blocked):
        path.unlink(missing_ok=True)
    driver_log.write_text("")
    xvfb, display, xvfb_log = start_xvfb(out / f"{name}.xvfb.log")
    env = environment(display, LD_LIBRARY_PATH=f"{BUILD}/lib:/usr/lib/x86_64-linux-gnu",
                      TQT_TEST_READY_FILE=str(ready))
    if block:
        env["TQT_TEST_BLOCK_FILE"] = str(blocked)
    with app_log.open("w") as log:
        proc = subprocess.Popen([str(app), str(count), "-style", "windows"], env=env,
                                stdout=log, stderr=subprocess.STDOUT)
        try:
            wait_file(ready, proc)
            if block:
                wait_file(blocked, proc, 6)
            if setup:
                setup(display, driver, driver_log)
            if pre:
                run_driver(display, driver, driver_log, *pre)
            if sequence:
                run_driver(display, driver, driver_log, "sequence", str(delay), sequence)
            proc.wait(timeout=8)
        finally:
            if proc.poll() is None:
                proc.terminate()
                try:
                    proc.wait(timeout=3)
                except subprocess.TimeoutExpired:
                    proc.kill(); proc.wait()
            xvfb.terminate()
            try:
                xvfb.wait(timeout=3)
            except subprocess.TimeoutExpired:
                xvfb.kill(); xvfb.wait()
            xvfb_log.close()
    return parse_events(app_log)


def compare(name, actual_events, expected):
    actual = [event["after"] for event in actual_events]
    show = lambda seq: "[" + ", ".join(f"0x{x:x}" for x in seq) + "]"
    ok = actual == expected
    print(f"{'PASS' if ok else 'FAIL'} {name}: expected={show(expected)} actual={show(actual)}")
    return ok


def main():
    global BUILD
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--source", required=True, type=Path, help="TQt source tree")
    parser.add_argument("--build", required=True, type=Path, help="configured TQt build tree")
    parser.add_argument("--output", type=Path, help="preserve logs here")
    args = parser.parse_args()
    source, BUILD = args.source.resolve(), args.build.resolve()
    qmake = BUILD / "bin/tqmake"
    if not qmake.is_file() or not (BUILD / "lib/libtqt-mt.so").exists():
        parser.error("--build must contain bin/tqmake and lib/libtqt-mt.so")
    if args.output:
        out = args.output.resolve(); out.mkdir(parents=True, exist_ok=True)
    else:
        out = Path(tempfile.mkdtemp(prefix="tqt-keyevent-stateafter-"))
    app_dir = out / "app"; app_dir.mkdir(exist_ok=True)
    env = environment(TQT_TEST_SOURCE=str(source), TQT_TEST_BUILD=str(BUILD))
    project = (HERE / "keyevent_app.pro.in").read_text()
    project = project.replace("@@SOURCE@@", str(source)).replace("@@BUILD@@", str(BUILD))
    app_dir.joinpath("keyevent_app.pro").write_text(project)
    (app_dir / "keyevent_app.cpp").write_bytes((HERE / "keyevent_app.cpp").read_bytes())
    execute([str(qmake), "-spec", str(source / "mkspecs/linux-g++"), "-o", "Makefile",
             "keyevent_app.pro"], env=env, cwd=app_dir, output=out / "qmake.log")
    execute(["make", "-j2"], cwd=app_dir, env=env, output=out / "app-build.log", timeout=300)
    driver = out / "xtest_driver"
    execute(["cc", "-std=c99", "-Wall", "-Wextra", "-Werror", str(HERE / "xtest_driver.c"),
             "-lXtst", "-lX11", "-o", str(driver)], output=out / "driver-build.log")
    app = app_dir / "keyevent_app"
    print(f"TQt source: {source}\nTQt build: {BUILD}\nLogs: {out}")
    failures = []

    def check(name, count, expected, **kwargs):
        result = start_case(app, driver, out, name, count, **kwargs)
        if not compare(name, result, expected):
            failures.append(name)
        return result

    check("basic-press-release", 2, [CONTROL, 0], sequence="L+ L-")
    check("simultaneous-left-right-control", 4, [CONTROL, CONTROL, CONTROL, 0], sequence="L+ R+ L- R-")
    check("delayed-queued-delivery", 4, [CONTROL, CONTROL, CONTROL, 0], sequence="L+ R+ L- R-", delay=0, block=True)

    def map_left_only(display, exe, log):
        run_driver(display, exe, log, "map-control")
    check("unmapped-physical-control", 2, [0, 0], sequence="R+ R-", setup=map_left_only)

    def map_alt(display, exe, log):
        time.sleep(.2)
        run_driver(display, exe, log, "map-alt")
        time.sleep(.2)
    check("modifier-remap-running", 2, [ALT, 0], sequence="A+ A-", setup=map_alt)

    # Hold the app's event loop, queue key events, then queue MappingNotify.
    # This reveals whether old events are reinterpreted by a newer mapping.
    def queued_mapping_case(label, sequence, mapping_command, expected):
        ready, blocked = out / f"{label}.ready", out / f"{label}.blocking"
        app_log, driver_log = out / f"{label}.log", out / f"{label}.driver.log"
        ready.unlink(missing_ok=True); blocked.unlink(missing_ok=True); driver_log.write_text("")
        xvfb, display, xvfb_log = start_xvfb(out / f"{label}.xvfb.log")
        env = environment(display, LD_LIBRARY_PATH=f"{BUILD}/lib:/usr/lib/x86_64-linux-gnu",
                          TQT_TEST_READY_FILE=str(ready), TQT_TEST_BLOCK_FILE=str(blocked))
        with app_log.open("w") as log:
            proc = subprocess.Popen([str(app), "2", "-style", "windows"], env=env,
                                    stdout=log, stderr=subprocess.STDOUT)
            try:
                wait_file(ready, proc); wait_file(blocked, proc, 6)
                run_driver(display, driver, driver_log, "sequence", "0", sequence)
                run_driver(display, driver, driver_log, mapping_command)
                proc.wait(timeout=8)
            finally:
                if proc.poll() is None:
                    proc.terminate()
                    try:
                        proc.wait(timeout=3)
                    except subprocess.TimeoutExpired:
                        proc.kill(); proc.wait()
                xvfb.terminate()
                try:
                    xvfb.wait(timeout=3)
                except subprocess.TimeoutExpired:
                    xvfb.kill(); xvfb.wait()
                xvfb_log.close()
        observed = parse_events(app_log)
        if not compare(label, observed, expected):
            failures.append(label)

    queued_mapping_case("queued-control-unmap", "L+ L-", "unmap-control", [CONTROL, 0])
    queued_mapping_case("queued-alt-remap", "A+ A-", "map-alt", [ALT, 0])

    check("synthetic-xsend-event-pair", 2, [CONTROL, 0], pre=("send-pair",))
    held = start_case(app, driver, out, "synthetic-release-physical-key-held", 2,
                      pre=("send-held-release",))
    held_after = [event["after"] for event in held]
    print("OBSERVE synthetic-release-physical-key-held: expected=<policy unresolved> "
          f"actual={[hex(value) for value in held_after]}")
    focus = check("focus-loss-recovery", 2, [CONTROL, 0], pre=("focus-missed",))
    if len(focus) != 2 or focus[1]["key"] != 65 or any(e["kind"] == "release" and e["key"] == 4129 for e in focus):
        print("FAIL focus-loss-recovery: expected no delivered Control release and an unmodified 'a' press")
        failures.append("focus-loss-recovery-delivery")

    print(f"Summary: {len(failures)} scenario assertion(s) failed; mismatches are not suppressed.")
    return 1 if failures else 0


if __name__ == "__main__":
    raise SystemExit(main())
