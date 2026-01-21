#include "worldMap.hpp"
#include <cmath>

namespace Core {

void WorldMap::load(const std::vector<std::vector<int>> &levelData) {
  m_grid = levelData;
  m_camera.mapHeight = static_cast<int>(levelData.size());
  m_camera.mapWidth =
      (levelData.size() > 0) ? static_cast<int>(levelData.at(0).size()) : 0;
}

void WorldMap::projectToIso(Point2D &point) const {
  float tx = point.x - point.y;
  float ty = (point.x + point.y) / 2.0f;
  point.x = tx;
  point.y = ty;
}

Point2D WorldMap::screenToGrid(float mouseX, float mouseY) const {
  Point2D isoCam = m_cameraCartesian;
  projectToIso(isoCam);

  float relX = mouseX - m_centerX - isoCam.x; // m_cameraCartesian.x;
  float relY = mouseY - m_centerY - isoCam.y; // m_cameraCartesian.y;

  float worldX = (relX / 2.0f + relY);
  float worldY = (relY - relX / 2.0f);

  return {std::floor(worldX / TILE_SIZE), std::floor(worldY / TILE_SIZE)};
}

void WorldMap::draw(SDL_Renderer *renderer, ProcessTexture &loader, int screenW,
                    int screenH) {

  Point2D isoCam = m_cameraCartesian;
  projectToIso(isoCam);

  for (int i = 0; i < m_camera.mapHeight; ++i) {
    for (int j = 0; j < m_camera.mapWidth; ++j) {
      Point2D pt = {(float)(j * TILE_SIZE), (float)(i * TILE_SIZE)};
      projectToIso(pt);

      float finalX = pt.x + m_centerX + isoCam.x;
      float finalY = pt.y + m_centerY + isoCam.y;

      if (finalX < -64.0f || finalX > screenW + 64.0f || finalY < -64.0f ||
          finalY > screenH + 64.0f) {
        continue;
      }

      int tileID = m_grid[i][j];
      m_tilesTexture.cliprect = m_tilesRects[tileID];

      // float finalX = pt.x + CENTER_X + m_cameraCartesian.x;
      // float finalY = pt.y + CENTER_Y + m_cameraCartesian.y;

      loader.textureRender(*renderer, &m_tilesTexture, (int)(finalX - 16),
                           (int)(finalY - 16));
    }
  }
}

void WorldMap::drawCursor(SDL_Renderer *renderer, ProcessTexture &loader,
                          const SDL_FRect &mouseRect) {

  Point2D isoCam = m_cameraCartesian;
  projectToIso(isoCam);

  Point2D gridPos = screenToGrid(mouseRect.x, mouseRect.y);

  Point2D renderPos = {(gridPos.x * TILE_SIZE), (gridPos.y * TILE_SIZE)};

  projectToIso(renderPos);

  float finalX = renderPos.x + m_centerX + isoCam.x; // m_cameraCartesian.x;
  float finalY = renderPos.y + m_centerY + isoCam.y; // m_cameraCartesian.y;

  m_tilesTexture.cliprect = m_tilesRects[0];
  loader.textureRender(*renderer, &m_tilesTexture, (int)(finalX - 16),
                       (int)(finalY - 16));
}

void WorldMap::setTile(int x, int y, int value) {
  if (y >= 0 && y < m_camera.mapHeight && x >= 0 && x < m_camera.mapWidth) {
    m_grid[y][x] = value;
  }
}

std::vector<std::vector<int>> WorldMap::generateBigMap(int width, int height) {
  std::vector<std::vector<int>> bigMap(height, std::vector<int>(width, 0));

  for (int y = 0; y < height; ++y) {
    for (int x = 0; x < width; ++x) {
      int tile = 0;

      if (x > 5 && x < width - 5 && y > 5 && y < height - 5) {
        tile = 26;
      } else if ((x + y) % 15 == 0) {
        tile = 60;
      } else if (x < 2 || y < 2 || x > width - 3 || y > height - 3) {
        tile = 108;
      }

      bigMap[y][x] = tile;
    }
  }
  return bigMap;
}

void WorldMap::updateCenter(int windowW, int windowH) {
  m_centerX = windowW / 2.0f;
  m_centerY = windowH / 2.0f;
}

} // namespace Core
