@echo off
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat" x64 >nul 2>&1
cd /d "%~dp0"
echo Building RPGame...
cl /EHsc /std:c++17 /utf-8 /Fe:RPGame.exe main.cpp Entity.cpp Character.cpp Game.cpp
if %ERRORLEVEL% EQU 0 (echo Build SUCCESS) else (echo Build FAILED)
