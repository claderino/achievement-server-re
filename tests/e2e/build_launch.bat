# build the test launcher (console allocator) with MSVC
@echo off
setlocal
set "MSVC=C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Tools\MSVC\14.44.35207"
if not exist "%MSVC%\bin\Hostx64\x64\cl.exe" for /d %%m in ("C:\Program Files (x86)\Microsoft Visual Studio\2022\*\VC\Tools\MSVC\*") do if not defined MSVC2 set "MSVC2=%%~m"
if defined MSVC2 set "MSVC=%MSVC2%"
set "WININC=C:\Program Files (x86)\Windows Kits\10\Include"
for /f "delims=" %%v in ('dir /b /ad "%WININC%\10.0.*" /o-n') do if not defined SDKVER set "SDKVER=%%v"
set "UCRT=%WININC%\%SDKVER%\ucrt"
set "UM=%WININC%\%SDKVER%\um"
set "SHARED=%WININC%\%SDKVER%\shared"
set "WINLIB=C:\Program Files (x86)\Windows Kits\10\Lib\%SDKVER%"
"%MSVC%\bin\Hostx64\x64\cl.exe" /nologo /EHsc /std:c++17 /O2 /MT /DUNICODE /D_UNICODE ^
  /I"%MSVC%\include" /I"%UCRT%" /I"%UM%" /I"%SHARED%" ^
  /Fe:"%~dp0console_launch.exe" "%~dp0console_launch.cpp" ^
  /link /LIBPATH:"%MSVC%\lib\x64" /LIBPATH:"%WINLIB%\ucrt\x64" /LIBPATH:"%WINLIB%\um\x64" kernel32.lib
if errorlevel 1 ( echo LAUNCH BUILD FAILED & exit /b 1 )
echo LAUNCH BUILD OK: %~dp0console_launch.exe
