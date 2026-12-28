# TT-Lang on Windows

TT-Lang is Tenstorrent's Python language for writing your own kernels, the small programs that run on the cores of a card. Its
compiler turns them into C++, and ttnn loads that into the card.

This branch is the port of **TT-Lang 1.1.9.dev111 to Windows 11, for the [tt-wind](https://github.com/SoakLab/tt-wind) driver**.
A community project, not made or supported by Tenstorrent. [한국어](README.ko.md)

- [Versions that belong together](#versions-that-belong-together)
- [Install](#install)
- [Use](#use)
- [Build](#build)
- [What has been tested](#what-has-been-tested)
- [What does not work](#what-does-not-work)
- [What was changed](#what-was-changed)
- [Licences](#licences)

## Versions that belong together

[Which parts you need](https://github.com/SoakLab/tt-wind/blob/p100-p150/docs/which.md) shows how all the Windows ports fit together.

| Part | Version | Needs |
|---|---|---|
| Card | Blackhole p150a, firmware 19.18 | |
| [tt-wind](https://github.com/SoakLab/tt-wind) (the driver, in place of Linux's tt-kmd) | 100.4.8.0 | Windows 11 |
| [ttnn](https://github.com/SoakLab/tt-metal/tree/p150-windows/windows) and its compiler for kernels, `ttnn-sfpi` | 0.81.0.dev20261017+windows2, 7.88.0+windows1 | tt-wind |
| **TT-Lang** | **1.1.9.dev111+windows1** | **ttnn == 0.81.0.dev20261017** |
| Python | 3.13, 64 bit | |

`+windows1` marks the port. A requirement such as `ttnn == 0.81.0.dev20261017` accepts it
([PEP 440](https://peps.python.org/pep-0440/#version-matching)), and `pip` checks the pair.

Upstream builds this version of TT-Lang against tt-metal 0.79. The port uses the newer 0.81, because that is the version that runs
on Windows. tt-metal removed several names in between; `experimental_compute_api_compat.h` brings them back for the
kernels that TT-Lang writes. A kernel in C++ that you wrote yourself has to use the names of 0.81.

## Install

1. Install the driver with the setup program of [tt-wind](https://github.com/SoakLab/tt-wind). `ttwind-info status` must
   show the card.
2. Get the wheels of `ttnn` and `ttnn-sfpi` from the [releases of the tt-metal port](https://github.com/SoakLab/tt-metal/releases)
   and the wheel of `tt-lang` from the [releases here](../../../releases), or [build](#build) them.
3. In the folder with the wheels:

   ```bat
   py -3.13 -m venv venv
   venv\Scripts\activate
   pip install --find-links . "ttnn==0.81.0.dev20261017+windows2" "tt-lang==1.1.9.dev111+windows1"
   pip check
   ```

   `pip` takes PyTorch, NumPy, pydantic, greenlet and the other packages from PyPI, as `requirements-runtime.txt` names them.
4. `tt-lang-setup-tutorials` copies the tutorials into the folder `tutorials`.

Leave out `tt-lang-setup` and `tt-lang-setup-sfpi`, which upstream's guide names: they look for a compiler for kernels to download, and
upstream has none for Windows. It comes with the wheel `ttnn-sfpi`.

Do not run `pip install tt-lang` without the version: PyPI has upstream's packages, which are for Linux only.

## Use

On the card:

```bat
python tutorials\elementwise\step_4_multinode_grid_full.py
```

Without a card, in the simulator. It runs on the CPU and compiles nothing:

```bat
tt-lang-sim tutorials\elementwise\step_4_multinode_grid_full.py
```

The first run of a program compiles its kernels, which takes some seconds for each. They are kept for the next run.

Upstream's [documentation](https://docs.tenstorrent.com/tt-lang/) holds for Windows too, except for what is listed
[below](#what-does-not-work). In the commands, `set NAME=value` takes the place of `export NAME=value`.

If your own files hold Korean or other text beyond English, set `PYTHONUTF8=1`: Python for Windows reads files in the language of the
system unless it is told otherwise.

## Build

Needs Visual Studio 2022 Build Tools with the C++ workload (its CMake and Ninja are used), Python 3.13, Git, about 40 GB of disk
and 32 GB of memory. LLVM takes an hour or more, TT-Lang itself some minutes.

First build ttnn as its [guide](https://github.com/SoakLab/tt-metal/tree/p150-windows/windows#build) says. TT-Lang reads the folder in
which it was built. Then, with short folder names, because Windows refuses paths of more than 260 characters:

```bat
git clone -b windows https://github.com/SoakLab/tt-lang.git C:\tl\src
git clone --filter=blob:none https://github.com/llvm/llvm-project.git C:\tl\llvm
git -C C:\tl\llvm checkout d6b0c1b9a79d5fdd3d6f94ae36adb266930bd68e

py -3.13 -m venv C:\tl\venv
C:\tl\venv\Scripts\python -m pip install -r C:\tl\src\requirements-test.txt setuptools
cd C:\tl\src
windows\build_llvm.cmd C:\tl\llvm C:\tl\l C:\tl\venv 6
windows\build.cmd C:\tl\l\i <folder of tt-metal> C:\tl\b C:\tl\venv 6
C:\tl\venv\Scripts\python windows\make_wheel.py C:\tl\b C:\tl\llvm C:\tl\wheels
```

The number is how many files are compiled at once. Take 2 GB of free memory for each.

## What has been tested

On one PC with one p150a (firmware 19.18, 120 cores, of which ttnn uses 110, tt-wind 100.4.8.0, Windows 11):

| What | Result |
|---|---|
| Programs of `test/python` that compare values or printed text, on the card | 27 of 27 |
| The other programs of `test/python`: compiled up to the kernels for a described p150a, without the card | 127 of 128. The other one is marked as not supported |
| The 13 tutorials, from the wheel, on the card | 10. The other 3 ask for several cards |
| Tests of the compiler (`test/ttlang`, lit) | 591 of 592. `dfb_cumulative_compile_time.py` allows 10 seconds and takes 14 on the PC used here (0.5, 2.4 and 13.7 seconds for 150, 300 and 600 steps) |
| Tests of the bindings | 12 of 12 |
| Tests of the simulator (`test/sim`) | 1,177 passed, 76 skipped, 2 failed as upstream expects |
| Tests of the package | 92 passed, 12 skipped |

Not tested: p100, p300, several cards.

## What does not work

- `tt-lang-setup` and `tt-lang-setup-sfpi`, see [Install](#install).
- **Tracy** (`TTLANG_AUTO_PROFILE` and the performance reports of upstream): ttnn for Windows is built without it.
- **tt-emule**, upstream's emulator of the card, and the Docker images: Linux only. The simulator `tt-lang-sim` works.
- `tt-triage`: not tried.

## What was changed

Upstream's code builds with Clang on Linux and macOS. The changes make it build with Microsoft's compiler and run on Windows; what the
compiler makes stays the same.

| Part | Change |
|---|---|
| CMake files | options for Microsoft's compiler, libraries named with their Windows suffixes, an existing ttnn build is used as it is |
| C++ | places where the language leaves the order of evaluation open or where Clang accepts more than the standard says |
| MLIR type ids | go by name, because `_ttlang` and `TTLangPythonCAPI.dll` both hold MLIR code |
| Names removed from tt-metal | `experimental_compute_api_compat.h`, new places of three headers |
| Simulator | finds its files also when it is installed together with the compiler |
| Python | temporary files go to the system's folder, text files are read as UTF-8, paths with backslashes |
| `setup.py` | requires the Windows port of ttnn, leaves out the files that only a linker reads |

New: this folder and `env/activate.cmd.in`. `git diff 424f099 -- .` shows every change.

## Questions and problems

Please [open an issue](https://github.com/SoakLab/tt-lang/issues) in this repository, in English or Korean. Tenstorrent does not support this port. It helps to give
the command, the whole error text and the versions of Windows, of the driver and of the packages.

## Licences

TT-Lang is under the Apache License 2.0, and so are the changes. The wheel holds code of LLVM and MLIR (Apache License 2.0 with LLVM
exceptions), nanobind (BSD 3-Clause) and robin-map (MIT). Their texts are in the wheel.
