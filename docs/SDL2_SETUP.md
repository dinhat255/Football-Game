# SDL2 Setup Guide for Windows

## Prerequisites

### Compiler

- MinGW-W64 với g++ (đã cài đặt ✓)
- C++17 support

### SDL2 Libraries

Bạn cần cài đặt các thư viện SDL2 sau:

#### 1. SDL2 (Core)

- Download: https://www.libsdl.org/download-2.0.php
- Chọn "Development Libraries" cho MinGW
- Giải nén và copy vào thư mục MinGW

#### 2. SDL2_image (Load PNG/JPG)

- Download: https://www.libsdl.org/projects/SDL_image/
- Chọn "Development Libraries" cho MinGW
- **REQUIRED** để load PNG sprites

#### 3. SDL2_ttf (Text rendering)

- Download: https://www.libsdl.org/projects/SDL_ttf/
- **REQUIRED** để hiển thị điểm số và UI text

#### 4. SDL2_mixer (Audio - Optional)

- Download: https://www.libsdl.org/projects/SDL_mixer/
- Optional: Chỉ cần nếu muốn âm thanh

## Installation Steps

### Option 1: Manual Installation

1. Download các Development Libraries (mingw.tar.gz)
2. Giải nén mỗi archive
3. Copy files:
   ```
   include/*.h       → MinGW/include/SDL2/
   lib/*.a           → MinGW/lib/
   bin/*.dll         → MinGW/bin/ (và project folder)
   ```

### Option 2: Package Manager (Recommended)

Nếu dùng MSYS2/MinGW-W64:

```bash
pacman -S mingw-w64-x86_64-SDL2
pacman -S mingw-w64-x86_64-SDL2_image
pacman -S mingw-w64-x86_64-SDL2_ttf
pacman -S mingw-w64-x86_64-SDL2_mixer
```

## Verify Installation

Compile test program:

```bash
g++ main.cpp -o test.exe -lmingw32 -lSDL2main -lSDL2 -lSDL2_image -lSDL2_ttf
```

Nếu không có lỗi → SDL2 đã cài đúng!

## Common Issues

### Issue: "cannot find -lSDL2"

- SDL2 chưa được cài đặt hoặc không trong PATH
- Kiểm tra: `where SDL2.dll`

### Issue: "SDL.h: No such file or directory"

- Header files chưa được copy vào include path
- Copy SDL2 headers vào `MinGW/include/SDL2/`

### Issue: Missing DLL when running

- Copy các .dll files từ `SDL2/bin/` vào thư mục project
- Hoặc thêm SDL2/bin vào system PATH

## Required DLLs

Copy các files sau vào thư mục game hoặc PATH:

- `SDL2.dll`
- `SDL2_image.dll`
- `SDL2_ttf.dll`
- `libpng16-16.dll` (dependency của SDL2_image)
- `zlib1.dll` (dependency của SDL2_image)

## Test SDL2

Chạy test program hiện tại:

```bash
.\game.exe
```

Nếu thấy "SDL2 installed successfully!" → Sẵn sàng!

## Next: Build the Game

Sau khi SDL2 setup xong:

```bash
# Build project
make

# Run game
make run
```

## Links

- SDL2: https://www.libsdl.org/
- SDL2_image: https://www.libsdl.org/projects/SDL_image/
- SDL2_ttf: https://www.libsdl.org/projects/SDL_ttf/
- Kenney Assets: https://kenney.nl/assets/sports-pack
