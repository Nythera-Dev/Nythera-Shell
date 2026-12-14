"""Check standalone Shell test programs against this build's Meson test graph."""

import argparse
import json
from pathlib import Path
import re


PRIVATE_BUS = {
    "bluetooth_connect_pass_integration_test.cpp",
    "bluetooth_property_integration_test.cpp",
    "fingerprint_authenticator_integration_test.cpp",
    "job_progress_dbus_integration_test.cpp",
    "notification_reply_integration_test.cpp",
    "polkit_agent_test.cpp",
    "secret_collection_probe_integration_test.cpp",
    "tray_registration_integration_test.cpp",
    "tray_signal_sender_integration_test.cpp",
    "upower_charge_limit_integration_test.cpp",
}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("build", type=Path)
    parser.add_argument("--without-git", action="store_true")
    parser.add_argument("--without-dbus", action="store_true")
    args = parser.parse_args()

    info = args.build / "meson-info"
    tests = json.loads((info / "intro-tests.json").read_text())
    targets = json.loads((info / "intro-targets.json").read_text())
    # Meson includes executable dependencies of wrappers such as dbus-run-session.
    dependencies = {dep for test in tests for dep in test["depends"]}
    registered = {
        Path(source).resolve()
        for target in targets
        if target["type"] == "executable" and target["id"] in dependencies
        for group in target["target_sources"]
        for source in group.get("sources", [])
    }
    root = Path(__file__).resolve().parent
    programs = {
        path.relative_to(root).as_posix()
        for path in root.rglob("*")
        if path.suffix in {".cpp", ".cc", ".cxx", ".c"}
        if re.search(r"^\s*(?:int|auto)\s+main\s*\(", path.read_text(), re.MULTILINE)
    }
    missing = {name for name in programs if root / name not in registered}
    if args.without_git:
        missing.discard("plugin_git_export_test.cpp")
    if args.without_dbus:
        missing -= PRIVATE_BUS

    for name in sorted(missing):
        print(f"Unregistered test program: tests/{name}. Check the Meson executable and test().")
    return int(bool(missing))


if __name__ == "__main__":
    raise SystemExit(main())
