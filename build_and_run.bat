@echo off
setlocal
cd /d "%~dp0"

set "GCC_EXE="
where gcc >nul 2>nul
if %errorlevel%==0 (
    set "GCC_EXE=gcc"
) else if exist "C:\Program Files\CodeBlocks\MinGW\bin\gcc.exe" (
    set "GCC_EXE=C:\Program Files\CodeBlocks\MinGW\bin\gcc.exe"
    set "PATH=C:\Program Files\CodeBlocks\MinGW\bin;%PATH%"
) else if exist "C:\msys64\mingw64\bin\gcc.exe" (
    set "GCC_EXE=C:\msys64\mingw64\bin\gcc.exe"
    set "PATH=C:\msys64\mingw64\bin;%PATH%"
) else if exist "C:\mingw64\bin\gcc.exe" (
    set "GCC_EXE=C:\mingw64\bin\gcc.exe"
    set "PATH=C:\mingw64\bin;%PATH%"
) else if exist "C:\MinGW\bin\gcc.exe" (
    set "GCC_EXE=C:\MinGW\bin\gcc.exe"
    set "PATH=C:\MinGW\bin;%PATH%"
)

if "%GCC_EXE%"=="" (
    echo Error: GCC compiler was not found in PATH or standard MinGW folders.
    echo Please install MinGW-w64 / GCC and try again.
    pause
    exit /b 1
)

if not exist "build" mkdir "build"
if not exist "data" mkdir "data"

echo Building SmartCalc...
"%GCC_EXE%" -std=c11 -Wall -Wextra -pedantic -Werror -O2 -Iinclude ^
    src\main.c src\input.c src\mathematical.c src\health.c src\converter.c src\history.c src\utils.c ^
    -o build\smartcalc.exe -lm

if errorlevel 1 (
    echo.
    echo Build failed. Please review the compiler errors above.
    pause
    exit /b 1
)

echo Build succeeded. Starting SmartCalc...
echo.
"build\smartcalc.exe"
set "EXIT_CODE=%errorlevel%"

echo.
pause
exit /b %EXIT_CODE%
