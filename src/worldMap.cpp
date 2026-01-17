#include "worldMap.hpp"
#include <cmath>

namespace Core {

void WorldMap::load(const std::vector<std::vector<int>> &levelData) {
  _grid = levelData;
  _isoTileMap.mapHeight = static_cast<int>(levelData.size());
  _isoTileMap.mapWidth =
      (levelData.size() > 0) ? static_cast<int>(levelData.at(0).size()) : 0;
}

void WorldMap::setTile(int x, int y, int value) { _grid.at(y).at(x) = value; }

void WorldMap::drawIsoMap(SDL_Renderer *renderer) {
  int tile{};

  point2D point;
  int centerX{16 * 30};
  int centerY{16 * 5};

  for (int i = 0; i < _isoTileMap.mapHeight; ++i) {
    for (int j = 0; j < _isoTileMap.mapWidth; ++j) {

      point.x = (j * TILESIZE) + _isoTileMap.scrollX;
      point.y = (i * TILESIZE) + _isoTileMap.scrollY;

      tile = _grid.at(i).at(j);

      tilesTexture.cliprect = tilesRects.at(tile);

      convert2dToISO(&point);

      processTexture.textureRender(*renderer, &tilesTexture, point.x + centerX,
                                   point.y + centerY);
    }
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

  float relativeX = mouseRect.x - centerX - _isoTileMap.scrollX;
  float relativeY = mouseRect.y - centerY - _isoTileMap.scrollY;

  float gridX = (relativeX / 2.0f + relativeY);
  float gridY = (relativeY - relativeX / 2.0f);

  snappedPoint.x = static_cast<int>(std::floor(gridX / TILESIZE)) * TILESIZE;
  snappedPoint.y = static_cast<int>(std::floor(gridY / TILESIZE)) * TILESIZE;

  point2D renderPoint = snappedPoint;
  convert2dToISO(&renderPoint);

  tilesTexture.cliprect = tilesRects.at(0);
  processTexture.textureRender(*renderer, &tilesTexture,
                               renderPoint.x + centerX + _isoTileMap.scrollX,
                               renderPoint.y + centerY + _isoTileMap.scrollY);
}

} // namespace Core
