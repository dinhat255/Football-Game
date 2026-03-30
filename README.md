# 2D Football Game - SDL2 C++

Game đá bóng 2D đơn giản với SDL2, 2 người chơi trên cùng 1 máy, mỗi đội 2 cầu thủ.

## Cấu trúc Project

```
FootballGame/
├── src/                    # Source code (.cpp)
├── include/                # Header files (.h)
├── assets/                 # Game assets
│   ├── sprites/           # Sprites (cầu thủ, bóng, elements)
│   │   ├── blue/         # Đội xanh
│   │   ├── red/          # Đội đỏ
│   │   ├── equipment/    # Bóng và đồ dùng
│   │   └── elements/     # Các elements khác
│   ├── tiles/            # Tileset cho sân
│   ├── maps/             # Tilemap data
│   └── fonts/            # Fonts (cho UI, điểm số)
├── build/                 # Build output
├── docs/                  # Documentation
├── Makefile              # Build script
├── main.cpp              # Entry point
└── README.md
```

## Yêu cầu

- **Compiler**: g++ (MinGW-W64) với C++17
- **SDL2**: Core library
- **SDL2_image**: Để load PNG sprites
- **SDL2_ttf**: Để render text (điểm số, UI)
- **SDL2_mixer**: Để phát âm thanh (optional)

## Build Instructions

### Build game:

```bash
make
```

### Run game:

```bash
make run
```

### Clean build files:

```bash
make clean
```

### Rebuild từ đầu:

```bash
make rebuild
```

## Game Design

### Điều khiển

**Đội Xanh (Blue Team)**

- **Player 1**: WASD để di chuyển, SPACE để sút
- **Player 2**: TFGH để di chuyển, R để sút

**Đội Đỏ (Red Team)**

- **Player 3**: IJKL để di chuyển, O để sút
- **Player 4**: Arrow keys để di chuyển, Right Shift để sút

### Gameplay

- 2 đội, mỗi đội 2 cầu thủ
- Ghi bàn vào khung thành đối phương
- Local multiplayer (cùng màn hình, cùng keyboard)
- Tilemap cho sân bóng

## Assets

Assets từ **Kenney Sports Pack** (CC0 License)

- Sprites cầu thủ màu xanh và đỏ
- Bóng và equipment
- Các elements khác

## Implementation Plan

### Core Classes

1. **Game**: Main game loop, quản lý game state
2. **Player**: Cầu thủ, xử lý input và movement
3. **Ball**: Bóng, physics và collision
4. **TileMap**: Sân bóng với tilemap system

### Features to Implement

- [ ] Window và renderer setup
- [ ] Asset loading (textures)
- [ ] TileMap rendering
- [ ] Player movement và controls
- [ ] Ball physics
- [ ] Player-Ball collision
- [ ] Goal detection
- [ ] Score system
- [ ] UI (hiển thị điểm số)
- [ ] Game states (menu, playing, game over)

## Notes

- Game window: 1280x720
- Tile size: 32x32
- FPS target: 60
- 4 players local multiplayer

## License

Code: [Your License]
Assets: CC0 (Kenney.nl)
