#include "worldMap.hpp"

namespace Core {

void WorldMap::load(const std::vector<std::vector<int>> &levelData) {
  _grid = levelData;
}

void WorldMap::setTile(int x, int y, int value) { _grid.at(y).at(x) = value; }

} // namespace Core
