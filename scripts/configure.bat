@echo off
setlocal
call "C:\Enter-X64.bat"
if errorlevel 1 exit /b 1
cd /d "%~dp0.."
cmake -S . -B build -G "Ninja Multi-Config" -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
set RC=%ERRORLEVEL%
exit /b %RC%
