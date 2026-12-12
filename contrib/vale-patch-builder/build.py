#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-2.0-only
"""Build ValePatchBuilder.

The tool is a single translation unit plus StormLib. StormLib's source list is
read from dep/StormLib/CMakeLists.txt, so this script does not need CMake.

Usage:
    python3 contrib/vale-patch-builder/build.py linux
    python3 contrib/vale-patch-builder/build.py windows      (MinGW-w64)
    python3 contrib/vale-patch-builder/build.py windows32

Linux needs zlib and bzip2 development headers. If they are not in the default
location, point VALE_DEVROOT at a prefix that contains usr/include and
usr/lib/x86_64-linux-gnu.

The Windows cross-build looks for the MinGW binaries in VALE_MINGW_BIN
(default: /usr/bin) and uses the x86_64-w64-mingw32 / i686-w64-mingw32 prefix.
"""

from __future__ import annotations

import os
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
STORMLIB = ROOT / "dep" / "StormLib"
SRC = STORMLIB / "src"
DEVROOT = Path(os.environ["VALE_DEVROOT"]) if os.environ.get("VALE_DEVROOT") else None
MINGW = Path(os.environ.get("VALE_MINGW_BIN", "/usr/bin"))


def source_lists():
    text = (STORMLIB / "CMakeLists.txt").read_text(encoding="utf-8")
    lists = {}
    for match in re.finditer(r"set\((\w+_FILES)\s*(.*?)\)", text, re.S):
        name, body = match.group(1), match.group(2)
        lists[name] = re.findall(r"src/[\w./+-]+\.(?:cpp|c)", body)
    return lists


def build(target: str, jobs: int | None = None):
    lists = source_lists()
    common = lists["SRC_FILES"] + lists["TOMCRYPT_FILES"] + lists["TOMMATH_FILES"]

    if target in ("windows", "windows32"):
        files = common + lists["ZLIB_BZIP2_FILES"]
        prefix = "x86_64-w64-mingw32" if target == "windows" else "i686-w64-mingw32"
        cc = str(MINGW / (prefix + "-gcc-posix"))
        cxx = str(MINGW / (prefix + "-g++-posix"))
        arch = str(MINGW / (prefix + "-ar"))
        defines = ["-D_7ZIP_ST", "-DBZ_STRICT_ANSI", "-DWIN32", "-DUNICODE", "-D_UNICODE"]
        if target == "windows":
            # libtommath assumes 64-bit "unsigned long" when __x86_64__ is set,
            # which is false for 64-bit Windows (LLP64). Use 16-bit digits.
            defines.append("-DMP_16BIT")
        out = HERE / ("build-win" if target == "windows" else "build-win32")
        exe = HERE / ("ValePatchBuilder-64bit.exe" if target == "windows" else "ValePatchBuilder.exe")
        ldflags = ["-static", "-static-libgcc", "-static-libstdc++",
                   "-lwininet", "-lshell32", "-lole32", "-luuid"]
    elif target == "linux":
        files = common
        cc = "gcc"
        cxx = "g++"
        arch = "ar"
        defines = ["-D_7ZIP_ST", "-DBZ_STRICT_ANSI"]
        out = HERE / "build-linux"
        exe = HERE / "vale-patch-builder"
        ldflags = ["-lz", "-lbz2"]
    else:
        raise SystemExit("unknown target (use linux, windows or windows32)")

    inc = [f"-I{SRC}"]
    if DEVROOT:
        inc.append(f"-I{DEVROOT}/usr/include")

    out.mkdir(parents=True, exist_ok=True)
    objdir = out / "obj"
    objdir.mkdir(parents=True, exist_ok=True)

    def compile_one(rel: str):
        src = STORMLIB / rel
        obj = objdir / (rel.replace("/", "_") + ".o")
        if obj.exists() and obj.stat().st_mtime > src.stat().st_mtime:
            return obj
        compiler = cxx if rel.endswith(".cpp") else cc
        cmd = [compiler, "-O2", "-fno-strict-aliasing", "-Wno-narrowing", *defines, *inc,
               "-c", str(src), "-o", str(obj)]
        subprocess.run(cmd, check=True)
        return obj

    jobs = jobs or (os.cpu_count() or 4)
    with ThreadPoolExecutor(max_workers=jobs) as pool:
        objs = list(pool.map(compile_one, files))

    lib = out / "libstorm.a"
    if lib.exists():
        lib.unlink()
    subprocess.run([arch, "rcs", str(lib), *map(str, objs)], check=True)

    main_obj = out / "main.o"
    if main_obj.exists():
        main_obj.unlink()
    subprocess.run([cxx, "-std=c++17", "-O2", *defines, *inc,
                    "-c", str(HERE / "main.cpp"), "-o", str(main_obj)], check=True)

    if exe.exists():
        exe.unlink()
    link = [cxx, "-o", str(exe), str(main_obj), str(lib), *ldflags]
    if target in ("windows", "windows32"):
        link.insert(1, "-municode")  # wmain
    if DEVROOT:
        link.insert(1, f"-L{DEVROOT}/usr/lib/x86_64-linux-gnu")
    subprocess.run(link, check=True)
    print(f"built {exe} ({exe.stat().st_size} bytes)")


if __name__ == "__main__":
    build(sys.argv[1] if len(sys.argv) > 1 else "linux")
