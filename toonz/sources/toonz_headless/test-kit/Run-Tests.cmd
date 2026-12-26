@echo off
setlocal EnableExtensions DisableDelayedExpansion
set "QT_QPA_PLATFORM=offscreen"
set "custom=%~f1"
pushd "%~dp0" || exit /b 2
if not exist results mkdir results
if not exist results\ (
  echo Extract the full archive to a writable directory first.
  if not defined CI pause
  popd
  exit /b 2
)
cd results
set "status=0"
>test-log.txt echo OT-Headless script tests
if defined custom goto single
if not exist "..\examples\*.toonzscript" (
  >>test-log.txt echo Missing examples.
  set "status=1"
  goto finish
)
for %%S in ("..\examples\*.toonzscript") do (
  set "sample=%%~fS"
  call :run
)
goto finish

:single
>>test-log.txt echo Running "%custom%"
"..\toonz_headless.exe" --script "%custom%" >>test-log.txt 2>&1
if not "%errorlevel%"=="0" (set "status=1") else (>>test-log.txt echo PASS)
goto finish

:run
echo Running "%sample%"
>>test-log.txt echo Running "%sample%"
"..\toonz_headless.exe" --script "%sample%" >>test-log.txt 2>&1
if not "%errorlevel%"=="0" (
  >>test-log.txt echo FAIL
  set "status=1"
) else (
  >>test-log.txt echo PASS
)
exit /b 0

:finish
if "%status%"=="0" (>>test-log.txt echo All scripts passed.) else (>>test-log.txt echo A script failed.)
type test-log.txt
echo.
echo Results are in "%CD%"
popd
if not defined CI pause
exit /b %status%
