@echo off
rem SPDX-FileCopyrightText: (c) 2026 SoakLab
rem SPDX-License-Identifier: Apache-2.0
rem
rem Usage: windows\build.cmd <installed LLVM> <tt-metal folder> <build folder> <Python environment> <jobs> [targets]
rem Builds TT-Lang with an installed LLVM (build_llvm.cmd) and a tt-metal folder in which ttnn is built already.
setlocal
if "%~5"=="" (echo Usage: windows\build.cmd ^<installed LLVM^> ^<tt-metal folder^> ^<build folder^> ^<Python environment^> ^<jobs^> [targets] & exit /b 1)
call "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1
set PYTHONUTF8=1
set "LLVM=%~f1"
set "METAL=%~f2"
set "BUILD=%~f3"
set "VENV=%~f4"
set JOBS=%5
rem Keeps the names of these folders out of the messages inside the programs.
for %%i in ("%~dp0..") do set "_CL_=/d1trimfile:%%~fi\ /d1trimfile:%BUILD%\ /d1trimfile:%LLVM%\ /d1trimfile:%VENV%\Lib\site-packages\"
rem The tag v1.1.9 of upstream, the commits from there to the one that this branch comes from, and the port.
if not defined TTLANG_VERSION_OVERRIDE set "TTLANG_VERSION_OVERRIDE=1.1.9.dev111+windows1"
rem ttl.version names the tt-metal commit that this build used.
if not defined TT_METAL_COMMIT for /f %%i in ('git -C "%METAL%" rev-parse HEAD') do set TT_METAL_COMMIT=%%i
if not exist "%BUILD%\build.ninja" (
  cmake -G Ninja -S "%~dp0.." -B "%BUILD%" -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_COMPILER=cl -DCMAKE_CXX_COMPILER=cl ^
   -DMLIR_PREFIX="%LLVM:\=/%" -DTTLANG_EXTERNAL_TT_METAL_DIR="%METAL:\=/%" ^
   -DTTLANG_PYTHON_VENV="%VENV:\=/%" -DPython_EXECUTABLE="%VENV:\=/%/Scripts/python.exe" ^
   -DTTLANG_INSTALL_RUNTIME_REQUIREMENTS=OFF -DTTLANG_INSTALL_DEV_REQUIREMENTS=OFF || exit /b 1
)
shift & shift & shift & shift & shift
if "%1"=="" (cmake --build "%BUILD%" -j %JOBS%) else (cmake --build "%BUILD%" -j %JOBS% --target %1 %2 %3 %4 %5)
