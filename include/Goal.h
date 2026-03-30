#ifndef GOAL_H
#define GOAL_H

#include <SDL2/SDL.h>
#include <string>
#include <vector>

class Goal {
public:
  Goal(int x, int y, bool isLeft);
  ~Goal();

  // Load goal sprites (3 parts stacked vertically)
  bool loadSprites(const std::vector<std::string> &spritePaths,
                   SDL_Renderer *renderer);

  // Render the goal
  void render(SDL_Renderer *renderer);

  // Get collision rect for goal detection
  SDL_Rect getCollisionRect() const;

  // Getters
  int getX() const { return x; }
  int getY() const { return y; }
  bool isLeftGoal() const { return isLeft; }

private:
  int x, y;       // Position of goal (top-left)
  bool isLeft;    // Left goal or right goal
  int partWidth;  // Width of each sprite part
  int partHeight; // Height of each sprite part

  std::vector<SDL_Texture *> partTextures; // 3 textures (top, middle, bottom)
};

#endif // GOAL_H
