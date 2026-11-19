#!/usr/bin/env python3
"""
PlatformIO integration script for cangen.
This script runs as a prebuild step when cangen is used as a library dependency.
"""

import os
import subprocess
from pathlib import Path

import SCons.Action

Import("env")


def can_import_cangen(python: str) -> bool:
    result = subprocess.run(
        [python, "-c", "import cangen.__main__"],
        stdout=subprocess.DEVNULL,
        stderr=subprocess.DEVNULL,
    )
    return result.returncode == 0


def venv_python(venv: Path) -> Path:
    if os.name == "nt":
        return venv / "Scripts" / "python.exe"
    return venv / "bin" / "python"


python_exe = env.subst("$PYTHONEXE")
cangen_dir = (
    Path(env.subst("$PROJECT_LIBDEPS_DIR"))
    / env.subst("$PIOENV")
    / "cangen"
)
if not cangen_dir.is_dir():
    cangen_dir = Path(env.Dir(".").abspath)

# `pio` may be installed with an externally managed system Python, where
# `pip install` is blocked by PEP 668. Use a small cached virtualenv in that
# case instead of modifying the system or requiring PlatformIO's private venv.
if not can_import_cangen(python_exe):
    core_dir = Path(
        os.environ.get("PLATFORMIO_CORE_DIR", Path.home() / ".platformio")
    )
    venv_dir = core_dir / "cangen-venv"
    venv_py = venv_python(venv_dir)

    if not venv_py.exists():
        print(f"[cangen] Creating virtualenv at {venv_dir}")
        subprocess.run([python_exe, "-m", "venv", str(venv_dir)], check=True)

    if not can_import_cangen(str(venv_py)):
        print(f"[cangen] Installing cangen into {venv_dir}")
        subprocess.run(
            [str(venv_py), "-m", "pip", "install", "-e", str(cangen_dir)],
            check=True,
        )

    python_exe = str(venv_py)

proj_dir = env.subst("$PROJECT_DIR")

cmd = [python_exe, "-m", "cangen", proj_dir]
action = SCons.Action.CommandAction(cmd)
result = env.Execute(action)

if result == 0:
    print("[cangen] Success!")
else:
    print(f"[cangen] ERROR: {result} processing command '{cmd}'")
    exit(1)
