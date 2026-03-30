#ifndef BALL_H
#define BALL_H

#include <SDL2/SDL.h>
#include <string>

class Ball {
public:
  Ball(float x, float y);
  ~Ball();

  // Load sprite
  bool loadSprite(const std::string &spritePath, SDL_Renderer *renderer);

  // Update and render
  void update(float deltaTime);
  void render(SDL_Renderer *renderer);

  // Physics
  void applyForce(float forceX, float forceY);
  void reset();
  void dampVelocity(float factor); // Reduce velocity by factor

  // Collision
  SDL_Rect getCollider() const;

  // Getters
  float getX() const { return x; }
  float getY() const { return y; }
  float getVelocityX() const { return velocityX; }
  float getVelocityY() const { return velocityY; }
  float getSpeed() const; // Get magnitude of velocity

  // Setters
  void setPosition(float newX, float newY);
  void setVelocity(float vx, float vy);
  void setGoalScored(bool scored); // Disable bounce when goal scored

private:
  float x, y;
  float velocityX, velocityY;
  float friction;
  bool goalScored; // Flag to disable bounce after goal

  // Sprite
  SDL_Texture *texture;
  SDL_Rect srcRect, destRect;
};

#endif // BALL_H
