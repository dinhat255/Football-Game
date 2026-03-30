#ifndef TEXTUREMANAGER_H
#define TEXTUREMANAGER_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <map>
#include <string>


class TextureManager {
public:
  static TextureManager &getInstance();

  // Load and get textures
  SDL_Texture *loadTexture(const std::string &filename, SDL_Renderer *renderer);
  SDL_Texture *getTexture(const std::string &id);

  // Render helpers
  void draw(const std::string &id, int x, int y, int width, int height,
            SDL_Renderer *renderer);
  void drawFrame(const std::string &id, int x, int y, int width, int height,
                 int row, int frame, SDL_Renderer *renderer);

  // Cleanup
  void clean();

private:
  TextureManager() {}
  ~TextureManager() {}
  TextureManager(const TextureManager &) = delete;
  TextureManager &operator=(const TextureManager &) = delete;

  std::map<std::string, SDL_Texture *> textureMap;
};

#endif // TEXTUREMANAGER_H
