
@echo off
setlocal

pushd "%~dp0" || (
    echo Could not enter the project folder.
    exit /b 1
)

where mingw32-make >nul 2>&1
if not errorlevel 1 (
    call mingw32-make -j4
) else (
    where make >nul 2>&1
    if errorlevel 1 (
        echo Could not find mingw32-make or make. Add MSYS2 MinGW to PATH.
        popd
        exit /b 1
    )
    call make -j4
)

if errorlevel 1 goto build_failed

if not exist "bin\main.exe" (
    echo Executable not found. Skipping game launch.
    goto finish
)

pushd "bin" || (
    echo Could not enter the bin folder.
    set "RESULT=1"
    goto finish
)

main.exe
set "RESULT=%ERRORLEVEL%"
popd
goto finish

:build_failed
echo Build failed; the game was not started.
set "RESULT=1"

:finish
popd
exit /b %RESULT%
