#ifndef TILEMAP_H
#define TILEMAP_H

#include <SDL2/SDL.h>
#include <string>
#include <vector>

class TileMap {
public:
  TileMap(int width, int height, int tileSize);
  ~TileMap();

  // Load and render
  bool loadFromFile(const std::string &filename);
  bool loadTileset(const std::string &filename, SDL_Renderer *renderer);
  void render(SDL_Renderer *renderer);

  // Tile management
  int getTile(int x, int y) const;
  void setTile(int x, int y, int tileID);

  // Collision
  bool isCollidable(int x, int y) const;

  // Getters
  int getWidth() const { return width; }
  int getHeight() const { return height; }
  int getTileSize() const { return tileSize; }

private:
  int width, height;
  int tileSize;
  std::vector<std::vector<int>> tiles;

  // Tileset
  SDL_Texture *tilesetTexture;
  int tilesetColumns;
};

#endif // TILEMAP_H
