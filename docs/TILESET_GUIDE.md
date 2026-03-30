# Creating a Simple Tileset

## Quick Tileset Creation

Để bắt đầu nhanh, bạn có thể tạo tileset đơn giản với 2 tiles:

### Option 1: Simple Colored Tiles (Dễ nhất)

Tạo file `assets/tiles/field_tileset.png` với 2 tiles 32x32:

```
[Tile 0: Grass] [Tile 1: White Line]
   (Green)          (White)
```

**Kích thước image**: 64x32 (2 tiles ngang)

**Cách tạo nhanh:**

1. Mở Paint hoặc image editor
2. Tạo image 64x32 pixels
3. Fill:
   - 0-31 pixels: RGB(34, 139, 34) - Green grass
   - 32-63 pixels: RGB(255, 255, 255) - White line
4. Save as `field_tileset.png`

### Option 2: Use Kenney Assets

Kenney có sẵn ground tiles trong pack:

```
kenney_sports-pack/PNG/Elements/
```

Tìm các tiles như:

- Ground/grass tiles
- Line tiles

### Option 3: Online Tileset Generators

- Tile Studio: https://tilestudio.co/
- Pixilart: https://www.pixilart.com/
- Piskel: https://www.piskelapp.com/

## Tileset Layout

```
field_tileset.png (64x32 - 2 tiles)
┌────────┬────────┐
│ Tile 0 │ Tile 1 │
│ Grass  │  Line  │
│ 32x32  │ 32x32  │
└────────┴────────┘
```

## Using the Tileset

In your TileMap code:

```cpp
// Load tileset
tilesetTexture = IMG_LoadTexture(renderer, "assets/tiles/field_tileset.png");

// Render tile at position
SDL_Rect srcRect = {tileID * TILE_SIZE, 0, TILE_SIZE, TILE_SIZE};
SDL_Rect destRect = {x * TILE_SIZE, y * TILE_SIZE, TILE_SIZE, TILE_SIZE};
SDL_RenderCopy(renderer, tilesetTexture, &srcRect, &destRect);
```

## Minimum Viable Tileset

Bạn chỉ cần 2 tiles để bắt đầu:

1. **Tile 0** - Grass (màu xanh lá)
2. **Tile 1** - White line (màu trắng)

Sau đó có thể expand thêm: 3. **Tile 2** - Goal area 4. **Tile 3** - Corner arc 5. Etc.

## Test Your Tileset

Sau khi tạo tileset, test bằng cách:

1. Load texture trong code
2. Render 1 tile ở góc màn hình
3. Verify kích thước và màu sắc đúng
4. Render full tilemap từ `assets/maps/field.txt`
