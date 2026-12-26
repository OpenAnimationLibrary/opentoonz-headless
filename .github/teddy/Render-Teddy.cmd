@echo off
setlocal EnableExtensions DisableDelayedExpansion
set "status=1"
set "QT_QPA_PLATFORM=windows"
set "TEDDY_FRAMES=36"
if /i "%~1"=="still" set "TEDDY_FRAMES=1"
if /i "%~1"=="offscreen" set "QT_QPA_PLATFORM=offscreen"
if not "%~1"=="" if /i not "%~1"=="still" if /i not "%~1"=="offscreen" (
  echo Usage: Render-Teddy.cmd [still or offscreen]
  goto finish
)
set "OT_HEADLESS_GL_TRACE=1"
pushd "%~dp0" || goto startupError
set "TEDDY_ROOT=%CD%"
set "out=results\run-%RANDOM%-%RANDOM%"
mkdir "%out%" || goto outputError
cd "%out%" || goto outputError
mkdir vector || goto outputError
set "script=%TEDDY_ROOT%\scripts\Teddy.toonzscript"
if "%TEDDY_FRAMES%"=="1" (
  >Still.toonzscript echo var stillOnly = true;
  type "%script%" >>Still.toonzscript || goto outputError
  set "script=Still.toonzscript"
)
echo Rendering %TEDDY_FRAMES% frame^(s^) with Qt platform %QT_QPA_PLATFORM%...
echo Output: "%CD%"
>test-log.txt echo Qt platform: %QT_QPA_PLATFORM%
"%TEDDY_ROOT%\toonz_headless.exe" --script "%script%" >>test-log.txt 2>&1
set "status=%ERRORLEVEL%"
>>test-log.txt echo Renderer exit code: %status%
if not "%status%"=="0" goto failed
powershell.exe -NoLogo -NoProfile -NonInteractive -Command "$ErrorActionPreference='Stop'; & ([scriptblock]::Create([IO.File]::ReadAllText((Join-Path $env:TEDDY_ROOT 'scripts\Validate-Teddy.ps1'))))" >validation.log 2>&1
set "status=%ERRORLEVEL%"
type validation.log >>test-log.txt
>>test-log.txt echo Validator exit code: %status%
if not "%status%"=="0" goto failed
type validation.log
if "%TEDDY_FRAMES%"=="1" (
  echo Open Teddy.0001.png for the quick test.
) else (
  copy /y "%TEDDY_ROOT%\scripts\Play.html" Play.html >nul || goto outputError
  echo Open Play.html here to watch the PNGs.
)
if /i not "%CI%"=="true" start "" explorer.exe "%CD%"
goto done

:failed
type test-log.txt
echo FAILED. See the log for details.
:done
echo Log: "%CD%\test-log.txt"
popd
goto finish

:outputError
set "status=1"
popd
:startupError
echo Extract the entire kit to a writable folder and try again.
:finish
if /i not "%CI%"=="true" pause
exit /b %status%
