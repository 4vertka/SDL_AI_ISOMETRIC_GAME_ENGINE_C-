#include "worldMap.hpp"
#include <cmath>

namespace Core {

void WorldMap::load(const std::vector<std::vector<int>> &levelData) {
  _grid = levelData;
  _isoTileMap.mapHeight = static_cast<int>(levelData.size());
  _isoTileMap.mapWidth =
      (levelData.size() > 0) ? static_cast<int>(levelData.at(0).size()) : 0;
}

void WorldMap::setTile(int x, int y, int value) {
  if (y >= 0 && y < _isoTileMap.mapHeight && x >= 0 &&
      x < _isoTileMap.mapWidth) {
    _grid[y][x] = value;
  }
}

void WorldMap::initISOEngine(isoTileMap *isoTileMap, int tileSizeInPixels) {
  if (isoTileMap == nullptr) {
    SDL_Log("isoTileMap is nullptr\n");
    return;
  }

  if (tileSizeInPixels <= 0) {
    TILESIZE = 16;
  } else {
    TILESIZE = tileSizeInPixels;
  }

  isoTileMap->scrollX = 0;
  isoTileMap->scrollY = 0;
  isoTileMap->mapHeight = 0;
  isoTileMap->mapWidth = 0;
}

void WorldMap::setISOMapSize(isoTileMap *isoTileMap, int width, int height) {
  if (isoTileMap == nullptr) {
    SDL_Log("isoTileMap is nullptr\n");
    return;
  }

  isoTileMap->mapWidth = width;
  isoTileMap->mapHeight = height;
}

void WorldMap::convert2dToISO(point2D *point) {
  int tmpX = point->x - point->y;
  int tmpY = (point->x + point->y) / 2;

  point->x = tmpX;
  point->y = tmpY;
}

point2D WorldMap::getTileCoordinates(const point2D &point) const {
  return {static_cast<int>(point.x / TILESIZE),
          static_cast<int>(point.y / TILESIZE)};
}

void WorldMap::drawIsoMouse(SDL_Renderer *renderer) {
  const int centerX{16 * 30};
  const int centerY{16 * 5};

  float relX = mouseRect.x - centerX;
  float relY = mouseRect.y - centerY;

  float worldX = (relX / 2.0f + relY);
  float worldY = (relY - relX / 2.0f);

  snappedPoint.x =
      static_cast<int>(std::floor((worldX - _isoTileMap.scrollX) / TILESIZE)) *
      TILESIZE;
  snappedPoint.y =
      static_cast<int>(std::floor((worldY - _isoTileMap.scrollY) / TILESIZE)) *
      TILESIZE;

  point2D renderPoint;
  renderPoint.x = snappedPoint.x + _isoTileMap.scrollX;
  renderPoint.y = snappedPoint.y + _isoTileMap.scrollY;
  convert2dToISO(&renderPoint);

  float offsetX = 16.0f;
  float offsetY = 16.0f;

  tilesTexture.cliprect = tilesRects.at(0);
  // processTexture.textureRender(*renderer, &tilesTexture,
  //                              renderPoint.x + centerX - offsetX,
  //                              renderPoint.y + centerY - offsetY);
}

} // namespace Core
