#!/usr/bin/python3
# Copyright (C) 2026 Trinity Desktop Project
"""Fail-closed launcher for local TDE HiDPI graphical tests.

Only use via run-private-desktop. It intentionally accepts a small explicit
environment allowlist and verifies the X server process/socket/auth tuple
before starting the requested program.
"""

import argparse
import json
import os
import secrets
import signal
import shutil
import socket
import stat
import struct
import subprocess
import sys
import tempfile
import time
from pathlib import Path


SYSTEM_PATH = "/usr/bin:/bin"
X_SERVER = shutil.which("Xvfb", path=SYSTEM_PATH)
XDPYINFO = shutil.which("xdpyinfo", path=SYSTEM_PATH)
DBUS_RUN = shutil.which("dbus-run-session", path=SYSTEM_PATH)
UID = os.getuid()
SAFE_ENV_KEYS = {
    "PATH", "LD_LIBRARY_PATH", "LC_ALL", "LC_NUMERIC", "LANG", "LANGUAGE",
    "TDEDIR", "TDEDIRS", "TDELIBS", "TDEBASE", "TQT_PLUGIN_PATH",
    "QT_PLUGIN_PATH", "PKG_CONFIG_PATH", "TQT_UI_SCALE",
    "TQT_UI_SCALE_DISABLE", "TDE_HIDPI_CAPTURE_DIR",
    "TDE_HIDPI_STYLE_PLUGIN_PATH", "TDE_HIDPI_DEMO_STYLE",
    "TDE_HIDPI_STYLE_NAME", "TDE_HIDPI_STYLE_MODULE",
    "TDE_HIDPI_RESULT_DIR", "TDE_HIDPI_EXPECT_STYLE", "TDE_HIDPI_CAPTURE",
    "XDG_CONFIG_DIRS", "XDG_DATA_DIRS",
}
DISPLAY_LOW = 120
DISPLAY_HIGH = 899
XAUTH_NAME = b"MIT-MAGIC-COOKIE-1"


class IsolationError(RuntimeError):
    pass


def safe_run_dir(raw):
    path = Path(raw)
    if not path.is_absolute():
        raise IsolationError("--run-dir must be an absolute path")
    if path.is_symlink():
        raise IsolationError("--run-dir must not be a symlink")
    resolved = path.resolve(strict=False)
    if resolved == Path("/") or resolved == Path.home():
        raise IsolationError("--run-dir must be a dedicated test output directory")
    resolved.mkdir(mode=0o700, parents=True, exist_ok=True)
    info = resolved.stat()
    if not stat.S_ISDIR(info.st_mode) or info.st_uid != UID:
        raise IsolationError("run directory is not an owned directory")
    return resolved


def build_environment(private, explicit):
    env = {
        "PATH": "/usr/bin:/bin",
        "LC_ALL": "C.UTF-8",
        "HOME": str(private / "home"),
        "TMPDIR": str(private / "tmp"),
        "TDEHOME": str(private / "tdehome"),
        "TDETMP": str(private / "tde-tmp"),
        "TDEVARTMP": str(private / "var"),
        "XDG_RUNTIME_DIR": str(private / "runtime"),
        "XDG_CONFIG_HOME": str(private / "home" / ".config"),
        "XDG_CACHE_HOME": str(private / "home" / ".cache"),
        "XDG_DATA_HOME": str(private / "home" / ".local" / "share"),
        "XDG_CONFIG_DIRS": str(private / "xdg-config"),
        "XDG_DATA_DIRS": str(private / "xdg-data"),
        "ICEAUTHORITY": str(private / "ICEauthority"),
        "DBUS_SYSTEM_BUS_ADDRESS": "unix:path=" + str(private / "system-bus"),
        "DCOPSERVER": "",
        "TDE_HIDPI_ISOLATION_REQUIRED": "1",
        "TDE_HIDPI_ISOLATION_PROOF": str(private / "proof.json"),
        "TDE_HIDPI_SESSION_ROOT": str(private),
    }
    for name, value in explicit.items():
        if name not in SAFE_ENV_KEYS:
            raise IsolationError("environment key is not allowlisted: " + name)
        if "\x00" in value or "\n" in value or "\r" in value:
            raise IsolationError("invalid value for environment key: " + name)
        env[name] = value
    for key in ("HOME", "TMPDIR", "TDEHOME", "TDETMP", "TDEVARTMP",
                "XDG_RUNTIME_DIR", "XDG_CONFIG_HOME", "XDG_CACHE_HOME",
                "XDG_DATA_HOME", "XDG_CONFIG_DIRS", "XDG_DATA_DIRS",
                "ICEAUTHORITY", "DISPLAY", "XAUTHORITY", "SESSION_MANAGER",
                "DCOPSERVER", "DBUS_SESSION_BUS_ADDRESS",
                "DBUS_SYSTEM_BUS_ADDRESS", "WAYLAND_DISPLAY",
                "XDG_SESSION_TYPE", "TDE_HIDPI_ISOLATION_REQUIRED",
                "TDE_HIDPI_ISOLATION_PROOF", "TDE_HIDPI_SESSION_ROOT"):
        if not env.get(key) and key not in ("DCOPSERVER",):
            raise IsolationError("private environment is incomplete: " + key)
    return env


def write_xauthority(path, display_number):
    cookie = secrets.token_bytes(16)
    # Xau FamilyWild: the record is still constrained to this display number.
    number = str(display_number).encode("ascii")
    record = bytearray()
    record += struct.pack(">H", 65535)
    record += struct.pack(">H", 0)  # wildcard family has an empty address
    record += struct.pack(">H", len(number)) + number
    record += struct.pack(">H", len(XAUTH_NAME)) + XAUTH_NAME
    record += struct.pack(">H", len(cookie)) + cookie
    fd = os.open(path, os.O_WRONLY | os.O_CREAT | os.O_EXCL, 0o600)
    with os.fdopen(fd, "wb") as out:
        out.write(record)
    return cookie


def proc_socket_inodes(pid):
    result = set()
    fd_dir = Path("/proc") / str(pid) / "fd"
    try:
        for entry in fd_dir.iterdir():
            try:
                link = os.readlink(entry)
            except OSError:
                continue
            if link.startswith("socket:[") and link.endswith("]"):
                result.add(link[8:-1])
    except OSError:
        return set()
    return result


def unix_socket_inode(pathname):
    try:
        rows = Path("/proc/net/unix").read_text().splitlines()[1:]
    except OSError as exc:
        raise IsolationError("cannot inspect kernel Unix socket table") from exc
    for row in rows:
        fields = row.split()
        if len(fields) >= 8 and fields[-1] == pathname:
            return fields[6]
    return None


def verify_server(display_number, pid, auth_path, expected_inode=None):
    display = f":{display_number}.0"
    proc = Path("/proc") / str(pid)
    try:
        cmdline = (proc / "cmdline").read_bytes().replace(b"\x00", b" ").decode(errors="replace")
        status = (proc / "status").read_text()
    except OSError as exc:
        raise IsolationError("X server PID disappeared") from exc
    if "Xvfb" not in cmdline or "-nolisten tcp" not in cmdline or "-auth" not in cmdline:
        raise IsolationError("server process is not the expected isolated Xvfb")
    if str(auth_path) not in cmdline:
        raise IsolationError("Xvfb does not use the private authority file")
    uid_line = next((line for line in status.splitlines() if line.startswith("Uid:")), "")
    if not uid_line or int(uid_line.split()[1]) != UID:
        raise IsolationError("Xvfb is not owned by the test user")
    lock_path = Path(f"/tmp/.X{display_number}-lock")
    socket_path = f"/tmp/.X11-unix/X{display_number}"
    try:
        lock_pid = int(lock_path.read_text().strip())
        socket_info = os.stat(socket_path)
    except (OSError, ValueError) as exc:
        raise IsolationError("private X lock/socket is missing or malformed") from exc
    if lock_pid != pid or not stat.S_ISSOCK(socket_info.st_mode) or socket_info.st_uid != UID:
        raise IsolationError("DISPLAY lock/socket does not belong to this Xvfb")
    inode = unix_socket_inode(socket_path)
    if inode is None or inode not in proc_socket_inodes(pid):
        raise IsolationError("DISPLAY socket inode is not held by the launched Xvfb")
    if expected_inode is not None and inode != str(expected_inode):
        raise IsolationError("DISPLAY socket inode changed during validation")
    return display, inode


def run_auth_probe(env, private):
    positive = subprocess.run([str(XDPYINFO), "-display", env["DISPLAY"]],
                              env=env, stdout=subprocess.DEVNULL,
                              stderr=subprocess.DEVNULL, timeout=8)
    if positive.returncode != 0:
        raise IsolationError("private Xauthority failed to authenticate to private Xvfb")
    denied = private / "invalid.Xauthority"
    fd = os.open(denied, os.O_CREAT | os.O_EXCL | os.O_WRONLY, 0o600)
    os.close(fd)
    invalid_env = dict(env)
    invalid_env["XAUTHORITY"] = str(denied)
    invalid = subprocess.run([str(XDPYINFO), "-display", env["DISPLAY"]],
                             env=invalid_env, stdout=subprocess.DEVNULL,
                             stderr=subprocess.DEVNULL, timeout=8)
    if invalid.returncode == 0:
        raise IsolationError("Xvfb accepted a client without the private cookie")


def make_dirs(private):
    for sub in ("home", "home/.config", "home/.cache", "home/.local",
                "home/.local/share", "runtime", "tdehome", "var", "tde-tmp",
                "tmp", "xdg-config", "xdg-data"):
        path = private / sub
        if path.is_symlink():
            raise IsolationError("private state path must not be a symlink: " + str(path))
        path.mkdir(mode=0o700, parents=True, exist_ok=True)
        info = path.stat()
        if not stat.S_ISDIR(info.st_mode) or info.st_uid != UID:
            raise IsolationError("private state path is not an owned directory: " + str(path))
        os.chmod(path, 0o700)


def stop_group(process, sig):
    if process is None or process.poll() is not None:
        return
    try:
        os.killpg(process.pid, sig)
    except ProcessLookupError:
        return


def launch(args, explicit, command, quiet=False):
    if not command:
        raise IsolationError("a command is required after --")
    run_dir = safe_run_dir(args.run_dir)
    if args.session_root:
        raw_session_root = Path(args.session_root)
        if raw_session_root.is_symlink():
            raise IsolationError("--session-root must not be a symlink")
        session_root = raw_session_root.resolve(strict=True)
        if session_root == run_dir or run_dir not in session_root.parents:
            raise IsolationError("--session-root must be below --run-dir")
        info = session_root.stat()
        if not stat.S_ISDIR(info.st_mode) or info.st_uid != UID:
            raise IsolationError("session root must be an owned directory")
        os.chmod(session_root, 0o700)
    else:
        session_root = None
    private = Path(tempfile.mkdtemp(prefix=".private-desktop-runtime-", dir=run_dir))
    os.chmod(private, 0o700)
    if session_root is None:
        session_root = private
    try:
        make_dirs(session_root)
    except Exception:
        import shutil
        shutil.rmtree(private, ignore_errors=True)
        raise
    xvfb_log_path = private / "Xvfb.log"
    xvfb_log = open(xvfb_log_path, "wb")
    xvfb_log_path.chmod(0o600)
    xvfb = None
    client = None
    display_number = None
    inode = None
    proof_path = private / "proof.json"
    try:
        candidates = list(range(DISPLAY_LOW, DISPLAY_HIGH + 1))
        secrets.SystemRandom().shuffle(candidates)
        display_number = next((number for number in candidates
                               if not Path(f"/tmp/.X{number}-lock").exists()
                               and not Path(f"/tmp/.X11-unix/X{number}").exists()), None)
        if display_number is None:
            raise IsolationError("no unused private X display number is available")
        auth_path = private / "Xauthority"
        write_xauthority(auth_path, display_number)
        auth_path.chmod(0o600)
        base = {
            "PATH": "/usr/bin:/bin",
            "HOME": str(session_root / "home"),
            "TMPDIR": str(session_root / "tmp"),
            "TDEHOME": str(session_root / "tdehome"),
            "TDETMP": str(session_root / "tde-tmp"),
            "TDEVARTMP": str(session_root / "var"),
            "XDG_RUNTIME_DIR": str(session_root / "runtime"),
            "XDG_CONFIG_HOME": str(session_root / "home" / ".config"),
            "XDG_CACHE_HOME": str(session_root / "home" / ".cache"),
            "XDG_DATA_HOME": str(session_root / "home" / ".local" / "share"),
            "XDG_CONFIG_DIRS": str(session_root / "xdg-config"),
            "XDG_DATA_DIRS": str(session_root / "xdg-data"),
            "ICEAUTHORITY": str(private / "ICEauthority"),
            "DBUS_SYSTEM_BUS_ADDRESS": "unix:path=" + str(private / "system-bus"),
            "DCOPSERVER": "",
            "DISPLAY": f":{display_number}.0",
            "XAUTHORITY": str(auth_path),
            "TDE_HIDPI_ISOLATION_REQUIRED": "1",
            "TDE_HIDPI_SESSION_ROOT": str(session_root),
        }
        for name, value in explicit.items():
            if name not in SAFE_ENV_KEYS:
                raise IsolationError("environment key is not allowlisted: " + name)
            if "\x00" in value or "\n" in value or "\r" in value:
                raise IsolationError("invalid value for environment key: " + name)
            base[name] = value
        # The wrapper's PATH is always augmented with system utilities.
        base["PATH"] = base.get("PATH", "/usr/bin:/bin")
        if "/usr/bin" not in base["PATH"].split(":"):
            base["PATH"] += ":/usr/bin:/bin"
        if args.screen:
            screen = args.screen
        else:
            screen = "1600x1200x24"
        if not all((X_SERVER, XDPYINFO, DBUS_RUN)):
            raise IsolationError("required test tools are missing (Xvfb, xdpyinfo, dbus-run-session)")
        xvfb_cmd = [X_SERVER, f":{display_number}", "-auth", str(auth_path),
                    "-nolisten", "tcp", "-screen", "0", screen, "-noreset"]
        xvfb = subprocess.Popen(xvfb_cmd, env=base, stdin=subprocess.DEVNULL,
                                stdout=xvfb_log, stderr=subprocess.STDOUT,
                                start_new_session=True, close_fds=True)
        display, inode = None, None
        deadline = time.monotonic() + 8
        while time.monotonic() < deadline:
            if xvfb.poll() is not None:
                raise IsolationError("Xvfb exited before owning its private display")
            try:
                display, inode = verify_server(display_number, xvfb.pid, auth_path)
                break
            except IsolationError:
                time.sleep(0.05)
        if display is None:
            raise IsolationError("could not prove private Xvfb/DISPLAY association")
        base["DISPLAY"] = display
        run_auth_probe(base, private)
        verify_server(display_number, xvfb.pid, auth_path, inode)
        proof = {
            "version": 1,
            "token": secrets.token_hex(32),
            "display": display,
            "xvfb_pid": xvfb.pid,
            "socket_inode": inode,
            "xauthority": str(auth_path),
            "private_dir": str(private),
            "session_root": str(session_root),
            "run_dir": str(run_dir),
        }
        proof_path.write_text(json.dumps(proof, sort_keys=True) + "\n")
        proof_path.chmod(0o600)
        base["TDE_HIDPI_ISOLATION_PROOF"] = str(proof_path)
        base["TDE_HIDPI_ISOLATION_TOKEN"] = proof["token"]
        base["TDE_HIDPI_ISOLATION_SOCKET_INODE"] = inode

        # Make dbus-run-session replace any bus address with its private bus.
        dbus_cmd = [DBUS_RUN, "--", "/bin/sh", "-c",
                    'export DBUS_SYSTEM_BUS_ADDRESS="$DBUS_SYSTEM_BUS_ADDRESS"; exec "$@"',
                    "private-desktop", *command]
        client = subprocess.Popen(dbus_cmd, env=base, stdin=None, start_new_session=True,
                                  close_fds=True)
        if not quiet:
            print(f"PRIVATE_DESKTOP DISPLAY={display} Xvfb_PID={xvfb.pid} "
                  f"socket_inode={inode} D-Bus=private HOME={base['HOME']}",
                  file=sys.stderr, flush=True)
        try:
            return_code = client.wait(timeout=args.timeout if args.timeout > 0 else None)
        except subprocess.TimeoutExpired:
            stop_group(client, signal.SIGTERM)
            try:
                client.wait(timeout=4)
            except subprocess.TimeoutExpired:
                stop_group(client, signal.SIGKILL)
                client.wait()
            return_code = 124
        return return_code
    finally:
        stop_group(client, signal.SIGTERM)
        if client is not None:
            try:
                client.wait(timeout=4)
            except subprocess.TimeoutExpired:
                stop_group(client, signal.SIGKILL)
                client.wait()
        stop_group(xvfb, signal.SIGTERM)
        if xvfb is not None:
            try:
                xvfb.wait(timeout=4)
            except subprocess.TimeoutExpired:
                stop_group(xvfb, signal.SIGKILL)
                xvfb.wait()
        try:
            xvfb_log.close()
        except OSError:
            pass
        # Xvfb owns these global socket/lock paths. Remove remnants only when
        # the original PID and socket inode still match the values we created.
        if xvfb is not None:
            lock = Path(f"/tmp/.X{display_number}-lock")
            socket_path = Path(f"/tmp/.X11-unix/X{display_number}")
            try:
                same_lock = int(lock.read_text().strip()) == xvfb.pid
            except (OSError, ValueError):
                same_lock = False
            try:
                same_inode = inode is not None and unix_socket_inode(str(socket_path)) == str(inode)
            except IsolationError:
                same_inode = False
            if same_lock:
                try:
                    lock.unlink()
                except OSError:
                    pass
            if same_inode:
                try:
                    socket_path.unlink()
                except OSError:
                    pass
        import shutil
        shutil.rmtree(private, ignore_errors=True)


def probe_xvfb(display_number, pid, auth_path):
    return verify_server(display_number, pid, auth_path)


def parse_env(values):
    env = {}
    for item in values:
        if "=" not in item:
            raise IsolationError("--env values must be KEY=VALUE")
        name, value = item.split("=", 1)
        if not name or name in env:
            raise IsolationError("empty or duplicate --env key")
        if name not in SAFE_ENV_KEYS:
            raise IsolationError("environment key is not allowlisted: " + name)
        env[name] = value
    return env


def self_test():
    # Exercise rejection paths before creating our own disposable server.
    try:
        verify_server(0, os.getpid(), Path("/no/such/private-Xauthority"))
    except IsolationError:
        pass
    else:
        raise IsolationError("negative association test unexpectedly passed")
    poison = {
        "DISPLAY": ":0", "XAUTHORITY": "/tmp/real-session-authority",
        "SESSION_MANAGER": "local/real-session", "ICEAUTHORITY": "/tmp/real-ice",
        "DCOPSERVER": "real-dcop", "DBUS_SESSION_BUS_ADDRESS": "unix:path=/real-session",
    }
    # These names cannot enter through --env; env-i at the shell launcher is
    # independently exercised by the child launched below.
    for key in poison:
        if key in SAFE_ENV_KEYS:
            raise IsolationError("session variable accidentally allowlisted: " + key)
    run_dir = Path(tempfile.mkdtemp(prefix="tde-hidpi-private-desktop-selftest-"))
    os.environ.update(poison)
    child = [sys.executable, "-c", "\n".join((
        "import os, sys",
        "required = ('DISPLAY','XAUTHORITY','DBUS_SESSION_BUS_ADDRESS','HOME','TDEHOME','TDETMP','TDEVARTMP','XDG_RUNTIME_DIR','ICEAUTHORITY')",
        "forbidden = ('SESSION_MANAGER','WAYLAND_DISPLAY','XDG_SESSION_TYPE')",
        "bad = [key for key in required if not os.environ.get(key)]",
        "bad += [key for key in forbidden if key in os.environ]",
        "bad += ['DCOPSERVER'] if os.environ.get('DCOPSERVER', '') else []",
        "sys.exit(0 if not bad else (print('bad environment:', bad), 1)[1])",
    ))]
    args = argparse.Namespace(run_dir=str(run_dir), session_root=None, timeout=30, screen="800x600x24")
    try:
        rc = launch(args, {}, child, quiet=True)
        if rc != 0:
            raise IsolationError("poisoned-environment/private-Xvfb end-to-end self-test failed")
    finally:
        import shutil as _shutil
        _shutil.rmtree(run_dir, ignore_errors=True)
    print("PRIVATE_DESKTOP_SELF_TEST static-negative-paths=passed poisoned-vars=cleared "
          "xvfb-association=passed xauth-positive-negative=passed dbus=private", flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--run-dir")
    parser.add_argument("--session-root", help="existing private child directory for TDE/XDG state")
    parser.add_argument("--timeout", type=float, default=0,
                        help="target wall timeout in seconds (0 means unlimited)")
    parser.add_argument("--screen", default="1600x1200x24")
    parser.add_argument("--env", action="append", default=[], metavar="KEY=VALUE")
    parser.add_argument("--self-test", action="store_true")
    parser.add_argument("command", nargs=argparse.REMAINDER,
                        help="target argv, after --")
    args = parser.parse_args()
    try:
        if args.self_test:
            self_test()
            return 0
        command = args.command
        if command and command[0] == "--":
            command = command[1:]
        explicit = parse_env(args.env)
        if not args.run_dir:
            raise IsolationError("--run-dir is required")
        return launch(args, explicit, command)
    except IsolationError as exc:
        print("PRIVATE_DESKTOP_REFUSED: " + str(exc), file=sys.stderr)
        return 86
    except KeyboardInterrupt:
        return 130


if __name__ == "__main__":
    sys.exit(main())
