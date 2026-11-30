@echo off
setlocal EnableExtensions EnableDelayedExpansion
cd /d "%~dp0"
title Build Balatro.pak

set "SCRIPT="
if exist "%~dp0tools\make_pak.py" set "SCRIPT=%~dp0tools\make_pak.py"
if not defined SCRIPT if exist "%~dp0make_pak.py" set "SCRIPT=%~dp0make_pak.py"
if not defined SCRIPT (
    echo make_pak.py not found next to this file or in the tools folder.
    goto :fail
)
for %%I in ("%SCRIPT%") do set "SCRIPT_DIR=%%~dpI"

set "EXE="
if exist "%SCRIPT_DIR%Balatro.exe" set "EXE=%SCRIPT_DIR%Balatro.exe"
if not defined EXE if exist "%~dp0Balatro.exe" set "EXE=%~dp0Balatro.exe"
if not defined EXE call :find_steam
if not defined EXE (
    echo Balatro.exe not found.
    echo Put it next to make_pak.py, or install Balatro on Steam.
    goto :fail
)
echo Using: %EXE%

call :find_python
if defined PY goto :have_python
echo Python 3 is not installed. Installing it with winget...
call :winget Python.Python.3.12
call :find_python
if defined PY goto :have_python
echo Could not install Python automatically.
echo Install Python 3 from python.org and tick "Add python.exe to PATH", then run this again.
goto :fail
:have_python

%PY% -c "import PIL" >nul 2>&1
if not errorlevel 1 goto :have_pillow
echo Installing Pillow...
%PY% -m pip install pillow
if errorlevel 1 goto :fail
:have_pillow

set "PATH=!PATH!;%LocalAppData%\Microsoft\WinGet\Links"
where ffmpeg >nul 2>&1
if not errorlevel 1 goto :have_ffmpeg
echo ffmpeg is not installed. Installing it with winget...
call :winget Gyan.FFmpeg
set "PATH=!PATH!;%LocalAppData%\Microsoft\WinGet\Links"
where ffmpeg >nul 2>&1
if not errorlevel 1 goto :have_ffmpeg
echo Could not install ffmpeg automatically.
echo Install it from ffmpeg.org, add it to PATH and run this again.
goto :fail
:have_ffmpeg

%PY% "%SCRIPT%" "%EXE%" "%~dp0Balatro.pak"
if errorlevel 1 goto :fail
echo.
echo Done: %~dp0Balatro.pak
pause
exit /b 0

:fail
echo.
pause
exit /b 1

:find_python
set "PY="
py -3 -c "import sys" >nul 2>&1
if not errorlevel 1 set "PY=py -3"
if defined PY exit /b
python -c "import sys" >nul 2>&1
if not errorlevel 1 set "PY=python"
if defined PY exit /b
for /d %%D in ("%LocalAppData%\Programs\Python\Python3*") do set PY="%%D\python.exe"
exit /b

:winget
where winget >nul 2>&1
if errorlevel 1 exit /b 1
winget install --id %~1 -e --accept-package-agreements --accept-source-agreements
exit /b

:find_steam
set "STEAM="
for /f "tokens=2,*" %%A in ('reg query "HKCU\Software\Valve\Steam" /v SteamPath 2^>nul ^| findstr /i "SteamPath"') do set "STEAM=%%B"
if defined STEAM set "STEAM=!STEAM:/=\!"
call :try "%ProgramFiles(x86)%\Steam"
if defined EXE exit /b
call :try "%ProgramFiles%\Steam"
if defined EXE exit /b
if not defined STEAM exit /b
call :try "!STEAM!"
if defined EXE exit /b
if not exist "!STEAM!\steamapps\libraryfolders.vdf" exit /b
for /f "usebackq delims=" %%L in (`findstr /c:"path" "!STEAM!\steamapps\libraryfolders.vdf"`) do (
    set "LINE=%%L"
    set "LINE=!LINE:"=|!"
    for /f "tokens=4 delims=|" %%P in ("!LINE!") do (
        set "LIB=%%P"
        set "LIB=!LIB:\\=\!"
        call :try "!LIB!"
    )
    if defined EXE exit /b
)
exit /b

:try
if exist "%~1\steamapps\common\Balatro\Balatro.exe" set "EXE=%~1\steamapps\common\Balatro\Balatro.exe"
exit /b
