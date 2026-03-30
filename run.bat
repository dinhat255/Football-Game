@echo off
REM Add MSYS2 to PATH for SDL2 DLLs
SET PATH=C:\msys64\mingw64\bin;%PATH%

REM Run the game
build\football_game.exe
