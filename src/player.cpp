#include "./player.hpp"

namespace Core {

void PlayerClass::initPlayer(SDL_Renderer *renderer) {

  m_PlayerTexture.textureInit(&m_PlayerTextureInfo, 0, 0, 0, {0, 0},
                              {0, 0, 0, 0}, SDL_FLIP_NONE);

  m_PlayerTexture.loadTexture(*renderer, &m_PlayerTextureInfo,
                              "assets/character-Sheet.png");
}

void PlayerClass::render(SDL_Renderer *renderer, const WorldMap &map) {
  Point2D isoPos = m_pos;
  map.projectToIso(isoPos);

  Point2D isoCam = map.m_cameraCartesian;
  map.projectToIso(isoCam);

  float finalX =
      isoPos.x + WorldMap::CENTER_X + isoCam.x; // map.m_cameraCartesian.x;
  float finalY =
      isoPos.y + WorldMap::CENTER_Y + isoCam.y; // map.m_cameraCartesian.y;

  m_PlayerTextureInfo.cliprect = {(float)(m_currentFrame * 100),
                                  (float)(m_animationRow * 100), 100.0f,
                                  100.0f};

  m_PlayerTexture.textureRender(*renderer, &m_PlayerTextureInfo,
                                (int)(finalX - 50), (int)(finalY - 50));
}

void PlayerClass::updateAnimation(float deltaTime) {
  if (!m_IsMoving)
    return;

  m_animTimer += deltaTime;

  if (m_animTimer >= m_frameDuration) {
    m_animTimer = 0.0f;
    const int totalFramsInRow = 12;
    m_currentFrame = (m_currentFrame + 1) % totalFramsInRow;
  }
}

void PlayerClass::handleInput(const bool *keystate) {

  m_IsMoving = false;

  if (keystate[SDL_SCANCODE_UP]) {
    m_pos.y -= m_PlayerMoveSpeed;
    m_animationRow = 1;
    m_IsMoving = true;
  }
  if (keystate[SDL_SCANCODE_DOWN]) {
    m_pos.y += m_PlayerMoveSpeed;
    m_animationRow = 5;
    m_IsMoving = true;
  }
  if (keystate[SDL_SCANCODE_LEFT]) {
    m_pos.x -= m_PlayerMoveSpeed;
    m_animationRow = 4;
    m_IsMoving = true;
  }
  if (keystate[SDL_SCANCODE_RIGHT]) {
    m_pos.x += m_PlayerMoveSpeed;
    m_animationRow = 0;
    m_IsMoving = true;
  }

  if (!m_IsMoving) {
    m_currentFrame = 0;
  }
}

}; // namespace Core
