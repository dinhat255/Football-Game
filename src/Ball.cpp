#include "Ball.h"
#include "constants.h"
#include <SDL2/SDL_image.h>
#include <cmath>
#include <iostream>

Ball::Ball(float x, float y)
    : x(x), y(y), velocityX(0), velocityY(0), friction(0.98f),
      goalScored(false), texture(nullptr) {
  srcRect = {0, 0, 0, 0};
  destRect = {0, 0, 32, 32}; // Ball size 32x32
}

Ball::~Ball() {
  if (texture) {
    SDL_DestroyTexture(texture);
  }
}

bool Ball::loadSprite(const std::string &spritePath, SDL_Renderer *renderer) {
  SDL_Surface *surface = IMG_Load(spritePath.c_str());
  if (!surface) {
    std::cout << "Failed to load ball sprite: " << spritePath << std::endl;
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
    std::cout << "Failed to create texture for ball" << std::endl;
    return false;
  }

  std::cout << "Ball sprite loaded! Size: " << destRect.w << "x" << destRect.h
            << std::endl;
  return true;
}

void Ball::update(float deltaTime) {
  // Apply velocity
  x += velocityX * deltaTime;
  y += velocityY * deltaTime;

  // Apply friction
  velocityX *= friction;
  velocityY *= friction;

  // Stop if velocity is very small
  if (std::abs(velocityX) < 0.1f)
    velocityX = 0;
  if (std::abs(velocityY) < 0.1f)
    velocityY = 0;

  // Boundary collision (bounce off walls) - but not after goal scored
  int ballRadius = destRect.w / 2;

  if (!goalScored) {
    // Left and right boundaries with goal area exception
    // Left side
    if (x - ballRadius < LEFT_GOAL_AREA_WIDTH) {
      // Check if ball is in goal area (vertically aligned with goal)
      bool inGoalArea = (y >= GOAL_Y && y <= GOAL_Y + GOAL_HEIGHT);

      if (!inGoalArea) {
        // Not in goal area - bounce off invisible wall
        x = LEFT_GOAL_AREA_WIDTH + ballRadius;
        velocityX = -velocityX * 0.8f;
      }
      // If in goal area, let ball pass through for scoring
    }

    // Right side
    if (x + ballRadius > RIGHT_GOAL_AREA_X) {
      // Check if ball is in goal area (vertically aligned with goal)
      bool inGoalArea = (y >= GOAL_Y && y <= GOAL_Y + GOAL_HEIGHT);

      if (!inGoalArea) {
        // Not in goal area - bounce off invisible wall
        x = RIGHT_GOAL_AREA_X - ballRadius;
        velocityX = -velocityX * 0.8f;
      }
      // If in goal area, let ball pass through for scoring
    }
  }

  // Screen edge boundaries (hard limit) - but allow ball to pass through in
  // goal area
  bool inGoalAreaY = (y >= GOAL_Y && y <= GOAL_Y + GOAL_HEIGHT);

  if (!inGoalAreaY && !goalScored) {
    // Only apply hard limits if NOT in goal area and goal not scored
    if (x - ballRadius < 0) {
      x = ballRadius;
      velocityX = -velocityX * 0.8f;
    }
    if (x + ballRadius > WINDOW_WIDTH) {
      x = WINDOW_WIDTH - ballRadius;
      velocityX = -velocityX * 0.8f;
    }
  }

  // Invisible wall behind goals (even when goalScored = true)
  // Wall is 32px deep from the goal line, not from screen edge
  if (inGoalAreaY) {
    // Left goal - wall at x = LEFT_GOAL_AREA_WIDTH - GOAL_BACK_WALL_OFFSET (60
    // - 32 = 28)
    if (x < LEFT_GOAL_AREA_WIDTH - GOAL_BACK_WALL_OFFSET) {
      x = LEFT_GOAL_AREA_WIDTH - GOAL_BACK_WALL_OFFSET;
      velocityX = 0;     // Stop, don't bounce
      velocityY *= 0.5f; // Reduce vertical velocity
    }
    // Right goal - wall at x = RIGHT_GOAL_AREA_X + GOAL_BACK_WALL_OFFSET (1028
    // + 32 = 1060)
    if (x > RIGHT_GOAL_AREA_X + GOAL_BACK_WALL_OFFSET) {
      x = RIGHT_GOAL_AREA_X + GOAL_BACK_WALL_OFFSET;
      velocityX = 0;     // Stop, don't bounce
      velocityY *= 0.5f; // Reduce vertical velocity
    }
  }

  // Top and bottom boundaries
  // Always apply top/bottom limits, even after goal scored
  if (y - ballRadius < 0) {
    y = ballRadius;
    velocityY = -velocityY * 0.8f;
  }
  if (y + ballRadius > WINDOW_HEIGHT) {
    y = WINDOW_HEIGHT - ballRadius;
    velocityY = -velocityY * 0.8f;
  }

  // Update render position
  destRect.x = static_cast<int>(x - ballRadius);
  destRect.y = static_cast<int>(y - ballRadius);
}

void Ball::render(SDL_Renderer *renderer) {
  if (texture) {
    SDL_RenderCopy(renderer, texture, &srcRect, &destRect);
  }
}

void Ball::applyForce(float forceX, float forceY) {
  velocityX += forceX;
  velocityY += forceY;

  // Cap maximum velocity
  const float maxSpeed = 600.0f;
  float speed = std::sqrt(velocityX * velocityX + velocityY * velocityY);
  if (speed > maxSpeed) {
    velocityX = (velocityX / speed) * maxSpeed;
    velocityY = (velocityY / speed) * maxSpeed;
  }
}

void Ball::dampVelocity(float factor) {
  velocityX *= factor;
  velocityY *= factor;
}

float Ball::getSpeed() const {
  return std::sqrt(velocityX * velocityX + velocityY * velocityY);
}

void Ball::reset() {
  // Reset to center of field
  x = WINDOW_WIDTH / 2.0f;
  y = WINDOW_HEIGHT / 2.0f;
  velocityX = 0;
  velocityY = 0;
  goalScored = false; // Re-enable bounce
}

SDL_Rect Ball::getCollider() const {
  int ballRadius = destRect.w / 2;
  return {static_cast<int>(x - ballRadius), static_cast<int>(y - ballRadius),
          destRect.w, destRect.h};
}

void Ball::setPosition(float newX, float newY) {
  x = newX;
  y = newY;
}

void Ball::setVelocity(float vx, float vy) {
  velocityX = vx;
  velocityY = vy;
}

void Ball::setGoalScored(bool scored) { goalScored = scored; }
