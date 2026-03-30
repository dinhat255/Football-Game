@echo off
REM Build script for Football Game
REM Windows batch file

echo Building Football Game...

REM Add MSYS2 to PATH
SET PATH=C:\msys64\mingw64\bin;%PATH%

REM Create build directory if not exists
if not exist build mkdir build

REM Compile all cpp files in src/
echo Compiling source files...
for %%f in (src\*.cpp) do (
    echo Compiling %%f...
    g++ -std=c++17 -Wall -Wextra -Iinclude -c %%f -o build\%%~nf.o
    if errorlevel 1 goto error
)

REM Link
echo Linking...
g++ build\*.o -o build\football_game.exe -lmingw32 -lSDL2main -lSDL2 -lSDL2_image -lSDL2_ttf
if errorlevel 1 goto error

echo.
echo Build successful! Executable: build\football_game.exe
echo.
goto end

:error
echo.
echo Build failed!
echo.
exit /b 1

:end
