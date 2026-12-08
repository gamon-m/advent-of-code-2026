@echo off
setlocal
set "DAY=%~1"
set "CFG=%~2"
if not defined DAY (
  echo usage: scripts\run.bat dayXX [Debug^|Release] [input-file]
  exit /b 1
)
if not defined CFG set "CFG=Debug"
call "C:\Enter-X64.bat"
if errorlevel 1 exit /b 1
cd /d "%~dp0.."
"build\bin\%CFG%\%DAY%.exe" %3 %4 %5
exit /b %ERRORLEVEL%
