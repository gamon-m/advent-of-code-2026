@echo off
setlocal
set "CFG=%~1"
if not defined CFG set "CFG=Debug"
call "C:\Enter-X64.bat"
if errorlevel 1 exit /b 1
cd /d "%~dp0.."
cmake --build build --config %CFG% --parallel
set RC=%ERRORLEVEL%
exit /b %RC%
