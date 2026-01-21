#pragma once

#include "./texture.hpp"
#include "./worldMap.hpp"
#include <SDL3/SDL.h>

namespace Core {

class PlayerClass {
public:
  void initPlayer(SDL_Renderer *renderer);

  void render(SDL_Renderer *renderer, const WorldMap &map);

  void updateAnimation(float deltaTime);

  void handleInput(const bool *keystate);

  Point2D m_pos{100.0f, 100.0f};
  float m_PlayerMoveSpeed{1.0f};
  bool m_IsMoving{false};

private:
  textureInfo m_PlayerTextureInfo;
  ProcessTexture m_PlayerTexture;

  int m_currentFrame{0};
  int m_animationRow{0};
  float m_animTimer{0.0f};
  float m_frameDuration{0.05f};
};

}; // namespace Core
