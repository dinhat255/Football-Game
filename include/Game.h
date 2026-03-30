#ifndef GAME_H
#define GAME_H

#include <SDL2/SDL.h>
#include <vector>

// Forward declarations
class Player;
class Ball;
class TileMap;

class Game {
public:
  Game();
  ~Game();

  // Initialize game systems
  bool init();

  // Game loop functions
  void handleEvents();
  void update(float deltaTime);
  void render();

  // Game state
  bool isRunning() const { return running; }
  void quit() { running = false; }

private:
  // SDL components
  SDL_Window *window;
  SDL_Renderer *renderer;

  // Game state
  bool running;

  // Game objects
  TileMap *tileMap;
  std::vector<Player *> players;
  Ball *ball;

  // Scores
  int scoreBlue;
  int scoreRed;

  // Helper functions
  void loadAssets();
  void setupPlayers();
  void checkGoals();
  void resetRound();
};

#endif // GAME_H
