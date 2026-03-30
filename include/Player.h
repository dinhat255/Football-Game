#ifndef PLAYER_H
#define PLAYER_H

#include "constants.h"
#include <SDL2/SDL.h>
#include <string>

class Player {
public:
  Player(float x, float y, Team team, int controlScheme);
  ~Player();

  // Load sprite
  bool loadSprite(const std::string &spritePath, SDL_Renderer *renderer);

  // Update and render
  void update(float deltaTime);
  void render(SDL_Renderer *renderer);

  // Input handling
  void handleInput(const Uint8 *keyState);

  // AI control
  void updateAI(const class Ball *ball, float deltaTime);

  // Getters
  float getX() const { return x; }
  float getY() const { return y; }
  SDL_Rect getCollider() const;
  Team getTeam() const { return team; }
  bool isActive() const { return active; }

  // Setter
  void setPosition(float newX, float newY);
  void setActive(bool isActive) { active = isActive; }
  void setAIRole(int role) { aiRole = role; }

  // Collision
  bool checkCollisionWithPlayer(const Player *other) const;
  void resolveCollisionWithPlayer(Player *other);
  bool checkCollisionWithGoal(const class Goal *goal) const;
  void resolveCollisionWithGoal(const class Goal *goal);

  // Actions
  void kick();
  void kickBall(class Ball *ball);
  void holdBall(class Ball *ball);  // Hold ball in front of player
  void shootBall(class Ball *ball); // Release ball with force

  // Ownership
  static Player *ballOwner;
  bool hasBall() const { return ballOwner == this; }

  // Game state
  static float gameTime; // Time since last reset (for kick-off delay)
  static void resetGameTime() { gameTime = 0.0f; }
  static bool redTeamAIMode; // True when Red team is full AI controlled
  static void setRedTeamAIMode(bool mode) { redTeamAIMode = mode; }

private:
  float x, y;
  float prevX, prevY; // Previous position before update
  float velocityX, velocityY;
  Team team;

  // Controls (key codes)
  int keyUp, keyDown, keyLeft, keyRight, keyKick;

  // Sprite
  SDL_Texture *texture;
  SDL_Rect srcRect, destRect;
  double angle; // Rotation angle in degrees

  // State
  bool canKick;
  bool active;          // Is this player being controlled
  bool isKickPressed;   // Is kick button currently pressed
  float kickCooldown;   // Time until can kick again
  float possessionTime; // Time since gained possession
  float patrolOffset;   // For AI patrol movement when defending
  int aiRole;           // AI behavior: 0 = Defender, 1 = Presser
};

#endif // PLAYER_H
