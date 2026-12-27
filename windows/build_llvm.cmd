@echo off
rem SPDX-FileCopyrightText: (c) 2026 Luxlith
rem SPDX-License-Identifier: Apache-2.0
rem
rem Usage: windows\build_llvm.cmd <llvm-project folder> <LLVM folder> <Python environment> <jobs> [configure]
rem Builds LLVM/MLIR in <LLVM folder>\b and installs it in <LLVM folder>\i. The options are those of
rem cmake\modules\BuildLLVM.cmake; use this script to keep one LLVM for several builds of TT-Lang.
rem Keep the folder short: Windows refuses paths of more than 260 characters.
setlocal
if "%~4"=="" (echo Usage: windows\build_llvm.cmd ^<llvm-project folder^> ^<LLVM folder^> ^<Python environment^> ^<jobs^> & exit /b 1)
call "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1
set PYTHONUTF8=1
set "PY=%~f3\Scripts\python.exe"
rem The sources are UTF-8. _ttlang and the DLL of the C API both hold MLIR code, so type ids must go by name.
rem Keeps the names of these folders out of the messages inside the programs.
set "_CL_=/d1trimfile:%~f1\ /d1trimfile:%~f2\"
set "CFLAGS=/utf-8"
set "CXXFLAGS=/utf-8 /DMLIR_USE_FALLBACK_TYPE_IDS=1"
cmake -G Ninja -S "%~f1\llvm" -B "%~f2\b" -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_COMPILER=cl -DCMAKE_CXX_COMPILER=cl -DCMAKE_INSTALL_PREFIX="%~f2\i" ^
 -DLLVM_ENABLE_PROJECTS=mlir -DLLVM_TARGETS_TO_BUILD=host -DLLVM_INSTALL_UTILS=ON -DLLVM_BUILD_TOOLS=OFF -DLLVM_CCACHE_BUILD=OFF ^
 -DLLVM_ENABLE_ASSERTIONS=ON -DLLVM_ABI_BREAKING_CHECKS=FORCE_OFF -DLLVM_ENABLE_DIA_SDK=OFF ^
 -DLLVM_INCLUDE_TESTS=OFF -DLLVM_INCLUDE_EXAMPLES=OFF -DLLVM_INCLUDE_BENCHMARKS=OFF -DLLVM_INCLUDE_DOCS=OFF ^
 -DLLVM_ENABLE_OCAMLDOC=OFF -DLLVM_ENABLE_LIBEDIT=OFF -DMLIR_INCLUDE_TESTS=OFF -DMLIR_INCLUDE_INTEGRATION_TESTS=OFF ^
 -DMLIR_ENABLE_BINDINGS_PYTHON=ON -DPython3_EXECUTABLE="%PY%" -DPython_EXECUTABLE="%PY%" || exit /b 1
if "%5"=="configure" exit /b 0
cmake --build "%~f2\b" -j %4 --target install || exit /b 1
rem llvm-lit is a Python script that the install step leaves out.
copy /y "%~f2\b\bin\llvm-lit.py" "%~f2\i\bin\" >nul
