#include "engine.hpp"
#include <cmath>
#include <iostream>
#include <stdexcept>

namespace Core {

Engine::Engine(std::string_view windowName) {
  if (!SDL_Init(SDL_INIT_VIDEO)) {
    throw std::runtime_error(SDL_GetError());
  }

  SDL_Window *w;
  SDL_Renderer *r;
  if (!SDL_CreateWindowAndRenderer(windowName.data(), WINDOW_WIDTH,
                                   WINDOW_HEIGHT, SDL_WINDOW_RESIZABLE, &w,
                                   &r)) {
    throw std::runtime_error(SDL_GetError());
  }

  m_window.reset(w);
  m_renderer.reset(r);

  initIMGUI();

  changeState(WorldState::get());

  // m_worldMap.load(Levels::LargeLevel);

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

Engine::~Engine() {

  ImGui_ImplSDLRenderer3_Shutdown();
  ImGui_ImplSDL3_Shutdown();
  ImGui::DestroyContext();

  m_renderer.reset();
  m_window.reset();

  SDL_Quit();
}

void Engine::update() {

  ImGui_ImplSDLRenderer3_NewFrame();
  ImGui_ImplSDL3_NewFrame();
  ImGui::NewFrame();
  ImGui::ShowDemoWindow();

  while (SDL_PollEvent(&m_event)) {

    ImGui_ImplSDL3_ProcessEvent(&m_event);

    if (m_event.type == SDL_EVENT_QUIT) {
      m_quitLoop = true;
    }

    if (m_currentState)
      m_currentState->handleEvent(m_event);
  }

  if (m_currentState)
    m_currentState->update(m_worldMap);

  /*
  const bool *keystate = SDL_GetKeyboardState(NULL);
  if (keystate[SDL_SCANCODE_W])
    m_worldMap.m_cameraCartesian.y -= m_worldMap.m_scrollSpeed;
  if (keystate[SDL_SCANCODE_S])
    m_worldMap.m_cameraCartesian.y += m_worldMap.m_scrollSpeed;
  if (keystate[SDL_SCANCODE_A])
    m_worldMap.m_cameraCartesian.x -= m_worldMap.m_scrollSpeed;
  if (keystate[SDL_SCANCODE_D])
    m_worldMap.m_cameraCartesian.x += m_worldMap.m_scrollSpeed;
  */

  // float mx, my;
  // uint32_t mouseState = SDL_GetMouseState(&mx, &my);
  // m_mousePos = {mx, my};

  // if (!ImGui::GetIO().WantCaptureMouse) {
  //   if (mouseState & SDL_BUTTON_LMASK) {
  //     Point2D gridPos = m_worldMap.screenToGrid(mx, my);
  //     m_worldMap.setTile((int)gridPos.x, (int)gridPos.y, 2);
  //   }
  // }

  ImGui::Begin("Debug tools");
  ImGui::Text("Camera pos: %.1f, %.1f", m_worldMap.m_cameraCartesian.x,
              m_worldMap.m_cameraCartesian.y);
  if (ImGui::Button("Reset Camera")) {
    m_worldMap.m_cameraCartesian = {0, 0};
  }

  ImGui::End();
}

void Engine::draw() {
  SDL_SetRenderDrawColor(m_renderer.get(), 50, 50, 50, 255);
  SDL_RenderClear(m_renderer.get());

  // m_worldMap.draw(m_renderer.get(), m_texProcess);

  // SDL_FRect mouseRect = {m_mousePos.x, m_mousePos.y, 0, 0};
  // m_worldMap.drawCursor(m_renderer.get(), m_texProcess, mouseRect);

  if (m_currentState)
    m_currentState->render(m_renderer.get(), m_worldMap, m_texProcess);

  ImGui::Render();

  ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), m_renderer.get());

  SDL_RenderPresent(m_renderer.get());
}

void Engine::initIMGUI() {
  IMGUI_CHECKVERSION();
  ImGui::CreateContext();

  ImGui_ImplSDL3_InitForSDLRenderer(m_window.get(), m_renderer.get());

  ImGui_ImplSDLRenderer3_Init(m_renderer.get());
}

void Engine::changeState(GameState *newState) {
  if (m_currentState)
    m_currentState->exit();
  m_currentState = newState;
  if (m_currentState)
    m_currentState->enter(m_worldMap, m_texProcess, m_renderer.get());
}

} // namespace Core
