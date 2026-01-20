#pragma once

#include "./texture.hpp"
#include "mapData.hpp"
#include <array>
#include <vector>

namespace Core {

constexpr int WINDOW_HEIGHT = 1080;
constexpr int WINDOW_WIDTH = 1920;

struct IsoCamera {
  int scrollX{};
  int scrollY{};
  int mapHeight{};
  int mapWidth{};
};

struct Point2D {
  float x{0.0f};
  float y{0.0f};
};

class WorldMap {
public:
  static constexpr int TILE_SIZE = 16;
  static constexpr int CENTER_X = 960; // TILE_SIZE * 30;
  static constexpr int CENTER_Y = 540; // TILE_SIZE * 5;
  static constexpr int NUM_ISOMETRIC_TILES = 128;

  void load(const std::vector<std::vector<int>> &levelData);
  void setTile(int x, int y, int value);

  // Math
  void projectToIso(Point2D &point) const;
  Point2D screenToGrid(float mouseX, float mouseY) const;

  void draw(SDL_Renderer *renderer, ProcessTexture &loader);
  void drawCursor(SDL_Renderer *renderer, ProcessTexture &loader,
                  const SDL_FRect &mouseRect);

  IsoCamera m_camera;
  Point2D m_cameraCartesian{0, 0};
  float m_scrollSpeed{0.3f};

  textureInfo m_tilesTexture;
  std::array<SDL_FRect, NUM_ISOMETRIC_TILES> m_tilesRects{};
  std::vector<std::vector<int>> generateBigMap(int width, int height);

private:
  std::vector<std::vector<int>> m_grid;
};

}; // namespace Core
