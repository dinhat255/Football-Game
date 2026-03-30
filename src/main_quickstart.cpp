// QUICK START - First Implementation
// Bắt đầu code với file này

#include "Ball.h"
#include "Goal.h"
#include "Player.h"
#include "TileMap.h"
#include "constants.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// Temporary main for quick testing
// Replace this với proper Game class sau

int main(int argc, char *argv[]) {
  std::cout << "Starting Football Game..." << std::endl;

  // Initialize SDL
  if (SDL_Init(SDL_INIT_VIDEO) < 0) {
    std::cout << "SDL Init Error: " << SDL_GetError() << std::endl;
    return 1;
  }

  // Initialize SDL_image for PNG loading
  int imgFlags = IMG_INIT_PNG;
  if (!(IMG_Init(imgFlags) & imgFlags)) {
    std::cout << "SDL_image Init Error: " << IMG_GetError() << std::endl;
    return 1;
  }

  // Initialize SDL_ttf for text rendering
  if (TTF_Init() == -1) {
    std::cout << "SDL_ttf Init Error: " << TTF_GetError() << std::endl;
    return 1;
  }

  // Create window
  SDL_Window *window = SDL_CreateWindow(
      WINDOW_TITLE.c_str(), SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
      WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);

  if (!window) {
    std::cout << "Window creation error: " << SDL_GetError() << std::endl;
    return 1;
  }

  // Create renderer
  SDL_Renderer *renderer = SDL_CreateRenderer(
      window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

  if (!renderer) {
    std::cout << "Renderer creation error: " << SDL_GetError() << std::endl;
    return 1;
  }

  // Load tilemap
  TileMap *tileMap = new TileMap(FIELD_WIDTH, FIELD_HEIGHT, TILE_SIZE);

  if (!tileMap->loadTileset("assets/tiles/groundGrass_mownWide.png",
                            renderer)) {
    std::cout << "Failed to load tileset!" << std::endl;
    return 1;
  }

  if (!tileMap->loadFromFile("assets/maps/field.csv")) {
    std::cout << "Failed to load tilemap!" << std::endl;
    return 1;
  }

  // Create goals
  Goal *leftGoal = new Goal(0, 192, true); // Left side (centered vertically)
  Goal *rightGoal =
      new Goal(1024, 192, false); // Right side (centered vertically)

  // Load left goal sprites (element 32, 41, 50)
  std::vector<std::string> leftGoalSprites = {
      "assets/sprites/elements/element (32).png",
      "assets/sprites/elements/element (41).png",
      "assets/sprites/elements/element (50).png"};

  if (!leftGoal->loadSprites(leftGoalSprites, renderer)) {
    std::cout << "Failed to load left goal!" << std::endl;
    return 1;
  }

  // Load right goal sprites (element 36, 45, 54)
  std::vector<std::string> rightGoalSprites = {
      "assets/sprites/elements/element (36).png",
      "assets/sprites/elements/element (45).png",
      "assets/sprites/elements/element (54).png"};

  if (!rightGoal->loadSprites(rightGoalSprites, renderer)) {
    std::cout << "Failed to load right goal!" << std::endl;
    return 1;
  }

  // Create ball at center
  Ball *ball = new Ball(WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT / 2.0f);
  if (!ball->loadSprite("assets/sprites/equipment/ball_soccer2.png",
                        renderer)) {
    std::cout << "Failed to load ball sprite!" << std::endl;
    return 1;
  }

  // Create 4 players (2 per team, shared controls)
  Player *player1 = new Player(350, 288, TEAM_BLUE, 1); // Blue team, WASD
  Player *player2 = new Player(200, 288, TEAM_BLUE, 1); // Blue team, WASD
  Player *player3 = new Player(738, 288, TEAM_RED, 2);  // Red team, Arrows
  Player *player4 = new Player(888, 288, TEAM_RED, 2);  // Red team, Arrows

  // Set initial active players (Player 1 for Blue, Player 3 for Red)
  player1->setActive(true);
  player2->setActive(false);
  player3->setActive(true);
  player4->setActive(false);

  // Set AI roles for Red team (only matters in AI mode)
  // player3: Defender (patrols goal) - role 0
  // player4: Presser (chases ball carrier) - role 1
  player3->setAIRole(0);
  player4->setAIRole(1);

  // AI mode for Red team (if true, both Red players are AI-controlled)
  bool aiRedTeam = false;
  Player::setRedTeamAIMode(aiRedTeam); // Sync with Player class

  // Load player sprites
  if (!player1->loadSprite("assets/sprites/blue/characterBlue (1).png",
                           renderer)) {
    std::cout << "Failed to load player 1 sprite!" << std::endl;
    return 1;
  }
  if (!player2->loadSprite("assets/sprites/blue/characterBlue (4).png",
                           renderer)) {
    std::cout << "Failed to load player 2 sprite!" << std::endl;
    return 1;
  }
  if (!player3->loadSprite("assets/sprites/red/characterRed (1).png",
                           renderer)) {
    std::cout << "Failed to load player 3 sprite!" << std::endl;
    return 1;
  }
  if (!player4->loadSprite("assets/sprites/red/characterRed (4).png",
                           renderer)) {
    std::cout << "Failed to load player 4 sprite!" << std::endl;
    return 1;
  }

  std::cout << "Game initialized successfully!" << std::endl;
  std::cout << "Window: " << WINDOW_WIDTH << "x" << WINDOW_HEIGHT << std::endl;
  std::cout << "\nControls:" << std::endl;
  std::cout << "Blue Team: WASD (move) | F (hold to shoot) | G (switch)"
            << std::endl;
  std::cout << "Red Team: Arrows (move) | . (hold to shoot) | / (switch)"
            << std::endl;
  std::cout
      << "Press M to toggle Red Team AI mode (both Red players AI-controlled)"
      << std::endl;
  std::cout
      << "  -> AI Mode: Player 3 defends goal, Player 4 chases ball carrier"
      << std::endl;
  std::cout << "\nHow to play:" << std::endl;
  std::cout << "- Touch ball = gain possession (ball sticks to player)"
            << std::endl;
  std::cout << "- Move while holding ball = dribble" << std::endl;
  std::cout << "- Hold shoot + wait 0.2s + move = powerful shot" << std::endl;
  std::cout << "ESC to quit\n" << std::endl;

  // Initialize game timer (3s kick-off delay at start)
  Player::resetGameTime();

  // Load font for score display
  TTF_Font *font = TTF_OpenFont("C:\\Windows\\Fonts\\arial.ttf", 48);
  if (!font) {
    std::cout << "Failed to load font: " << TTF_GetError() << std::endl;
    std::cout << "Trying alternative font..." << std::endl;
    font = TTF_OpenFont("C:\\Windows\\Fonts\\calibri.ttf", 48);
  }
  if (!font) {
    std::cout << "Warning: No font loaded, score won't display" << std::endl;
  }

  // Load smaller font for timer
  TTF_Font *timerFont = TTF_OpenFont("C:\\Windows\\Fonts\\arial.ttf", 32);
  if (!timerFont) {
    timerFont = TTF_OpenFont("C:\\Windows\\Fonts\\calibri.ttf", 32);
  }

  // Load win panel
  SDL_Surface *panelSurface = IMG_Load("assets/sprites/winpanel.png");
  SDL_Texture *winPanelTexture = nullptr;
  if (panelSurface) {
    winPanelTexture = SDL_CreateTextureFromSurface(renderer, panelSurface);
    SDL_FreeSurface(panelSurface);
    std::cout << "Win panel loaded!" << std::endl;
  } else {
    std::cout << "Warning: Win panel not loaded - " << IMG_GetError()
              << std::endl;
  }

  // Load team avatars
  SDL_Surface *blueAvtSurface = IMG_Load("assets/sprites/blueavt.png");
  SDL_Texture *blueAvtTexture = nullptr;
  if (blueAvtSurface) {
    blueAvtTexture = SDL_CreateTextureFromSurface(renderer, blueAvtSurface);
    SDL_FreeSurface(blueAvtSurface);
    std::cout << "Blue avatar loaded!" << std::endl;
  } else {
    std::cout << "Warning: Blue avatar not loaded - " << IMG_GetError()
              << std::endl;
  }

  SDL_Surface *redAvtSurface = IMG_Load("assets/sprites/redavt.png");
  SDL_Texture *redAvtTexture = nullptr;
  if (redAvtSurface) {
    redAvtTexture = SDL_CreateTextureFromSurface(renderer, redAvtSurface);
    SDL_FreeSurface(redAvtSurface);
    std::cout << "Red avatar loaded!" << std::endl;
  } else {
    std::cout << "Warning: Red avatar not loaded - " << IMG_GetError()
              << std::endl;
  }

  // Score tracking
  int blueScore = 0;
  int redScore = 0;

  // Goal delay timer
  float goalScoredTimer = 0.0f;
  bool hasGoalBeenScored = false;
  const float GOAL_DELAY = 0.7f; // Wait 0.7s before reset

  // Match timer (90 seconds)
  float matchTime = 90.0f;
  bool gameOver = false;
  std::string winner = "";
  bool showTutorial = true;

  // Reset positions function
  auto resetPositions = [&]() {
    // Reset ball to center
    ball->reset();
    Player::ballOwner = nullptr;
    Player::resetGameTime(); // Reset game timer for 3s kick-off delay

    // Reset players to starting positions
    player1->setPosition(350, 288);
    player2->setPosition(200, 288);
    player3->setPosition(738, 288);
    player4->setPosition(888, 288);

    // Reset active players to default (Player 1 for Blue, Player 3 for Red)
    player1->setActive(true);
    player2->setActive(false);
    if (aiRedTeam) {
      player3->setActive(false);
      player4->setActive(false);
    } else {
      player3->setActive(true);
      player4->setActive(false);
    }

    std::cout << "\n=========================" << std::endl;
    std::cout << "SCORE: Blue " << blueScore << " - " << redScore << " Red"
              << std::endl;
    std::cout << "=========================\n" << std::endl;
  };

  // Game loop
  bool running = true;
  SDL_Event event;
  Uint32 frameStart, frameTime;
  Uint32 lastFrameTime = SDL_GetTicks();
  float deltaTime = 0.016f; // Initial value

  while (running) {
    frameStart = SDL_GetTicks();
    deltaTime = (frameStart - lastFrameTime) / 1000.0f; // Convert to seconds
    lastFrameTime = frameStart;

    // Handle events
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_QUIT) {
        running = false;
      }
      if (event.type == SDL_KEYDOWN) {
        if (event.key.keysym.sym == SDLK_ESCAPE) {
          running = false;
        }
        // Switch Blue team player (G key)
        if (event.key.keysym.sym == SDLK_g) {
          bool p1Active = player1->isActive();
          player1->setActive(!p1Active);
          player2->setActive(p1Active);
          std::cout << "Blue team: Controlling Player "
                    << (!p1Active ? "1" : "2") << std::endl;
        }
        // Toggle AI mode for Red team (M key)
        if (event.key.keysym.sym == SDLK_m) {
          aiRedTeam = !aiRedTeam;
          Player::setRedTeamAIMode(aiRedTeam); // Sync with Player class
          if (aiRedTeam) {
            player3->setActive(false);
            player4->setActive(false);
            std::cout << "Red team: AI MODE (both players AI-controlled)"
                      << std::endl;
          } else {
            player3->setActive(true);
            player4->setActive(false);
            std::cout << "Red team: PLAYER MODE (use / to switch)" << std::endl;
          }
        }
        // Switch Red team player (/ key) - only works if not in AI mode
        if (event.key.keysym.sym == SDLK_SLASH && !aiRedTeam) {
          bool p3Active = player3->isActive();
          player3->setActive(!p3Active);
          player4->setActive(p3Active);
          std::cout << "Red team: Controlling Player "
                    << (!p3Active ? "3" : "4") << std::endl;
        }
      }
      // Handle mouse click for START button in tutorial
      if (event.type == SDL_MOUSEBUTTONDOWN && showTutorial) {
        if (event.button.button == SDL_BUTTON_LEFT) {
          int mouseX = event.button.x;
          int mouseY = event.button.y;

          // Calculate START button position
          int buttonW = 200;
          int buttonH = 60;
          int buttonX = (WINDOW_WIDTH - buttonW) / 2;
          int buttonY = WINDOW_HEIGHT - 150;

          // Check if click is inside button
          if (mouseX >= buttonX && mouseX <= buttonX + buttonW &&
              mouseY >= buttonY && mouseY <= buttonY + buttonH) {
            showTutorial = false;
            Player::resetGameTime();
            std::cout << "Starting game..." << std::endl;
          }
        }
      }
      // Handle mouse click for Play Again button
      if (event.type == SDL_MOUSEBUTTONDOWN && gameOver) {
        if (event.button.button == SDL_BUTTON_LEFT) {
          int mouseX = event.button.x;
          int mouseY = event.button.y;

          // Calculate button position (same as in render)
          int buttonW = 200;
          int buttonH = 60;
          int buttonX = (WINDOW_WIDTH - buttonW) / 2;
          int panelH;
          if (winPanelTexture) {
            SDL_QueryTexture(winPanelTexture, nullptr, nullptr, nullptr,
                             &panelH);
            int panelY = (WINDOW_HEIGHT - panelH) / 2;
            int buttonY = panelY + 200;

            // Check if click is inside button
            if (mouseX >= buttonX && mouseX <= buttonX + buttonW &&
                mouseY >= buttonY && mouseY <= buttonY + buttonH) {
              // Reset game
              std::cout << "\nRestarting match..." << std::endl;
              blueScore = 0;
              redScore = 0;
              matchTime = 90.0f;
              gameOver = false;
              winner = "";
              resetPositions();
            }
          }
        }
      }
    }

    // Get keyboard state for player input
    const Uint8 *keyState = SDL_GetKeyboardState(NULL);

    // Only allow input and AI when game is running
    if (!gameOver && !showTutorial) {
      // Handle player input
      player1->handleInput(keyState);
      player2->handleInput(keyState);
      player3->handleInput(keyState);
      player4->handleInput(keyState);

      // Update AI for inactive players
      player1->updateAI(ball, deltaTime);
      player2->updateAI(ball, deltaTime);
      player3->updateAI(ball, deltaTime);
      player4->updateAI(ball, deltaTime);
    }

    // Update game time only during gameplay
    if (!showTutorial) {
      Player::gameTime += deltaTime;
    }

    // Update match timer (countdown)
    if (!gameOver && !showTutorial) {
      matchTime -= deltaTime;
      if (matchTime <= 0.0f) {
        matchTime = 0.0f;
        gameOver = true;
        // Determine winner
        if (blueScore > redScore) {
          winner = "Blue Team Wins!";
        } else if (redScore > blueScore) {
          winner = "Red Team Wins!";
        } else {
          winner = "Draw!";
        }
        std::cout << "\n=== MATCH OVER ===" << std::endl;
        std::cout << "Final Score: Blue " << blueScore << " - " << redScore
                  << " Red" << std::endl;
        std::cout << winner << std::endl;
      }
    }

    // Update game logic (only when game is running)
    if (!gameOver && !showTutorial) {
      player1->update(deltaTime);
      player2->update(deltaTime);
      player3->update(deltaTime);
      player4->update(deltaTime);
      ball->update(deltaTime);
    }

    // Update goal timer
    if (!gameOver && !showTutorial && hasGoalBeenScored) {
      goalScoredTimer -= deltaTime;
      if (goalScoredTimer <= 0.0f) {
        resetPositions();
        hasGoalBeenScored = false;
      }
    }

    // Handle collisions and interactions only when game is running
    if (!gameOver && !showTutorial) {
      // Handle player-player collisions
      Player *players[] = {player1, player2, player3, player4};
      for (int i = 0; i < 4; i++) {
        for (int j = i + 1; j < 4; j++) {
          if (players[i]->checkCollisionWithPlayer(players[j])) {
            players[i]->resolveCollisionWithPlayer(players[j]);
          }
        }
      }

      // Handle player-goal collisions
      for (int i = 0; i < 4; i++) {
        if (players[i]->checkCollisionWithGoal(leftGoal)) {
          players[i]->resolveCollisionWithGoal(leftGoal);
        }
        if (players[i]->checkCollisionWithGoal(rightGoal)) {
          players[i]->resolveCollisionWithGoal(rightGoal);
        }
      }

      // Check player-ball collision and kick (automatic when touching)
      player1->kickBall(ball);
      player2->kickBall(ball);
      player3->kickBall(ball);
      player4->kickBall(ball);

      // Check ball-goal scoring (only if no goal has been scored yet)
      if (!hasGoalBeenScored) {
        float ballX = ball->getX();
        float ballY = ball->getY();

        // Check if ball is in goal area vertically
        bool inGoalAreaY = (ballY >= GOAL_Y && ballY <= GOAL_Y + GOAL_HEIGHT);

        if (inGoalAreaY) {
          // Left goal (Red team scores) - ball just crossed the line
          if (ballX < LEFT_GOAL_AREA_WIDTH) {
            redScore++;
            std::cout << "\n*** GOAL! Red team scores! ***" << std::endl;
            hasGoalBeenScored = true;
            goalScoredTimer = GOAL_DELAY;
            ball->setGoalScored(true); // Disable bounce
          }
          // Right goal (Blue team scores) - ball just crossed the line
          else if (ballX > RIGHT_GOAL_AREA_X) {
            blueScore++;
            std::cout << "\n*** GOAL! Blue team scores! ***" << std::endl;
            hasGoalBeenScored = true;
            goalScoredTimer = GOAL_DELAY;
            ball->setGoalScored(true); // Disable bounce
          }
        }
      }
    }

    // Clear screen
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    // Render tilemap
    tileMap->render(renderer);

    // Render goals
    leftGoal->render(renderer);
    rightGoal->render(renderer);

    // Render ball (under players)
    ball->render(renderer);

    // Render players (on top of ball)
    player1->render(renderer);
    player2->render(renderer);
    player3->render(renderer);
    player4->render(renderer);

    // Render arrow indicators above controlled players
    SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255); // Yellow color

    // Draw arrow above Blue team's active player (player1 or player2)
    if (player1->isActive()) {
      float px = player1->getX();
      float py = player1->getY();

      // Arrow vertices (V shape pointing down)
      int tipX = static_cast<int>(px);
      int tipY = static_cast<int>(py - PLAYER_SIZE / 2 - 5);
      int leftX = static_cast<int>(px - 8);
      int leftY = static_cast<int>(py - PLAYER_SIZE / 2 - 15);
      int rightX = static_cast<int>(px + 8);
      int rightY = static_cast<int>(py - PLAYER_SIZE / 2 - 15);

      // Draw two lines forming V
      SDL_RenderDrawLine(renderer, leftX, leftY, tipX, tipY);
      SDL_RenderDrawLine(renderer, tipX, tipY, rightX, rightY);
      // Thicken the arrow
      SDL_RenderDrawLine(renderer, leftX, leftY - 1, tipX, tipY - 1);
      SDL_RenderDrawLine(renderer, tipX, tipY - 1, rightX, rightY - 1);
    } else if (player2->isActive()) {
      float px = player2->getX();
      float py = player2->getY();

      int tipX = static_cast<int>(px);
      int tipY = static_cast<int>(py - PLAYER_SIZE / 2 - 5);
      int leftX = static_cast<int>(px - 8);
      int leftY = static_cast<int>(py - PLAYER_SIZE / 2 - 15);
      int rightX = static_cast<int>(px + 8);
      int rightY = static_cast<int>(py - PLAYER_SIZE / 2 - 15);

      SDL_RenderDrawLine(renderer, leftX, leftY, tipX, tipY);
      SDL_RenderDrawLine(renderer, tipX, tipY, rightX, rightY);
      SDL_RenderDrawLine(renderer, leftX, leftY - 1, tipX, tipY - 1);
      SDL_RenderDrawLine(renderer, tipX, tipY - 1, rightX, rightY - 1);
    }

    // Draw arrow above Red team's active player (player3 or player4)
    if (player3->isActive()) {
      float px = player3->getX();
      float py = player3->getY();

      int tipX = static_cast<int>(px);
      int tipY = static_cast<int>(py - PLAYER_SIZE / 2 - 5);
      int leftX = static_cast<int>(px - 8);
      int leftY = static_cast<int>(py - PLAYER_SIZE / 2 - 15);
      int rightX = static_cast<int>(px + 8);
      int rightY = static_cast<int>(py - PLAYER_SIZE / 2 - 15);

      SDL_RenderDrawLine(renderer, leftX, leftY, tipX, tipY);
      SDL_RenderDrawLine(renderer, tipX, tipY, rightX, rightY);
      SDL_RenderDrawLine(renderer, leftX, leftY - 1, tipX, tipY - 1);
      SDL_RenderDrawLine(renderer, tipX, tipY - 1, rightX, rightY - 1);
    } else if (player4->isActive()) {
      float px = player4->getX();
      float py = player4->getY();

      int tipX = static_cast<int>(px);
      int tipY = static_cast<int>(py - PLAYER_SIZE / 2 - 5);
      int leftX = static_cast<int>(px - 8);
      int leftY = static_cast<int>(py - PLAYER_SIZE / 2 - 15);
      int rightX = static_cast<int>(px + 8);
      int rightY = static_cast<int>(py - PLAYER_SIZE / 2 - 15);

      SDL_RenderDrawLine(renderer, leftX, leftY, tipX, tipY);
      SDL_RenderDrawLine(renderer, tipX, tipY, rightX, rightY);
      SDL_RenderDrawLine(renderer, leftX, leftY - 1, tipX, tipY - 1);
      SDL_RenderDrawLine(renderer, tipX, tipY - 1, rightX, rightY - 1);
    }

    // Render score at top center
    if (font) {
      std::stringstream scoreText;
      scoreText << blueScore << " - " << redScore;

      SDL_Color white = {255, 255, 255, 255};
      SDL_Surface *textSurface =
          TTF_RenderText_Solid(font, scoreText.str().c_str(), white);

      if (textSurface) {
        SDL_Texture *textTexture =
            SDL_CreateTextureFromSurface(renderer, textSurface);

        if (textTexture) {
          SDL_Rect textRect;
          textRect.w = textSurface->w;
          textRect.h = textSurface->h;
          textRect.x = (WINDOW_WIDTH - textRect.w) / 2; // Center horizontally
          textRect.y = 20;                              // 20px from top

          SDL_RenderCopy(renderer, textTexture, nullptr, &textRect);
          SDL_DestroyTexture(textTexture);
        }
        SDL_FreeSurface(textSurface);
      }
    }

    // Render timer below score
    if (timerFont && !gameOver) {
      int seconds = static_cast<int>(matchTime);
      int centiseconds = static_cast<int>((matchTime - seconds) * 100);

      std::stringstream timerText;
      if (seconds < 10)
        timerText << "0";
      timerText << seconds << ":";
      if (centiseconds < 10)
        timerText << "0";
      timerText << centiseconds;

      SDL_Color white = {255, 255, 255, 255};
      SDL_Surface *timerSurface =
          TTF_RenderText_Solid(timerFont, timerText.str().c_str(), white);

      if (timerSurface) {
        SDL_Texture *timerTexture =
            SDL_CreateTextureFromSurface(renderer, timerSurface);

        if (timerTexture) {
          SDL_Rect timerRect;
          timerRect.w = timerSurface->w;
          timerRect.h = timerSurface->h;
          timerRect.x = (WINDOW_WIDTH - timerRect.w) / 2; // Center horizontally
          timerRect.y = 75;                               // Below score

          SDL_RenderCopy(renderer, timerTexture, nullptr, &timerRect);
          SDL_DestroyTexture(timerTexture);
        }
        SDL_FreeSurface(timerSurface);
      }
    }

    // Render mode indicator at top right
    if (timerFont) {
      SDL_Color white = {255, 255, 255, 255};
      int modeStartX =
          WINDOW_WIDTH - 272; // Fixed position for "Mode:" (moved 60px right)
      int topMargin = 20;

      // Render "Mode:" label (always at fixed position)
      SDL_Surface *labelSurface =
          TTF_RenderText_Solid(timerFont, "Mode:", white);

      if (labelSurface) {
        SDL_Texture *labelTexture =
            SDL_CreateTextureFromSurface(renderer, labelSurface);

        if (labelTexture) {
          SDL_Rect labelRect;
          labelRect.w = labelSurface->w;
          labelRect.h = labelSurface->h;
          labelRect.x = modeStartX; // Fixed position
          labelRect.y = topMargin;

          // Render "Mode:" first
          SDL_RenderCopy(renderer, labelTexture, nullptr, &labelRect);

          // Now render "Player" or "AI" right after "Mode:"
          std::string statusText = aiRedTeam ? "AI" : "Player";
          SDL_Surface *statusSurface =
              TTF_RenderText_Solid(timerFont, statusText.c_str(), white);

          if (statusSurface) {
            SDL_Texture *statusTexture =
                SDL_CreateTextureFromSurface(renderer, statusSurface);

            if (statusTexture) {
              SDL_Rect statusRect;
              statusRect.w = statusSurface->w;
              statusRect.h = statusSurface->h;
              statusRect.x = modeStartX + labelRect.w +
                             5; // Right after "Mode:" with 5px spacing
              statusRect.y = topMargin;

              SDL_RenderCopy(renderer, statusTexture, nullptr, &statusRect);
              SDL_DestroyTexture(statusTexture);
            }
            SDL_FreeSurface(statusSurface);
          }

          SDL_DestroyTexture(labelTexture);
        }
        SDL_FreeSurface(labelSurface);
      }
    }

    // Render tutorial screen
    if (showTutorial) {
      // Draw semi-transparent gray overlay
      SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
      SDL_SetRenderDrawColor(renderer, 128, 128, 128, 200);
      SDL_Rect overlay = {0, 0, WINDOW_WIDTH, WINDOW_HEIGHT};
      SDL_RenderFillRect(renderer, &overlay);

      SDL_Color white = {255, 255, 255, 255};

      // Render title "TUTORIAL"
      if (font) {
        SDL_Surface *titleSurface =
            TTF_RenderText_Solid(font, "TUTORIAL", white);
        if (titleSurface) {
          SDL_Texture *titleTexture =
              SDL_CreateTextureFromSurface(renderer, titleSurface);
          if (titleTexture) {
            SDL_Rect titleRect;
            titleRect.w = titleSurface->w;
            titleRect.h = titleSurface->h;
            titleRect.x = (WINDOW_WIDTH - titleRect.w) / 2;
            titleRect.y = 80;
            SDL_RenderCopy(renderer, titleTexture, nullptr, &titleRect);
            SDL_DestroyTexture(titleTexture);
          }
          SDL_FreeSurface(titleSurface);
        }
      }

      // Render tutorial instructions
      if (timerFont) {
        std::vector<std::string> instructions = {
            "Blue Team: WASD (move) | F (hold to shoot) | G (switch player)",
            "Red Team: Arrows (move) | . (hold to shoot) | / (switch player)",
            "Press M to toggle Red Team AI mode",
        };

        int startY = 180;
        int lineHeight = 40;

        for (size_t i = 0; i < instructions.size(); i++) {
          if (instructions[i].empty())
            continue;

          SDL_Surface *lineSurface =
              TTF_RenderText_Solid(timerFont, instructions[i].c_str(), white);
          if (lineSurface) {
            SDL_Texture *lineTexture =
                SDL_CreateTextureFromSurface(renderer, lineSurface);
            if (lineTexture) {
              SDL_Rect lineRect;
              lineRect.w = lineSurface->w;
              lineRect.h = lineSurface->h;
              lineRect.x = (WINDOW_WIDTH - lineRect.w) / 2;
              lineRect.y = startY + (i * lineHeight);
              SDL_RenderCopy(renderer, lineTexture, nullptr, &lineRect);
              SDL_DestroyTexture(lineTexture);
            }
            SDL_FreeSurface(lineSurface);
          }
        }
      }

      // Render START button
      int buttonW = 200;
      int buttonH = 60;
      int buttonX = (WINDOW_WIDTH - buttonW) / 2;
      int buttonY = WINDOW_HEIGHT - 150;

      // Draw button background (green)
      SDL_SetRenderDrawColor(renderer, 34, 139, 34, 255);
      SDL_Rect buttonRect = {buttonX, buttonY, buttonW, buttonH};
      SDL_RenderFillRect(renderer, &buttonRect);

      // Draw button border (white)
      SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
      SDL_RenderDrawRect(renderer, &buttonRect);

      // Render button text "START"
      if (timerFont) {
        SDL_Surface *buttonTextSurface =
            TTF_RenderText_Solid(timerFont, "START", white);
        if (buttonTextSurface) {
          SDL_Texture *buttonTextTexture =
              SDL_CreateTextureFromSurface(renderer, buttonTextSurface);
          if (buttonTextTexture) {
            SDL_Rect buttonTextRect;
            buttonTextRect.w = buttonTextSurface->w;
            buttonTextRect.h = buttonTextSurface->h;
            buttonTextRect.x = buttonX + (buttonW - buttonTextRect.w) / 2;
            buttonTextRect.y = buttonY + (buttonH - buttonTextRect.h) / 2;
            SDL_RenderCopy(renderer, buttonTextTexture, nullptr,
                           &buttonTextRect);
            SDL_DestroyTexture(buttonTextTexture);
          }
          SDL_FreeSurface(buttonTextSurface);
        }
      }
    }

    // Render win panel when game is over
    if (gameOver && winPanelTexture && font) {
      // Draw semi-transparent overlay
      SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
      SDL_SetRenderDrawColor(renderer, 0, 0, 0, 150);
      SDL_Rect overlay = {0, 0, WINDOW_WIDTH, WINDOW_HEIGHT};
      SDL_RenderFillRect(renderer, &overlay);

      // Draw panel centered with 70% transparency
      int panelW, panelH;
      SDL_QueryTexture(winPanelTexture, nullptr, nullptr, &panelW, &panelH);
      SDL_Rect panelRect;
      panelRect.w = panelW;
      panelRect.h = panelH;
      panelRect.x = (WINDOW_WIDTH - panelW) / 2;
      panelRect.y = (WINDOW_HEIGHT - panelH) / 2;
      SDL_SetTextureAlphaMod(winPanelTexture, 179); // 70% transparency
      SDL_RenderCopy(renderer, winPanelTexture, nullptr, &panelRect);

      // Draw winner text on panel
      SDL_Color white = {255, 255, 255, 255};
      SDL_Surface *winnerSurface =
          TTF_RenderText_Solid(font, winner.c_str(), white);

      if (winnerSurface) {
        SDL_Texture *winnerTexture =
            SDL_CreateTextureFromSurface(renderer, winnerSurface);

        if (winnerTexture) {
          SDL_Rect winnerRect;
          winnerRect.w = winnerSurface->w;
          winnerRect.h = winnerSurface->h;
          winnerRect.x = (WINDOW_WIDTH - winnerRect.w) / 2;
          winnerRect.y = panelRect.y + 60; // Top part of panel

          SDL_RenderCopy(renderer, winnerTexture, nullptr, &winnerRect);
          SDL_DestroyTexture(winnerTexture);
        }
        SDL_FreeSurface(winnerSurface);
      }

      // Draw final score on panel
      std::stringstream finalScoreText;
      finalScoreText << blueScore << " - " << redScore;
      SDL_Surface *finalScoreSurface =
          TTF_RenderText_Solid(font, finalScoreText.str().c_str(), white);

      int scoreHeight = 48; // Default score height
      if (finalScoreSurface) {
        scoreHeight = finalScoreSurface->h;
        SDL_Texture *finalScoreTexture =
            SDL_CreateTextureFromSurface(renderer, finalScoreSurface);

        if (finalScoreTexture) {
          SDL_Rect finalScoreRect;
          finalScoreRect.w = finalScoreSurface->w;
          finalScoreRect.h = finalScoreSurface->h;
          finalScoreRect.x = (WINDOW_WIDTH - finalScoreRect.w) / 2;
          finalScoreRect.y = panelRect.y + 130; // Below winner text

          SDL_RenderCopy(renderer, finalScoreTexture, nullptr, &finalScoreRect);
          SDL_DestroyTexture(finalScoreTexture);
        }
        SDL_FreeSurface(finalScoreSurface);
      }

      // Draw team avatars (64x64) on both sides of score
      int avatarSize = 64;
      int avatarY =
          panelRect.y + 130 -
          (avatarSize - scoreHeight) / 2; // Align with score vertically

      // Blue avatar (left side)
      if (blueAvtTexture) {
        SDL_Rect blueAvtRect;
        blueAvtRect.w = avatarSize;
        blueAvtRect.h = avatarSize;
        blueAvtRect.x = (WINDOW_WIDTH / 2) - 120; // 120px left of center
        blueAvtRect.y = avatarY;
        SDL_RenderCopy(renderer, blueAvtTexture, nullptr, &blueAvtRect);
      }

      // Red avatar (right side)
      if (redAvtTexture) {
        SDL_Rect redAvtRect;
        redAvtRect.w = avatarSize;
        redAvtRect.h = avatarSize;
        redAvtRect.x = (WINDOW_WIDTH / 2) + 56; // 56px right of center
        redAvtRect.y = avatarY;
        SDL_RenderCopy(renderer, redAvtTexture, nullptr, &redAvtRect);
      }

      // Draw Play Again button (200x60)
      int buttonW = 200;
      int buttonH = 60;
      int buttonX = (WINDOW_WIDTH - buttonW) / 2;
      int buttonY = panelRect.y + 200; // Below score

      // Button background with 70% transparency
      SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
      SDL_SetRenderDrawColor(renderer, 34, 139, 34,
                             179); // Green with 70% alpha
      SDL_Rect buttonRect = {buttonX, buttonY, buttonW, buttonH};
      SDL_RenderFillRect(renderer, &buttonRect);

      // Button border
      SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255); // White border
      SDL_RenderDrawRect(renderer, &buttonRect);

      // Button text "PLAY AGAIN"
      if (timerFont) {
        SDL_Color white = {255, 255, 255, 255};
        SDL_Surface *buttonTextSurface =
            TTF_RenderText_Solid(timerFont, "PLAY AGAIN", white);

        if (buttonTextSurface) {
          SDL_Texture *buttonTextTexture =
              SDL_CreateTextureFromSurface(renderer, buttonTextSurface);

          if (buttonTextTexture) {
            SDL_Rect buttonTextRect;
            buttonTextRect.w = buttonTextSurface->w;
            buttonTextRect.h = buttonTextSurface->h;
            buttonTextRect.x = buttonX + (buttonW - buttonTextRect.w) / 2;
            buttonTextRect.y = buttonY + (buttonH - buttonTextRect.h) / 2;

            SDL_RenderCopy(renderer, buttonTextTexture, nullptr,
                           &buttonTextRect);
            SDL_DestroyTexture(buttonTextTexture);
          }
          SDL_FreeSurface(buttonTextSurface);
        }
      }
    }

    // Present
    SDL_RenderPresent(renderer);

    // Frame rate control
    frameTime = SDL_GetTicks() - frameStart;
    if (frameTime < FRAME_DELAY) {
      SDL_Delay(FRAME_DELAY - frameTime);
    }
  }

  // Cleanup
  if (font) {
    TTF_CloseFont(font);
  }
  if (timerFont) {
    TTF_CloseFont(timerFont);
  }
  if (winPanelTexture) {
    SDL_DestroyTexture(winPanelTexture);
  }
  if (blueAvtTexture) {
    SDL_DestroyTexture(blueAvtTexture);
  }
  if (redAvtTexture) {
    SDL_DestroyTexture(redAvtTexture);
  }
  delete player1;
  delete player2;
  delete player3;
  delete player4;
  delete ball;
  delete leftGoal;
  delete rightGoal;
  delete tileMap;
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  TTF_Quit();
  IMG_Quit();
  SDL_Quit();

  std::cout << "Game closed successfully!" << std::endl;
  return 0;
}
