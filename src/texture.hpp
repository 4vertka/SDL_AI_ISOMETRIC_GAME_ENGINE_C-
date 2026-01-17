#pragma once

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <memory>
#include <string>

constexpr int NUM_ISOMETRIC_TILES = 11;

namespace Core {

struct textureInfo {
  float x{};
  float y{};
  int width{};
  int height{};
  double angle{};
  SDL_FPoint center{0, 0};
  SDL_FRect cliprect{0, 0, 0, 0};
  SDL_FlipMode flipType{SDL_FLIP_NONE};

  std::unique_ptr<SDL_Texture, decltype(&SDL_DestroyTexture)> texture{
      nullptr, SDL_DestroyTexture};
};

class ProcessTexture {
public:
  bool loadTexture(SDL_Renderer &renderer, textureInfo *texture,
                   const std::string &path);

  void textureInit(textureInfo *texture, int x, int y, double angle,
                   SDL_FPoint center, SDL_FRect cliprect,
                   SDL_FlipMode flipType);

  void textureRender(SDL_Renderer &renderer, textureInfo *texture, int x,
                     int y);

private:
};
} // namespace Core
