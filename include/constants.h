#ifndef CONSTANTS_H
#define CONSTANTS_H

#include <SDL2/SDL.h>
#include <string>

// Window settings
const int WINDOW_WIDTH = 1088; // 17 tiles * 64
const int WINDOW_HEIGHT = 576; // 9 tiles * 64
const std::string WINDOW_TITLE = "2D Football Game";

// Game settings
const int FPS = 60;
const int FRAME_DELAY = 1000 / FPS;

// Field dimensions (tilemap)
const int FIELD_WIDTH = 17; // tiles
const int FIELD_HEIGHT = 9; // tiles
const int TILE_SIZE = 64;

// Player settings
const int PLAYERS_PER_TEAM = 2;
const float PLAYER_SPEED = 200.0f;
const int PLAYER_SIZE = 32;
const float KICK_COOLDOWN = 0.3f;       // Seconds between kicks
const float POSSESSION_MIN_TIME = 0.2f; // Min time before can shoot
const float DRIBBLE_OFFSET =
    18.0f; // Ball offset when dribbling (keep in collision)
const float SHOOT_OFFSET = 30.0f;   // Ball offset when shooting (push away)
const float DRIBBLE_FORCE = 150.0f; // Low force for dribbling
const float SHOOT_FORCE = 2000.0f;  // High force for shooting

// Ball settings
const float BALL_SPEED = 300.0f;
const int BALL_SIZE = 16;

// Goal area boundaries (players cannot enter these zones)
const int LEFT_GOAL_AREA_X = 0;
const int LEFT_GOAL_AREA_WIDTH = 60;  // Width of left goal area
const int RIGHT_GOAL_AREA_X = 1028;   // Start of right goal area (1088-30)
const int RIGHT_GOAL_AREA_WIDTH = 30; // Width of right goal area

// Goal position and size (for ball collision detection)
const int GOAL_Y = 226;        // Y position of goals (224 + 32)
const int GOAL_HEIGHT = 124;   // Height of goal (64 - 32, minimum for scoring)
const int LEFT_GOAL_X = 0;     // Left goal X position
const int RIGHT_GOAL_X = 1024; // Right goal X position
const int GOAL_BACK_WALL_OFFSET = 32; // Invisible wall behind goal (32px deep)

// Team colors
enum Team { TEAM_BLUE, TEAM_RED };

// Player controls
// Player 1 (Blue Team - Player 1)
const int P1_UP = SDLK_w;
const int P1_DOWN = SDLK_s;
const int P1_LEFT = SDLK_a;
const int P1_RIGHT = SDLK_d;
const int P1_KICK = SDLK_SPACE;

// Player 2 (Blue Team - Player 2)
const int P2_UP = SDLK_t;
const int P2_DOWN = SDLK_g;
const int P2_LEFT = SDLK_f;
const int P2_RIGHT = SDLK_h;
const int P2_KICK = SDLK_r;

// Player 3 (Red Team - Player 1)
const int P3_UP = SDLK_i;
const int P3_DOWN = SDLK_k;
const int P3_LEFT = SDLK_j;
const int P3_RIGHT = SDLK_l;
const int P3_KICK = SDLK_o;

// Player 4 (Red Team - Player 2)
const int P4_UP = SDLK_UP;
const int P4_DOWN = SDLK_DOWN;
const int P4_LEFT = SDLK_LEFT;
const int P4_RIGHT = SDLK_RIGHT;
const int P4_KICK = SDLK_RSHIFT;

// Asset paths
const std::string ASSETS_PATH = "assets/";
const std::string SPRITES_PATH = ASSETS_PATH + "sprites/";
const std::string TILES_PATH = ASSETS_PATH + "tiles/";
const std::string MAPS_PATH = ASSETS_PATH + "maps/";

#endif // CONSTANTS_H
