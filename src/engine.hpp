#pragma once

#include "texture.hpp"
#include "worldMap.hpp"
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <array>
#include <memory>
#include <string>

namespace Core {

constexpr int WINDOW_HEIGHT = 700;
constexpr int WINDOW_WIDTH = 1200;

class Engine {
public:
  Engine(std::string_view windowName);
  ~Engine();

  void draw();
  void update();
  void updateInput();

  bool quitLoop{false};

  void setupRect(SDL_FRect *rect, float x, float y, int width, int height);

  void initTileClip();

  void initTexture();

  void getMouseTileClick(float screenX, float screenY, int newTileID);
  void drawIsoMap();

private:
  std::unique_ptr<SDL_Window, decltype(&SDL_DestroyWindow)> window{
      nullptr, SDL_DestroyWindow};

  std::unique_ptr<SDL_Renderer, decltype(&SDL_DestroyRenderer)> renderer{
      nullptr, SDL_DestroyRenderer};

  SDL_Event event;

  ProcessTexture processTexture;

  WorldMap _worldMap;
};
} // namespace Core
