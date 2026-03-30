#include "Player.h"
#include "Ball.h"
#include "Goal.h"
#include <SDL2/SDL_image.h>
#include <cmath>
#include <iostream>

// Static member definition
Player *Player::ballOwner = nullptr;
float Player::gameTime = 0.0f;
bool Player::redTeamAIMode = false;

Player::Player(float x, float y, Team team, int controlScheme)
    : x(x), y(y), prevX(x), prevY(y), velocityX(0), velocityY(0), team(team),
      texture(nullptr), angle(0.0), canKick(true), active(false),
      isKickPressed(false), kickCooldown(0.0f), possessionTime(0.0f),
      patrolOffset(0.0f), aiRole(0) {

  srcRect = {0, 0, 0, 0};
  destRect = {0, 0, 48, 48}; // Player size 48x48

  // Setup controls: 1 = Blue team (WASD+F), 2 = Red team (Arrows+.)
  if (controlScheme == 1) { // Blue team - WASD + F
    keyUp = SDLK_w;
    keyDown = SDLK_s;
    keyLeft = SDLK_a;
    keyRight = SDLK_d;
    keyKick = SDLK_f;
  } else { // Red team - Arrows + .
    keyUp = SDLK_UP;
    keyDown = SDLK_DOWN;
    keyLeft = SDLK_LEFT;
    keyRight = SDLK_RIGHT;
    keyKick = SDLK_PERIOD;
  }
}

Player::~Player() {
  if (texture) {
    SDL_DestroyTexture(texture);
  }
}

bool Player::loadSprite(const std::string &spritePath, SDL_Renderer *renderer) {
  SDL_Surface *surface = IMG_Load(spritePath.c_str());
  if (!surface) {
    std::cout << "Failed to load player sprite: " << spritePath << std::endl;
    std::cout << "IMG Error: " << IMG_GetError() << std::endl;
    return false;
  }

  srcRect.w = surface->w;
  srcRect.h = surface->h;
  destRect.w = surface->w;
  destRect.h = surface->h;

  texture = SDL_CreateTextureFromSurface(renderer, surface);
  SDL_FreeSurface(surface);

  if (!texture) {
    std::cout << "Failed to create texture for player" << std::endl;
    return false;
  }

  std::cout << "Player sprite loaded! Size: " << destRect.w << "x" << destRect.h
            << " Team: " << (team == TEAM_BLUE ? "Blue" : "Red") << std::endl;
  return true;
}

void Player::handleInput(const Uint8 *keyState) {
  // Only active player can be controlled
  if (!active) {
    velocityX = 0;
    velocityY = 0;
    isKickPressed = false;
    return;
  }

  velocityX = 0;
  velocityY = 0;

  const float speed = PLAYER_SPEED;

  if (keyState[SDL_GetScancodeFromKey(keyUp)]) {
    velocityY = -speed;
  }
  if (keyState[SDL_GetScancodeFromKey(keyDown)]) {
    velocityY = speed;
  }
  if (keyState[SDL_GetScancodeFromKey(keyLeft)]) {
    velocityX = -speed;
  }
  if (keyState[SDL_GetScancodeFromKey(keyRight)]) {
    velocityX = speed;
  }

  // Check kick button
  isKickPressed = keyState[SDL_GetScancodeFromKey(keyKick)];

  // Normalize diagonal movement
  if (velocityX != 0 && velocityY != 0) {
    velocityX *= 0.707f; // 1/sqrt(2)
    velocityY *= 0.707f;
  }

  // Update rotation angle based on movement direction
  if (velocityX != 0 || velocityY != 0) {
    angle = std::atan2(velocityY, velocityX) * 180.0f / 3.14159265f;
  }
}

void Player::updateAI(const Ball *ball, float deltaTime) {
  // Only run AI for inactive players
  if (active || !ball) {
    return;
  }

  velocityX = 0;
  velocityY = 0;
  isKickPressed = false;

  const float speed = PLAYER_SPEED; // AI moves at same speed as player
  const float ballX = ball->getX();
  const float ballY = ball->getY();

  float targetX = x;
  float targetY = y;

  // SITUATION 0: AI has the ball - Dribble towards opponent goal and shoot
  if (ballOwner == this) {
    // Phase 1: Secure possession (0-0.3s) - Stay still
    if (possessionTime < 0.3f) {
      velocityX = 0;
      velocityY = 0;
      isKickPressed = false;
      return;
    }

    // Determine opponent goal position
    float goalX, goalY;
    if (team == TEAM_BLUE) {
      // Blue team attacks right goal
      goalX = RIGHT_GOAL_AREA_X;
      goalY = GOAL_Y + GOAL_HEIGHT / 2;
    } else {
      // Red team attacks left goal
      goalX = LEFT_GOAL_AREA_WIDTH;
      goalY = GOAL_Y + GOAL_HEIGHT / 2;
    }

    // Phase 2: Turn to face goal (0.3s-0.6s) - Rotate only
    if (possessionTime < 0.6f) {
      velocityX = 0;
      velocityY = 0;
      isKickPressed = false;

      // Calculate target angle towards goal
      float dx = goalX - x;
      float dy = goalY - y;
      float targetAngle = std::atan2(dy, dx) * 180.0f / 3.14159265f;

      // Set angle to face goal direction
      angle = targetAngle;
      return;
    }

    // Phase 3: Move towards goal (after 0.6s)
    targetX = goalX;
    targetY = goalY;

    // Calculate distance to goal
    float dx = goalX - x;
    float dy = goalY - y;
    float distToGoal = std::sqrt(dx * dx + dy * dy);

    // Shoot when close enough to goal (within 300px)
    if (distToGoal < 300.0f) {
      isKickPressed = true; // Hold shoot button
    }
  }
  // SITUATION 1: Teammate has the ball - Move to support/receive pass
  else if (ballOwner != nullptr && ballOwner->getTeam() == team &&
           ballOwner != this) {
    float teammateX = ballOwner->getX();
    float teammateY = ballOwner->getY();

    // Move forward to attacking position to receive pass
    if (team == TEAM_BLUE) {
      // Blue team: move forward (to the right), ahead of teammate
      targetX = teammateX + 200.0f; // 200px ahead
      targetY =
          WINDOW_HEIGHT / 2 +
          (teammateY > WINDOW_HEIGHT / 2 ? -80.0f : 80.0f); // Opposite side
    } else {
      // Red team: move forward (to the left), ahead of teammate
      targetX = teammateX - 200.0f; // 200px ahead
      targetY =
          WINDOW_HEIGHT / 2 +
          (teammateY > WINDOW_HEIGHT / 2 ? -80.0f : 80.0f); // Opposite side
    }

    // Keep within field bounds
    if (targetX < 100)
      targetX = 100;
    if (targetX > WINDOW_WIDTH - 100)
      targetX = WINDOW_WIDTH - 100;
    if (targetY < 100)
      targetY = 100;
    if (targetY > WINDOW_HEIGHT - 100)
      targetY = WINDOW_HEIGHT - 100;
  }
  // SITUATION 2: Opponent has the ball - Defend (role-based behavior)
  else if (ballOwner != nullptr && ballOwner->getTeam() != team) {
    // Use role-based AI only when Red team is in full AI mode
    bool useRoleBasedAI = (team == TEAM_RED && redTeamAIMode);

    // Role 0: Defender - Patrol in front of goal (only in AI mode)
    if (useRoleBasedAI && aiRole == 0) {
      // Defend goal - patrol in front of goal (32px from goal line)
      if (team == TEAM_BLUE) {
        // Blue team: defend left goal (60 + 32 = 92)
        targetX = LEFT_GOAL_AREA_WIDTH + 32;
      } else {
        // Red team: defend right goal (1028 - 32 = 996)
        targetX = RIGHT_GOAL_AREA_X - 32;
      }

      // Simple straight-line patrol between top and bottom of goal
      float goalTop = GOAL_Y;
      float goalBottom = GOAL_Y + GOAL_HEIGHT;

      // Check if we need to change direction (at boundaries)
      if (y <= goalTop) {
        patrolOffset = 0.0f; // Switch to moving down
      } else if (y >= goalBottom) {
        patrolOffset = 1.0f; // Switch to moving up
      }

      // Move towards target X position first (straight line, no zigzag)
      float dx = targetX - x;
      if (std::abs(dx) > 5.0f) {
        // Not at defensive position yet - move straight there
        velocityX = (dx / std::abs(dx)) * speed;
        velocityY = 0; // No vertical movement while moving to position
      } else {
        // At defensive position - now patrol up and down
        velocityX = 0;

        // Set velocity directly for patrol (constant movement)
        if (patrolOffset < 0.5f) {
          velocityY = speed; // Moving down
        } else {
          velocityY = -speed; // Moving up
        }
      }

      // Update rotation angle
      angle = std::atan2(velocityY, velocityX != 0 ? velocityX : 0.1f) *
              180.0f / 3.14159265f;
      return; // Skip normal target-based movement
    }
    // Role 1: Presser - Chase the ball carrier to pressure (only in AI mode)
    else if (useRoleBasedAI && aiRole == 1) {
      // Follow the ball carrier aggressively
      float opponentX = ballOwner->getX();
      float opponentY = ballOwner->getY();

      targetX = opponentX;
      targetY = opponentY;

      // Try to intercept/pressure when close
      float dx = opponentX - x;
      float dy = opponentY - y;
      float distToOpponent = std::sqrt(dx * dx + dy * dy);

      // Kick when close enough to steal the ball
      if (distToOpponent < 60.0f) {
        isKickPressed = true;
      }
    }
    // Default behavior (player mode or Blue team): Patrol in front of goal
    else {
      // Defend goal - patrol in front of goal (32px from goal line)
      if (team == TEAM_BLUE) {
        // Blue team: defend left goal (60 + 32 = 92)
        targetX = LEFT_GOAL_AREA_WIDTH + 32;
      } else {
        // Red team: defend right goal (1028 - 32 = 996)
        targetX = RIGHT_GOAL_AREA_X - 32;
      }

      // Simple straight-line patrol between top and bottom of goal
      float goalTop = GOAL_Y;
      float goalBottom = GOAL_Y + GOAL_HEIGHT;

      // Check if we need to change direction (at boundaries)
      if (y <= goalTop) {
        patrolOffset = 0.0f; // Switch to moving down
      } else if (y >= goalBottom) {
        patrolOffset = 1.0f; // Switch to moving up
      }

      // Move towards target X position first (straight line, no zigzag)
      float dx = targetX - x;
      if (std::abs(dx) > 5.0f) {
        // Not at defensive position yet - move straight there
        velocityX = (dx / std::abs(dx)) * speed;
        velocityY = 0; // No vertical movement while moving to position
      } else {
        // At defensive position - now patrol up and down
        velocityX = 0;

        // Set velocity directly for patrol (constant movement)
        if (patrolOffset < 0.5f) {
          velocityY = speed; // Moving down
        } else {
          velocityY = -speed; // Moving up
        }
      }

      // Update rotation angle
      angle = std::atan2(velocityY, velocityX != 0 ? velocityX : 0.1f) *
              180.0f / 3.14159265f;
      return; // Skip normal target-based movement
    }
  }
  // SITUATION 3: No one has the ball - Chase it
  else {
    targetX = ballX;
    targetY = ballY;

    // Try to kick if close enough
    float dx = ballX - x;
    float dy = ballY - y;
    float distToBall = std::sqrt(dx * dx + dy * dy);

    if (distToBall < 45.0f) {
      isKickPressed = true;
    }
  }

  // Move towards target
  float dx = targetX - x;
  float dy = targetY - y;
  float dist = std::sqrt(dx * dx + dy * dy);

  if (dist > 10.0f) { // Dead zone to prevent jittering
    velocityX = (dx / dist) * speed;
    velocityY = (dy / dist) * speed;

    // Update rotation angle
    angle = std::atan2(velocityY, velocityX) * 180.0f / 3.14159265f;
  }
}

void Player::update(float deltaTime) {
  // Update kick cooldown
  if (kickCooldown > 0.0f) {
    kickCooldown -= deltaTime;
  }

  // Update possession time
  if (hasBall()) {
    possessionTime += deltaTime;
  }

  // Save previous position before moving
  prevX = x;
  prevY = y;

  // Apply velocity
  x += velocityX * deltaTime;
  y += velocityY * deltaTime;

  // Boundary collision
  int playerRadius = destRect.w / 2;

  if (x - playerRadius < 0) {
    x = playerRadius;
  }
  if (x + playerRadius > WINDOW_WIDTH) {
    x = WINDOW_WIDTH - playerRadius;
  }
  if (y - playerRadius < 0) {
    y = playerRadius;
  }
  if (y + playerRadius > WINDOW_HEIGHT) {
    y = WINDOW_HEIGHT - playerRadius;
  }

  // Goal area collision - players cannot enter goal zones
  // Left goal area (checkered zone on left side)
  if (x - playerRadius < LEFT_GOAL_AREA_WIDTH) {
    x = prevX;
    y = prevY;
  }
  // Right goal area (checkered zone on right side)
  if (x + playerRadius > RIGHT_GOAL_AREA_X) {
    x = prevX;
    y = prevY;
  }

  // Update render position (centered on player position)
  destRect.x = static_cast<int>(x - playerRadius);
  destRect.y = static_cast<int>(y - playerRadius);
}

// Check circular collision with another player
bool Player::checkCollisionWithPlayer(const Player *other) const {
  if (!other || other == this)
    return false;

  int radius = destRect.w / 2;
  int otherRadius = other->destRect.w / 2;
  float minDist = radius + otherRadius;

  float dx = x - other->x;
  float dy = y - other->y;
  float distSq = dx * dx + dy * dy;

  return distSq < (minDist * minDist);
}

// Resolve collision by pushing players apart slightly
void Player::resolveCollisionWithPlayer(Player *other) {
  if (!other || other == this)
    return;

  // Calculate vector between players
  float dx = x - other->x;
  float dy = y - other->y;
  float dist = std::sqrt(dx * dx + dy * dy);

  // Prevent division by zero
  if (dist < 0.1f) {
    dist = 0.1f;
    dx = 1.0f;
    dy = 0.0f;
  }

  // Normalize direction vector
  float dirX = dx / dist;
  float dirY = dy / dist;

  // Push distance - split equally between both players
  float pushDist = 2.5f;

  // Always push both players apart (regardless of who moved)
  x += dirX * pushDist;
  y += dirY * pushDist;

  other->x -= dirX * pushDist;
  other->y -= dirY * pushDist;

  // Reset velocities to prevent further collision
  velocityX = 0;
  velocityY = 0;
  other->velocityX = 0;
  other->velocityY = 0;
}

// Check AABB collision with goal
bool Player::checkCollisionWithGoal(const Goal *goal) const {
  if (!goal)
    return false;

  SDL_Rect playerRect = getCollider();
  SDL_Rect goalRect = goal->getCollisionRect();

  return SDL_HasIntersection(&playerRect, &goalRect);
}

// Resolve collision with goal by pushing player out
void Player::resolveCollisionWithGoal(const Goal *goal) {
  if (!goal)
    return;

  SDL_Rect goalRect = goal->getCollisionRect();
  int radius = destRect.w / 2;

  // Calculate center of goal
  float goalCenterX = goalRect.x + goalRect.w / 2.0f;
  float goalCenterY = goalRect.y + goalRect.h / 2.0f;

  // Calculate direction from goal center to player
  float dx = x - goalCenterX;
  float dy = y - goalCenterY;
  float dist = std::sqrt(dx * dx + dy * dy);

  if (dist < 0.001f)
    return;

  // Normalize
  float nx = dx / dist;
  float ny = dy / dist;

  // Find nearest point on goal AABB to player
  float nearestX = std::max((float)goalRect.x,
                            std::min(x, (float)(goalRect.x + goalRect.w)));
  float nearestY = std::max((float)goalRect.y,
                            std::min(y, (float)(goalRect.y + goalRect.h)));

  // Calculate distance to nearest point
  float distToGoalX = x - nearestX;
  float distToGoalY = y - nearestY;
  float distToGoal =
      std::sqrt(distToGoalX * distToGoalX + distToGoalY * distToGoalY);

  if (distToGoal < radius) {
    // Push player away from goal
    float pushDist = radius - distToGoal + 1.0f;
    if (distToGoal > 0.001f) {
      x += (distToGoalX / distToGoal) * pushDist;
      y += (distToGoalY / distToGoal) * pushDist;
    } else {
      // If player exactly on goal, push in direction from goal center
      x += nx * pushDist;
      y += ny * pushDist;
    }
  }
}

void Player::render(SDL_Renderer *renderer) {
  if (texture) {
    SDL_RenderCopyEx(renderer, texture, &srcRect, &destRect, angle, nullptr,
                     SDL_FLIP_NONE);
  }
}

void Player::kick() {
  // Kick action - will be used when checking ball collision
  canKick = true;
}

// Collision detection helper
bool checkCollision(SDL_Rect a, SDL_Rect b) {
  return SDL_HasIntersection(&a, &b);
}

void Player::kickBall(Ball *ball) {
  if (!ball)
    return;

  SDL_Rect playerRect = getCollider();
  SDL_Rect ballRect = ball->getCollider();

  // Check collision
  if (checkCollision(playerRect, ballRect)) {
    // Get ball speed to determine if it's a flying ball
    float ballSpeed = ball->getSpeed();
    bool isBallFlying = ballSpeed > 50.0f; // Ball is "flying" if speed > 50

    // AUTO POSSESSION: Ball flying and hits ANY player (not owner) -> that
    // player gains ownership
    if (isBallFlying && ballOwner != this) {
      ballOwner = this;
      possessionTime = 0.0f;
      ball->setVelocity(0.0f, 0.0f); // Stop ball when caught
      kickCooldown = KICK_COOLDOWN;
      return;
    }

    // AI players can also take ownership of unowned ball or after cooldown
    if (!active) {
      // Take ownership if no one owns it or after cooldown
      if (ballOwner == nullptr || (ballOwner != this && kickCooldown <= 0.0f)) {
        ballOwner = this;
        possessionTime = 0.0f;
        ball->setVelocity(0.0f, 0.0f); // Stop ball immediately
        kickCooldown = KICK_COOLDOWN;  // Set cooldown for AI too
      }

      // AI holds/shoots the ball if they have possession
      if (hasBall()) {
        if (isKickPressed && possessionTime >= POSSESSION_MIN_TIME) {
          // Shoot ball
          shootBall(ball);
        } else {
          // Hold/dribble ball
          holdBall(ball);
        }
      }
      return;
    }

    // Active player: Take ownership if no one owns it or after cooldown
    if (ballOwner == nullptr || (ballOwner != this && kickCooldown <= 0.0f)) {
      ballOwner = this;
      possessionTime = 0.0f;
      ball->setVelocity(0.0f, 0.0f); // Stop ball immediately
    }

    // If this player owns ball
    if (hasBall()) {
      if (isKickPressed && possessionTime >= POSSESSION_MIN_TIME) {
        // Shoot ball
        shootBall(ball);
      } else {
        // Hold/dribble ball
        holdBall(ball);
      }
    }
  }
}

void Player::holdBall(Ball *ball) {
  if (!ball || !hasBall())
    return;

  // Place ball in front of player based on movement direction
  // If not moving, use current angle
  float dirX = std::cos(angle * 3.14159265f / 180.0f);
  float dirY = std::sin(angle * 3.14159265f / 180.0f);

  // Position ball slightly in front
  float ballX = x + dirX * DRIBBLE_OFFSET;
  float ballY = y + dirY * DRIBBLE_OFFSET;

  ball->setPosition(ballX, ballY);
  ball->setVelocity(0.0f, 0.0f); // Ball doesn't move independently
}

void Player::shootBall(Ball *ball) {
  if (!ball || !hasBall())
    return;

  // Calculate shoot direction
  float dirX = std::cos(angle * 3.14159265f / 180.0f);
  float dirY = std::sin(angle * 3.14159265f / 180.0f);

  // Place ball further in front before shooting (push away)
  float ballX = x + dirX * SHOOT_OFFSET;
  float ballY = y + dirY * SHOOT_OFFSET;
  ball->setPosition(ballX, ballY);

  // Apply shoot force
  ball->applyForce(dirX * SHOOT_FORCE, dirY * SHOOT_FORCE);

  // Release ownership
  ballOwner = nullptr;
  kickCooldown = KICK_COOLDOWN;
  possessionTime = 0.0f;
}

SDL_Rect Player::getCollider() const {
  int playerRadius = destRect.w / 2;
  return {static_cast<int>(x - playerRadius),
          static_cast<int>(y - playerRadius), destRect.w, destRect.h};
}

void Player::setPosition(float newX, float newY) {
  x = newX;
  y = newY;
}
