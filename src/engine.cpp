#include "engine.hpp"
#include <cmath>
#include <iostream>
#include <stdexcept>

namespace Core {

Engine::Engine(std::string_view windowName) {
  if (!SDL_Init(SDL_INIT_VIDEO)) {
    throw std::runtime_error(SDL_GetError());
  }

  m_lastTime = SDL_GetTicks();

  SDL_Window *w;
  SDL_Renderer *r;
  if (!SDL_CreateWindowAndRenderer(windowName.data(), m_windowWidth,
                                   m_windowHeight, SDL_WINDOW_RESIZABLE, &w,
                                   &r)) {
    throw std::runtime_error(SDL_GetError());
  }

  SDL_SetRenderVSync(r, 1);

  m_window.reset(w);
  m_renderer.reset(r);

  initIMGUI();

  changeState(WorldState::get());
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

  uint64_t currentTime = SDL_GetTicks();
  float deltaTime = static_cast<float>(currentTime - m_lastTime) / 1000.0f;

  if (deltaTime <= 0.0f)
    return;

  m_lastTime = currentTime;

  if (deltaTime > 0.1f)
    deltaTime = 0.1f;

  ImGui_ImplSDLRenderer3_NewFrame();
  ImGui_ImplSDL3_NewFrame();
  ImGui::NewFrame();

  while (SDL_PollEvent(&m_event)) {

    ImGui_ImplSDL3_ProcessEvent(&m_event);

    if (m_event.type == SDL_EVENT_QUIT) {
      m_quitLoop = true;
    }

    if (m_event.type == SDL_EVENT_WINDOW_RESIZED) {
      updateWindowSize(m_event.window.data1, m_event.window.data2);
    }

    if (m_currentState)
      m_currentState->handleEvent(m_event, m_worldMap);
  }

  if (m_currentState)
    m_currentState->update(m_worldMap, deltaTime);

  ImGui::Begin("Debug tools");
  ImGui::Text("Camera pos: %.1f, %.1f", m_worldMap.m_cameraCartesian.x,
              m_worldMap.m_cameraCartesian.y);
  ImGui::Text("FPS: %.1f", 1.0f / deltaTime);

  if (ImGui::Button("Reset Camera")) {
    m_worldMap.m_cameraCartesian = {0, 0};
  }
  if (ImGui::Button("Menu state", ImVec2(200, 50))) {
    changeState(MenuState::get());
  }
  if (ImGui::Button("Game State", ImVec2(200, 50))) {
    changeState(WorldState::get());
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
    m_currentState->render(m_renderer.get(), m_worldMap, m_texProcess,
                           m_windowWidth, m_windowHeight);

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

void Engine::updateWindowSize(int w, int h) {
  m_windowWidth = w;
  m_windowHeight = h;
}

} // namespace Core
