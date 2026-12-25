#!/usr/bin/env python3
"""Exercise the wagon save codec on the addon alone, without game assets."""

import argparse
import os
from pathlib import Path
import shutil
import subprocess
from tempfile import TemporaryDirectory


ROOT = Path(__file__).resolve().parents[2]
HERE = Path(__file__).resolve().parent


def compiler_path(requested):
    if requested:
        candidates = (requested,)
    elif os.name == "nt":
        candidates = ("cl", "clang-cl", "g++", "clang++")
    else:
        candidates = ("g++", "clang++")
    for candidate in candidates:
        path = shutil.which(candidate)
        if path:
            return path
    raise SystemExit(
        "A C++20 compiler is required. Use a Visual Studio Developer Command Prompt "
        "or specify the compiler executable with --cxx."
    )


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cxx", default=os.environ.get("CXX"), help="C++20 compiler executable")
    args = parser.parse_args()
    compiler = compiler_path(args.cxx)
    source = str(HERE / "host_tests.cpp")
    include = ROOT / "game" / "include"
    with TemporaryDirectory(prefix="dqv-wagon-test-") as directory:
        binary = Path(directory) / ("host-tests.exe" if os.name == "nt" else "host-tests")
        if Path(compiler).stem.lower() in ("cl", "clang-cl"):
            compile_args = ["/nologo", "/std:c++20", "/W4", "/EHsc", f"/I{include}", source, f"/Fe{binary}"]
        else:
            compile_args = ["-std=c++20", "-Wall", "-Wextra", f"-I{include}", source, "-o", str(binary)]
        subprocess.run([compiler, *compile_args], cwd=directory, check=True, timeout=60)
        subprocess.run([binary], cwd=directory, check=True, timeout=15)



if __name__ == "__main__":
    main()
