#!/usr/bin/env python3
"""
fetch_zig.py - install the Zig C cross compiler from PyPI (no root required).

Zig ships a complete, self contained C compiler with a built-in libc and
compiler-rt for `thumb-freestanding-eabihf`, so it can be used as a drop-in
replacement for arm-none-eabi-gcc if no ARM toolchain is installed:

    python3 tools/fetch_zig.py            # installs into tools/zig-<version>/
    export PATH="$PWD/tools/zig/bin:$PATH"
    make TOOLCHAIN=zig

The package is downloaded from https://pypi.org/project/ziglang/ .
"""
import os
import subprocess
import sys

PACKAGE = "ziglang"
HERE = os.path.dirname(os.path.abspath(__file__))
TARGET_DIR = os.path.join(HERE, "zig")


def main():
    if os.path.isdir(os.path.join(TARGET_DIR, "lib")):
        print("Zig already installed in %s" % TARGET_DIR)
        return

    print("Installing %s into %s" % (PACKAGE, TARGET_DIR))
    subprocess.check_call([
        sys.executable, "-m", "pip", "install", "--no-input",
        "--target", TARGET_DIR, PACKAGE,
    ])

    zig = os.path.join(TARGET_DIR, "ziglang", "zig")
    if not os.path.exists(zig):
        sys.exit("could not find the zig executable in %s" % TARGET_DIR)
    os.chmod(zig, 0o755)

    bindir = os.path.join(TARGET_DIR, "bin")
    os.makedirs(bindir, exist_ok=True)
    link = os.path.join(bindir, "zig")
    if not os.path.exists(link):
        os.symlink(os.path.join("..", "ziglang", "zig"), link)

    print("done: %s/bin/zig --version" % TARGET_DIR)
    print(subprocess.check_output([zig, "version"]).decode().strip())


if __name__ == "__main__":
    main()
