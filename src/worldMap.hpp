#pragma once

#include "./texture.hpp"
#include "mapData.hpp"
#include <array>
#include <vector>

namespace Core {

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

class WorldMap {
public:
  void initISOEngine(isoTileMap *isoTileMap, int tileSizeInPixels);
  void setISOMapSize(isoTileMap *isoTileMap, int width, int height);

  void convert2dToISO(point2D *point);

  point2D getTileCoordinates(const point2D &point) const;

  void drawIsoMouse();

  void load(const std::vector<std::vector<int>> &levelData);

  int getTile(int x, int y) const { return _grid.at(y).at(x); }

  void setTile(int x, int y, int value);

  void drawIsoMap(SDL_Renderer *renderer);

  void drawIsoMouse(SDL_Renderer *renderer);

  unsigned int TILESIZE{};
  isoTileMap _isoTileMap;
  SDL_FRect mouseRect;
  textureInfo tilesTexture;
  std::array<SDL_FRect, NUM_ISOMETRIC_TILES> tilesRects{};
  float mapScrollSpeed{5};
  point2D snappedPoint;

private:
  std::vector<std::vector<int>> _grid{};
  ProcessTexture processTexture;
};

}; // namespace Core
