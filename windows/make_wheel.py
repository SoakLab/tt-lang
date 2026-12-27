# SPDX-FileCopyrightText: (c) 2026 Luxlith
# SPDX-License-Identifier: Apache-2.0
"""Packs a finished build into a wheel and adds the licences of the libraries inside it.

  <Python environment>\\Scripts\\python windows\\make_wheel.py <build folder> <llvm-project folder> <output folder>
"""
import base64
import csv
import hashlib
import importlib.metadata
import io
import os
import pathlib
import shutil
import subprocess
import sys
import tempfile
import zipfile

ROOT = pathlib.Path(__file__).resolve().parents[1]
VERSION = "1.1.9.dev111+windows1"
VCVARS = r"C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat"


def licences(llvm):
    found = {"llvm-project/LICENSE.TXT": (llvm / "LICENSE.TXT").read_bytes()}
    for file in importlib.metadata.files("nanobind"):
        if file.name.upper().startswith("LICENSE"):
            found["nanobind/LICENSE"] = file.locate().read_bytes()
        if file.name == "robin_map.h":
            # Its licence is the first comment of the file.
            header = file.locate().read_text(encoding="utf-8")
            found["robin-map/LICENSE"] = header[: header.index("*/") + 2].encode()
    return found


def digest(data):
    return f"sha256={base64.urlsafe_b64encode(hashlib.sha256(data).digest()).decode().rstrip('=')}"


def repack(source, target, texts, build):
    """Copies the wheel `source` to `target` with `texts` added and without the name of the `build` folder."""
    with zipfile.ZipFile(source) as old, zipfile.ZipFile(
        target, "w", zipfile.ZIP_DEFLATED
    ) as new:
        record = next(n for n in old.namelist() if n.endswith(".dist-info/RECORD"))
        rows = list(csv.reader(io.StringIO(old.read(record).decode())))
        for item in old.infolist():
            if item.filename == record:
                continue
            data = old.read(item)
            if item.filename == "ttl/config.py":
                data = data.replace(build.as_posix().encode(), b"build")
                row = next(r for r in rows if r[0] == item.filename)
                row[1:] = [digest(data), str(len(data))]
            new.writestr(item, data, zipfile.ZIP_DEFLATED)
        for name, data in texts.items():
            path = record.replace("RECORD", f"licenses/{name}")
            new.writestr(path, data)
            rows.insert(-1, [path, digest(data), str(len(data))])
        text = io.StringIO()
        csv.writer(text, lineterminator="\n").writerows(rows)
        new.writestr(record, text.getvalue())


def main():
    if len(sys.argv) != 4:
        sys.exit(__doc__)
    build, llvm, out = (pathlib.Path(p).resolve() for p in sys.argv[1:])
    out.mkdir(parents=True, exist_ok=True)
    env = os.environ | {
        "CMAKE_BINARY_DIR": str(build),
        "TTLANG_VERSION_OVERRIDE": VERSION,
        "PYTHONUTF8": "1",
    }
    with tempfile.TemporaryDirectory() as temp:
        # CMake checks that the build is up to date, and needs the compiler's settings for that.
        script = pathlib.Path(temp) / "wheel.cmd"
        script.write_text(
            f'@call "{VCVARS}" >nul\n'
            f'@"{sys.executable}" -m pip wheel "{ROOT}" --no-deps --no-build-isolation -w "{temp}"\n'
        )
        subprocess.run(["cmd", "/d", "/c", str(script)], env=env, check=True)
        shutil.rmtree(ROOT / "build", ignore_errors=True)  # setuptools leaves it
        shutil.rmtree(ROOT / "tt_lang.egg-info", ignore_errors=True)
        wheel = next(pathlib.Path(temp).glob("*.whl"))
        repack(wheel, out / wheel.name, licences(llvm), build)
    print(out / wheel.name)


if __name__ == "__main__":
    main()
