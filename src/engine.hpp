#pragma once

#include "./gameStates.hpp"
#include "texture.hpp"
#include "worldMap.hpp"
#include <SDL3/SDL.h>
#include <SDL3/SDL_gpu.h>
#include <SDL3_image/SDL_image.h>
#include <array>
#include <imgui.h>
#include <memory>
#include <string>

#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlrenderer3.h>

namespace Core {

class Engine {
public:
  Engine(std::string_view windowName);
  ~Engine();

  void update();
  void draw();

  void initIMGUI();

  void changeState(GameState *newState);

  bool isRunning() const { return !m_quitLoop; }

  int m_windowWidth{1920};
  int m_windowHeight{1080};
  void updateWindowSize(int w, int h);

private:
  std::unique_ptr<SDL_Window, decltype(&SDL_DestroyWindow)> m_window{
      nullptr, SDL_DestroyWindow};

  std::unique_ptr<SDL_Renderer, decltype(&SDL_DestroyRenderer)> m_renderer{
      nullptr, SDL_DestroyRenderer};

  SDL_Event m_event;
  bool m_quitLoop{false};

  WorldMap m_worldMap;

  ProcessTexture m_texProcess;

  Point2D m_mousePos{0, 0};

  GameState *m_currentState{nullptr};

  uint64_t m_lastTime{0};
};
} // namespace Core
