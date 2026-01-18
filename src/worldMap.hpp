#pragma once

#include "./texture.hpp"
#include "mapData.hpp"
#include <array>
#include <vector>

namespace Core {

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
  static constexpr int CENTER_X = TILE_SIZE * 30;
  static constexpr int CENTER_Y = TILE_SIZE * 5;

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
  std::array<SDL_FRect, 11> m_tilesRects{};

private:
  std::vector<std::vector<int>> m_grid;
};

}; // namespace Core
