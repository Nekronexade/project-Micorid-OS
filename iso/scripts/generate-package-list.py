#!/usr/bin/env python3
"""Generate the live-build package list from Micorid's reviewed app profile."""
from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

PACKAGE_NAME = re.compile(r"^[a-z0-9][a-z0-9+.-]*$")


def packages_from_profile(profile: dict) -> list[str]:
    if profile.get("schema_version") != 1:
        raise ValueError("unsupported package profile schema_version")
    if profile.get("base_distribution") != "Debian 13 (Trixie)":
        raise ValueError("the ISO profile must target Debian 13 (Trixie)")
    packages: set[str] = set()
    groups = profile.get("groups")
    if not isinstance(groups, list) or not groups:
        raise ValueError("package profile must contain at least one group")
    for group in groups:
        if not isinstance(group, dict):
            raise ValueError("each package group must be an object")
        if not group.get("install_by_default", False):
            continue
        names = group.get("packages")
        if not isinstance(names, list) or not names:
            raise ValueError(f"default group {group.get('id', '<unknown>')} has no packages")
        for name in names:
            if not isinstance(name, str) or not PACKAGE_NAME.fullmatch(name):
                raise ValueError(f"invalid Debian package name: {name!r}")
            packages.add(name)
    excluded = set(profile.get("excluded_by_default", []))
    if packages & excluded:
        raise ValueError("an excluded package is also selected by a default group")
    return sorted(packages)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--profile",
        type=Path,
        default=Path(__file__).resolve().parents[2] / "applications/package-profile.json",
    )
    parser.add_argument("--output", type=Path, required=True)
    args = parser.parse_args()
    try:
        profile = json.loads(args.profile.read_text(encoding="utf-8"))
        packages = packages_from_profile(profile)
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(
            "# Generated from applications/package-profile.json. Do not edit by hand.\n"
            + "\n".join(packages) + "\n",
            encoding="utf-8",
        )
    except (OSError, json.JSONDecodeError, ValueError) as error:
        print(f"micorid-iso: {error}", file=sys.stderr)
        return 1
    print(f"Generated {len(packages)} default application packages in {args.output}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
