@echo off
rem Configure, build every module (Debug and Release), then run
rem SkRoot, SkFormat, and SkSpreadSheet tests (Debug binaries).
rem Artifacts: windows\lib and windows\bin.
rem Override the generator with SK_VS_GENERATOR (default Visual Studio 17 2022).
setlocal
cd /d "%~dp0"
if "%SK_VS_GENERATOR%"=="" set "SK_VS_GENERATOR=Visual Studio 17 2022"

cmake -G "%SK_VS_GENERATOR%" -A x64 -B build-windows -DSK_PLATFORM=windows
if errorlevel 1 exit /b 1
cmake --build build-windows --parallel
if errorlevel 1 exit /b 1
cmake --build build-windows --target run-tests
exit /b %ERRORLEVEL%
