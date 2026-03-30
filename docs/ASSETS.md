# Assets Documentation

## Sprites Available

### Blue Team Players (assets/sprites/blue/)

- `characterBlue (1).png` to `characterBlue (14).png` - Các sprite animation cho cầu thủ đội xanh
- Sử dụng cho đội 1 (Player 1 và Player 2)

### Red Team Players (assets/sprites/red/)

- `characterRed (1).png` to `characterRed (14).png` - Các sprite animation cho cầu thủ đội đỏ
- Sử dụng cho đội 2 (Player 3 và Player 4)

### Equipment (assets/sprites/equipment/)

- `ball_football.png` - Bóng đá
- `ball_soccer.png` - Bóng đá (alternative)
- Các sprites khác: cone, goal net, etc.

### Elements (assets/sprites/elements/)

- Cờ, biển báo, và các elements trang trí sân
- Có thể dùng cho UI hoặc background decorations

## Sprites Usage Guide

### Player Sprites

Mỗi character có 14 frames animation:

- Standing/Idle
- Walking/Running (4-8 directions)
- Kicking animation

**Recommended sprite for basic setup:**

- Blue team: `characterBlue (1).png` (standing pose)
- Red team: `characterRed (1).png` (standing pose)

### Ball Sprites

- `ball_football.png` - Main ball sprite (16x16 hoặc 32x32)

### Loading Sprites Example

```cpp
// In your code:
SDL_Texture* bluePlayer = TextureManager::getInstance()
    .loadTexture("assets/sprites/blue/characterBlue (1).png", renderer);

SDL_Texture* redPlayer = TextureManager::getInstance()
    .loadTexture("assets/sprites/red/characterRed (1).png", renderer);

SDL_Texture* ball = TextureManager::getInstance()
    .loadTexture("assets/sprites/equipment/ball_football.png", renderer);
```

## Tilemap

### Field Tilemap (assets/maps/field.txt)

- 40x22 tiles (1280x704 pixels với 32x32 tile size)
- Format: Plain text, mỗi số là tile ID
- Tile IDs:
  - 0: Grass (sân cỏ)
  - 1: White lines (vạch sân)
  - 2: Goal area (optional)

### Creating Custom Tilesets

Bạn cần tạo tileset image với các tiles:

- Grass tile (32x32)
- White line tile (32x32)
- Goal tiles

Đặt trong `assets/tiles/field_tileset.png`

## Recommended Initial Sprites

Để bắt đầu nhanh, sử dụng:

1. **Player 1 (Blue)**: `assets/sprites/blue/characterBlue (1).png`
2. **Player 2 (Blue)**: `assets/sprites/blue/characterBlue (2).png`
3. **Player 3 (Red)**: `assets/sprites/red/characterRed (1).png`
4. **Player 4 (Red)**: `assets/sprites/red/characterRed (2).png`
5. **Ball**: `assets/sprites/equipment/ball_football.png`

## Next Steps

1. Load sprites với SDL2_image
2. Render sprites tại các vị trí cầu thủ
3. Implement player movement
4. Implement ball physics
5. Add collision detection
6. Add animations (cycle through sprite frames)

## License

All assets from Kenney.nl are CC0 (Public Domain)

- Free to use for any purpose
- No attribution required (but appreciated)
