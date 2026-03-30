#include "Goal.h"
#include <SDL2/SDL_image.h>
#include <iostream>

Goal::Goal(int x, int y, bool isLeft)
    : x(x), y(y), isLeft(isLeft), partWidth(0), partHeight(0) {}

Goal::~Goal() {
  for (auto texture : partTextures) {
    if (texture) {
      SDL_DestroyTexture(texture);
    }
  }
}

bool Goal::loadSprites(const std::vector<std::string> &spritePaths,
                       SDL_Renderer *renderer) {
  if (spritePaths.size() != 3) {
    std::cout << "Goal requires exactly 3 sprite parts!" << std::endl;
    return false;
  }

  for (const auto &path : spritePaths) {
    SDL_Surface *surface = IMG_Load(path.c_str());
    if (!surface) {
      std::cout << "Failed to load goal sprite: " << path << std::endl;
      std::cout << "IMG Error: " << IMG_GetError() << std::endl;
      return false;
    }

    // Store dimensions from first sprite
    if (partWidth == 0) {
      partWidth = surface->w;
      partHeight = surface->h;
    }

    SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_FreeSurface(surface);

    if (!texture) {
      std::cout << "Failed to create texture for goal sprite: " << path
                << std::endl;
      return false;
    }

    partTextures.push_back(texture);
  }

  std::cout << "Goal loaded successfully! (" << (isLeft ? "Left" : "Right")
            << ")" << std::endl;
  std::cout << "Part size: " << partWidth << "x" << partHeight << std::endl;
  return true;
}

void Goal::render(SDL_Renderer *renderer) {
  if (partTextures.size() != 3)
    return;

  // Render 3 parts stacked vertically
  for (int i = 0; i < 3; i++) {
    SDL_Rect destRect = {x, y + (i * partHeight), partWidth, partHeight};
    SDL_RenderCopy(renderer, partTextures[i], nullptr, &destRect);
  }
}

SDL_Rect Goal::getCollisionRect() const {
  // Return the collision area (full goal height)
  return {
      x, y, partWidth,
      partHeight * 3 // 3 parts stacked
  };
}
