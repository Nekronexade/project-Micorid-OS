#!/usr/bin/env python3
"""Build Horizon assets and the native KDE settings module without installing them."""
from pathlib import Path
import argparse
import os
import shutil
import subprocess
import sys

THEME = Path(__file__).resolve().parents[1]
ROOT = THEME.parent
VERSION = "0.3.0"
SOURCE_DATE_EPOCH = 1_704_067_200


def fail(message: str) -> int:
    print(message, file=sys.stderr)
    return 2


def copy_into_stage(source: Path, destination: Path) -> None:
    """Copy a manifest source into a shared tree without replacing any file."""
    if source.is_symlink():
        raise ValueError(f"Symlinks are not allowed in package sources: {source}")
    if source.is_dir():
        if destination.exists() and (destination.is_symlink() or not destination.is_dir()):
            raise FileExistsError(f"A non-directory already occupies {destination}")
        destination.mkdir(parents=True, exist_ok=True)
        for child in sorted(source.iterdir(), key=lambda item: item.name):
            copy_into_stage(child, destination / child.name)
        return
    if not source.is_file():
        raise ValueError(f"Unsupported package source: {source}")
    if destination.exists() or destination.is_symlink():
        raise FileExistsError(f"Refusing to overwrite package file: {destination}")
    destination.parent.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(source, destination)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--output", type=Path, default=None,
                        help="new .deb output path inside the repository (must not exist)")
    args = parser.parse_args()

    dpkg_deb = shutil.which("dpkg-deb")
    if not dpkg_deb:
        return fail("dpkg-deb is required; no package was built.")
    architecture_result = subprocess.run(["dpkg", "--print-architecture"], capture_output=True, text=True, check=False)
    if architecture_result.returncode:
        return fail("dpkg could not determine the package architecture.")
    architecture = architecture_result.stdout.strip()
    output = args.output.expanduser() if args.output else ROOT / "dist" / f"micorid-horizon_{VERSION}_{architecture}.deb"
    if not output.is_absolute():
        output = ROOT / output
    output = output.resolve()
    if not output.is_relative_to(ROOT):
        return fail("Output must be inside the MicoridOS repository.")
    if output.exists():
        return fail(f"Refusing to overwrite existing package: {output}")

    build_dir = ROOT / "build"
    build_dir.mkdir(exist_ok=True)
    stage_base = build_dir / f"micorid-horizon-{VERSION}-{output.stem}-stage"
    stage = stage_base
    suffix = 1
    while stage.exists():
        stage = stage_base.with_name(f"{stage_base.name}-{suffix}")
        suffix += 1

    control_template = THEME / "packaging/debian/control"
    manifest = THEME / "packaging/install-manifest.tsv"
    if not control_template.is_file() or not manifest.is_file():
        return fail("Package control or install manifest is missing.")

    stage.mkdir()
    (stage / "DEBIAN").mkdir()
    control_data = control_template.read_text(encoding="utf-8")
    control_data = control_data.replace("Architecture: any", f"Architecture: {architecture}")
    (stage / "DEBIAN/control").write_text(control_data, encoding="utf-8")
    for line_number, raw_line in enumerate(manifest.read_text(encoding="utf-8").splitlines(), 1):
        line = raw_line.strip()
        if not line or line.startswith("#"):
            continue
        fields = raw_line.split("\t")
        if len(fields) != 2:
            return fail(f"Manifest line {line_number} must contain exactly one tab.")
        source_rel, destination_rel = (field.strip() for field in fields)
        source_path = THEME / source_rel
        if source_path.is_symlink():
            return fail(f"Symlink package source is not allowed at line {line_number}: {source_rel}")
        source = source_path.resolve()
        if not source.is_relative_to(THEME) or not source.exists():
            return fail(f"Missing or unsafe manifest source at line {line_number}: {source_rel}")
        if not destination_rel.startswith("/") or ".." in Path(destination_rel).parts:
            return fail(f"Unsafe package destination at line {line_number}: {destination_rel}")
        destination = stage / destination_rel.lstrip("/")
        try:
            copy_into_stage(source, destination)
        except (FileExistsError, ValueError, OSError) as exc:
            return fail(f"Cannot stage manifest line {line_number} ({destination_rel}): {exc}")

    # Build the native KDE System Settings module into the package stage.
    cmake = shutil.which("cmake")
    if not cmake:
        return fail("cmake is required to build the Micorid Horizon System Settings module.")
    kcm_build = build_dir / "appearance-kcm"
    configure = subprocess.run(
        [cmake, "-S", str(THEME / "appearance-kcm"), "-B", str(kcm_build),
         "-DCMAKE_BUILD_TYPE=Release", "-DCMAKE_INSTALL_PREFIX=/usr"],
        cwd=ROOT, check=False,
    )
    if configure.returncode:
        return fail("CMake configuration failed; install the KF6/Qt6 development dependencies.")
    compile_result = subprocess.run(
        [cmake, "--build", str(kcm_build), "--parallel", "2"], cwd=ROOT, check=False
    )
    if compile_result.returncode:
        return fail("The Horizon System Settings module did not compile.")
    install_env = os.environ.copy()
    install_env["DESTDIR"] = str(stage)
    install_result = subprocess.run(
        [cmake, "--install", str(kcm_build)], cwd=ROOT, env=install_env, check=False
    )
    if install_result.returncode:
        return fail("Could not stage the Horizon System Settings module.")

    # Normalize every staged mtime so package archive metadata is repeatable.
    for path in [stage, *stage.rglob("*")]:
        os.utime(path, (SOURCE_DATE_EPOCH, SOURCE_DATE_EPOCH), follow_symlinks=False)

    output.parent.mkdir(parents=True, exist_ok=True)
    env = os.environ.copy()
    env["SOURCE_DATE_EPOCH"] = str(SOURCE_DATE_EPOCH)
    result = subprocess.run(
        [dpkg_deb, "--build", "--root-owner-group", "--uniform-compression", str(stage), str(output)],
        cwd=ROOT, env=env, check=False,
    )
    if result.returncode:
        return fail("dpkg-deb failed; staging files were retained for inspection.")
    print(f"Built {output.relative_to(ROOT)}")
    print(f"Staging tree retained at {stage.relative_to(ROOT)}; nothing was installed or removed.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
