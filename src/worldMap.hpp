#pragma once

#include "./texture.hpp"
#include "mapData.hpp"
#include <vector>

namespace Core {
class WorldMap {
public:
  void load(const std::vector<std::vector<int>> &levelData);

  int getTile(int x, int y) const { return _grid.at(y).at(x); }

  void setTile(int x, int y, int value);

private:
  std::vector<std::vector<int>> _grid{};
};

}; // namespace Core
