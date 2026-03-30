# Implementation Guide

## Thứ tự Implementation

### Phase 1: Core Setup ✓

- [x] Project structure
- [x] Header files (constants, classes)
- [x] Makefile / Build script
- [x] Asset organization

### Phase 2: Basic Window và Rendering

1. **Game class (Game.cpp)**
   - SDL_Init
   - Create window và renderer
   - Game loop với delta time
   - Event handling
   - Cleanup

2. **TextureManager (TextureManager.cpp)**
   - Load textures với SDL_image
   - Store trong map với ID
   - Draw helpers

### Phase 3: TileMap System

3. **TileMap class (TileMap.cpp)**
   - Load tilemap từ file
   - Load tileset texture
   - Render tilemap
   - Collision checking (optional)

### Phase 4: Game Objects

4. **Ball class (Ball.cpp)**
   - Load ball sprite
   - Position và velocity
   - Physics: friction, bouncing
   - Render
   - Collision detection

5. **Player class (Player.cpp)**
   - Load player sprites (blue/red)
   - Position và velocity
   - Input handling (WASD, TFGH, etc.)
   - Movement
   - Kick action
   - Render

### Phase 5: Game Logic

6. **Game logic (Game.cpp continued)**
   - Setup 4 players
   - Player-ball collision
   - Ball-goal collision
   - Score tracking
   - Reset after goal

### Phase 6: Polish

7. **UI và Text**
   - SDL_ttf text rendering
   - Display scores
   - Game state messages

8. **Game States**
   - Menu
   - Playing
   - Goal scored
   - Game over

9. **Enhancements**
   - Sound effects (SDL_mixer)
   - Particle effects
   - Better animations
   - AI for single player mode

## Code Files to Create

### src/ directory:

1. `main.cpp` - Replace current test with proper game loop
2. `Game.cpp` - Main game class implementation
3. `Player.cpp` - Player class implementation
4. `Ball.cpp` - Ball class implementation
5. `TileMap.cpp` - TileMap system implementation
6. `TextureManager.cpp` - Texture management implementation

## Key Implementation Notes

### Delta Time

```cpp
Uint32 frameStart = SDL_GetTicks();
// game logic
Uint32 frameTime = SDL_GetTicks() - frameStart;
float deltaTime = frameTime / 1000.0f;
```

### Input Handling

```cpp
const Uint8* keyState = SDL_GetKeyboardState(NULL);
if (keyState[SDL_SCANCODE_W]) {
    // Move player up
}
```

### Collision Detection

```cpp
bool checkCollision(SDL_Rect a, SDL_Rect b) {
    return SDL_HasIntersection(&a, &b);
}
```

### Loading Textures

```cpp
SDL_Surface* surface = IMG_Load(filename.c_str());
SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
SDL_FreeSurface(surface);
```

## Testing Checklist

- [ ] Window opens correctly
- [ ] Tilemap renders
- [ ] 4 players visible
- [ ] Ball visible
- [ ] Player 1 controls work (WASD)
- [ ] Player 2 controls work (TFGH)
- [ ] Player 3 controls work (IJKL)
- [ ] Player 4 controls work (Arrows)
- [ ] Ball moves when kicked
- [ ] Ball physics (friction, bouncing)
- [ ] Player-ball collision
- [ ] Goals detected
- [ ] Score updates
- [ ] Game resets after goal

## Debugging Tips

1. Print positions: `std::cout << "Ball: " << x << ", " << y << std::endl;`
2. Draw debug rectangles: `SDL_RenderDrawRect`
3. Check collision rects visually
4. Test one feature at a time
5. Use breakpoints in VS Code

## Resources

- SDL2 Wiki: https://wiki.libsdl.org/
- Lazy Foo's SDL Tutorial: https://lazyfoo.net/tutorials/SDL/
- Game Programming Patterns: https://gameprogrammingpatterns.com/

## Start Coding!

Bắt đầu với Phase 2: Implement Game class với basic window:

```cpp
// src/Game.cpp
#include "Game.h"
#include "constants.h"

Game::Game() : window(nullptr), renderer(nullptr), running(false) {}

bool Game::init() {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        return false;
    }

    window = SDL_CreateWindow(
        WINDOW_TITLE.c_str(),
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        WINDOW_WIDTH,
        WINDOW_HEIGHT,
        SDL_WINDOW_SHOWN
    );

    if (!window) return false;

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) return false;

    running = true;
    return true;
}

// ... implement other methods
```
