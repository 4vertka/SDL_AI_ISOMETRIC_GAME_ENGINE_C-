#include "./gameStates.hpp"
#include <imgui.h>

namespace Core {

WorldState WorldState::m_WorldState;

WorldState::WorldState() {}

WorldState *WorldState::get() { return &m_WorldState; }

void WorldState::enter(WorldMap &map, ProcessTexture &textureLoader,
                       SDL_Renderer *renderer) {

  map.load(Levels::LargeLevel);

  textureLoader.textureInit(&map.m_tilesTexture, 0, 0, 0, {0, 0}, {0, 0, 0, 0},
                            SDL_FLIP_NONE);

  textureLoader.loadTexture(*renderer, &map.m_tilesTexture,
                            "assets/spritesheet.png");

  float x = 0.0f;
  float y = 0.0f;

  for (int i = 0; i < 11; ++i) {
    map.m_tilesRects[i] = {x, y, 32.0f, 32.0f};
    x += 32.0f;
  }

  // m_texProcess.textureInit(&m_worldMap.m_tilesTexture, 0, 0, 0, {0, 0},
  //{0, 0, 0, 0}, SDL_FLIP_NONE);
  // m_texProcess.loadTexture(*m_renderer,
  // &m_worldMap.m_tilesTexture,
  //"assets/spritesheet.png");

  // float x = 0.0f;
  // float y = 0.0f;
  // for (int i = 0; i < 11; ++i) {
  //   m_worldMap.m_tilesRects[i] = {x,
  //   y, 32.0f, 32.0f}; x += 32.0f;
  // }
}

bool WorldState::exit() { return true; }

void WorldState::handleEvent(SDL_Event &event) {}

void WorldState::update(WorldMap &map) {

  const bool *keystate = SDL_GetKeyboardState(NULL);
  if (keystate[SDL_SCANCODE_W])
    map.m_cameraCartesian.y -= map.m_scrollSpeed;
  if (keystate[SDL_SCANCODE_S])
    map.m_cameraCartesian.y += map.m_scrollSpeed;
  if (keystate[SDL_SCANCODE_A])
    map.m_cameraCartesian.x -= map.m_scrollSpeed;
  if (keystate[SDL_SCANCODE_D])
    map.m_cameraCartesian.x += map.m_scrollSpeed;

  float mx, my;
  uint32_t mouseState = SDL_GetMouseState(&mx, &my);

  if (!ImGui::GetIO().WantCaptureMouse) {
    if (mouseState & SDL_BUTTON_LMASK) {
      Point2D gridPos = map.screenToGrid(mx, my);
      map.setTile((int)gridPos.x, (int)gridPos.y, 2); // Change tile to ID 2
    }
  }
}

void WorldState::render(SDL_Renderer *renderer, WorldMap &map,
                        ProcessTexture &loader) {

  map.draw(renderer, loader);

  float mx, my;
  SDL_GetMouseState(&mx, &my);
  SDL_FRect mouseRect{mx, my, 0, 0};
  map.drawCursor(renderer, loader, mouseRect);
}
}; // namespace Core
