#include "TileMap.h"
#include <SDL2/SDL_image.h>
#include <fstream>
#include <iostream>
#include <sstream>


TileMap::TileMap(int width, int height, int tileSize)
    : width(width), height(height), tileSize(tileSize), tilesetTexture(nullptr),
      tilesetColumns(0) {
  tiles.resize(height, std::vector<int>(width, 0));
}

TileMap::~TileMap() {
  if (tilesetTexture) {
    SDL_DestroyTexture(tilesetTexture);
  }
}

bool TileMap::loadFromFile(const std::string &filename) {
  std::ifstream file(filename);
  if (!file.is_open()) {
    std::cout << "Failed to open tilemap file: " << filename << std::endl;
    return false;
  }

  std::string line;
  int row = 0;

  while (std::getline(file, line) && row < height) {
    std::stringstream ss(line);
    std::string cell;
    int col = 0;

    while (std::getline(ss, cell, ',') && col < width) {
      tiles[row][col] = std::stoi(cell);
      col++;
    }
    row++;
  }

  file.close();
  std::cout << "Tilemap loaded: " << filename << " (" << width << "x" << height
            << ")" << std::endl;
  return true;
}

bool TileMap::loadTileset(const std::string &filename, SDL_Renderer *renderer) {
  SDL_Surface *surface = IMG_Load(filename.c_str());
  if (!surface) {
    std::cout << "Failed to load tileset: " << filename << std::endl;
    std::cout << "IMG Error: " << IMG_GetError() << std::endl;
    return false;
  }

  tilesetTexture = SDL_CreateTextureFromSurface(renderer, surface);

  // Calculate columns based on tileset width
  tilesetColumns = surface->w / tileSize;

  std::cout << "Tileset loaded: " << filename << std::endl;
  std::cout << "Tileset size: " << surface->w << "x" << surface->h << std::endl;
  std::cout << "Tile size: " << tileSize << "x" << tileSize << std::endl;
  std::cout << "Columns: " << tilesetColumns << std::endl;

  SDL_FreeSurface(surface);

  if (!tilesetTexture) {
    std::cout << "Failed to create texture from tileset" << std::endl;
    return false;
  }

  return true;
}

void TileMap::render(SDL_Renderer *renderer) {
  if (!tilesetTexture)
    return;

  for (int row = 0; row < height; row++) {
    for (int col = 0; col < width; col++) {
      int tileID = tiles[row][col];

      // Calculate source rect from tileset
      int srcX = (tileID % tilesetColumns) * tileSize;
      int srcY = (tileID / tilesetColumns) * tileSize;

      SDL_Rect srcRect = {srcX, srcY, tileSize, tileSize};
      SDL_Rect destRect = {col * tileSize, row * tileSize, tileSize, tileSize};

      SDL_RenderCopy(renderer, tilesetTexture, &srcRect, &destRect);
    }
  }
}

int TileMap::getTile(int x, int y) const {
  if (x < 0 || x >= width || y < 0 || y >= height) {
    return -1;
  }
  return tiles[y][x];
}

void TileMap::setTile(int x, int y, int tileID) {
  if (x >= 0 && x < width && y >= 0 && y < height) {
    tiles[y][x] = tileID;
  }
}

bool TileMap::isCollidable(int x, int y) const {
  int tileID = getTile(x, y);
  // Customize based on your tileset
  // For example, tile 0 might be walkable, others not
  return tileID > 0;
}
