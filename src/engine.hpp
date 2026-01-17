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

struct isoTileMap {
  int scrollX{};
  int scrollY{};
  int mapHeight{};
  int mapWidth{};
};

struct point2D {
  int x{};
  int y{};
};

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

  void initISOEngine(isoTileMap *isoTileMap, int tileSizeInPixels);
  void setISOMapSize(isoTileMap *isoTileMap, int width, int height);

  void convert2dToISO(point2D *point);

  point2D getTileCoordinates(const point2D &point) const;

  void drawIsoMouse();

private:
  std::unique_ptr<SDL_Window, decltype(&SDL_DestroyWindow)> window{
      nullptr, SDL_DestroyWindow};

  std::unique_ptr<SDL_Renderer, decltype(&SDL_DestroyRenderer)> renderer{
      nullptr, SDL_DestroyRenderer};

  SDL_Event event;

  SDL_FRect mouseRect;

  textureInfo tilesTexture;
  std::array<SDL_FRect, NUM_ISOMETRIC_TILES> tilesRects{};

  ProcessTexture processTexture;
  unsigned int TILESIZE{};

  point2D mousePoint;
  isoTileMap _isoTileMap;
};
} // namespace Core
