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

  auto bigLevel = map.generateBigMap(100, 100);
  map.load(bigLevel);

  // float x = 0.0f;
  // float y = 0.0f;
  //
  // for (int i = 0; i < 11; ++i) {
  //  map.m_tilesRects[i] = {x, y, 32.0f, 32.0f};
  //  x += 32.0f;
  //}

  for (int row = 0; row < 10; ++row) {
    for (int col = 0; col < 12; ++col) {
      int index = (row * 12) + col;
      if (index < map.m_tilesRects.size()) {
        map.m_tilesRects[index] = {(float)(col * 32), (float)(row * 32), 32.0f,
                                   32.0f};
      }
    }
  }

  m_Player.initPlayer(renderer);
}

bool WorldState::exit() { return true; }

void WorldState::handleEvent(SDL_Event &event, WorldMap &map) {
  if (event.type == SDL_EVENT_WINDOW_RESIZED) {
    int newW = event.window.data1;
    int newH = event.window.data2;

    map.updateCenter(newW, newH);
  }
}

void WorldState::update(WorldMap &map, float deltaTime) {

  Point2D isoCam = map.m_cameraCartesian;
  map.projectToIso(isoCam);

  const bool *keystate = SDL_GetKeyboardState(NULL);
  if (keystate[SDL_SCANCODE_W])
    map.m_cameraCartesian.y += map.m_scrollSpeed;
  if (keystate[SDL_SCANCODE_S])
    map.m_cameraCartesian.y -= map.m_scrollSpeed;
  if (keystate[SDL_SCANCODE_A])
    map.m_cameraCartesian.x += map.m_scrollSpeed;
  if (keystate[SDL_SCANCODE_D])
    map.m_cameraCartesian.x -= map.m_scrollSpeed;

  m_Player.handleInput(keystate);
  m_Player.updateAnimation(deltaTime);

  float mx, my;
  uint32_t mouseState = SDL_GetMouseState(&mx, &my);

  if (!ImGui::GetIO().WantCaptureMouse) {
    if (mouseState & SDL_BUTTON_LMASK) {
      Point2D gridPos = map.screenToGrid(mx, my);
      map.setTile((int)gridPos.x, (int)gridPos.y, 2);
    }
  }
}

void WorldState::render(SDL_Renderer *renderer, WorldMap &map,
                        ProcessTexture &loader, int screenW, int screenH) {

  map.draw(renderer, loader, screenW, screenH);

  m_Player.render(renderer, map);

  float mx, my;
  SDL_GetMouseState(&mx, &my);
  SDL_FRect mouseRect{mx, my, 0, 0};
  map.drawCursor(renderer, loader, mouseRect);
}

// Manu state

MenuState MenuState::m_MenuState;

MenuState::MenuState() {}

MenuState *MenuState::get() { return &m_MenuState; }

void MenuState::enter(WorldMap &map, ProcessTexture &textureLoader,
                      SDL_Renderer *renderer) {

  if (!m_backgroundTexture.loadTexture(*renderer, &m_backgroundTextureInfo,
                                       "assets/isotiles.png")) {
    SDL_Log("failed to laod textures");
  }
}

bool MenuState::exit() { return true; }

void MenuState::handleEvent(SDL_Event &e, WorldMap &map) {}

void MenuState::update(WorldMap &map, float deltaTime) {
  ImGui::Begin("Main Menu", nullptr, ImGuiWindowFlags_AlwaysAutoResize);
  ImGui::Text("Welcome to the Isometric Engine");

  ImGui::End();
}

void MenuState::render(SDL_Renderer *renderer, WorldMap &map,
                       ProcessTexture &loader, int screenW, int screenH) {

  m_backgroundTexture.textureRender(*renderer, &m_backgroundTextureInfo, 0, 0);
}

}; // namespace Core
