#pragma once

#include "./mapData.hpp"
#include "./texture.hpp"
#include "./worldMap.hpp"
#include <SDL3/SDL.h>

namespace Core {

class GameState {
public:
  virtual void enter(WorldMap &map, ProcessTexture &textureLoader,
                     SDL_Renderer *renderer) = 0;
  virtual bool exit() = 0;

  virtual void handleEvent(SDL_Event &e) = 0;
  virtual void update(WorldMap &map) = 0;
  virtual void render(SDL_Renderer *renderer, WorldMap &map,
                      ProcessTexture &loader) = 0;

  virtual ~GameState() = default;

private:
};

class IntroState : public GameState {
public:
  static IntroState *get();

  void enter(WorldMap &map, ProcessTexture &textureLoader,
             SDL_Renderer *renderer) override;
  bool exit() override;

  void handleEvent(SDL_Event &e) override;
  void update(WorldMap &map) override;
  void render(SDL_Renderer *renderer, WorldMap &map,
              ProcessTexture &loader) override;

private:
  static IntroState m_IntroState;
  IntroState();

  ProcessTexture m_BackgroundTexture;

  ProcessTexture m_MessageTexture;
};

class WorldState : public GameState {
public:
  static WorldState *get();

  void enter(WorldMap &map, ProcessTexture &textureLoader,
             SDL_Renderer *renderer) override;
  bool exit() override;

  void handleEvent(SDL_Event &event) override;
  void update(WorldMap &map) override;
  void render(SDL_Renderer *renderer, WorldMap &map,
              ProcessTexture &loader) override;

private:
  static WorldState m_WorldState;

  WorldState();
};

}; // namespace Core
