#pragma once

#include "./mapData.hpp"
#include "./player.hpp"
#include "./texture.hpp"
#include "./worldMap.hpp"
#include <SDL3/SDL.h>

namespace Core {

class GameState {
public:
  virtual void enter(WorldMap &map, ProcessTexture &textureLoader,
                     SDL_Renderer *renderer) = 0;
  virtual bool exit() = 0;

  virtual void handleEvent(SDL_Event &e, WorldMap &map) = 0;
  virtual void update(WorldMap &map, float deltaTime) = 0;
  virtual void render(SDL_Renderer *renderer, WorldMap &map,
                      ProcessTexture &loader, int screenW, int screenH) = 0;

  virtual ~GameState() = default;

private:
};

class MenuState : public GameState {
public:
  static MenuState *get();

  void enter(WorldMap &map, ProcessTexture &textureLoader,
             SDL_Renderer *renderer) override;
  bool exit() override;

  void handleEvent(SDL_Event &e, WorldMap &map) override;
  void update(WorldMap &map, float deltaTime) override;
  void render(SDL_Renderer *renderer, WorldMap &map, ProcessTexture &loader,
              int screenW, int screenH) override;

private:
  static MenuState m_MenuState;
  MenuState();

  textureInfo m_backgroundTextureInfo{};
  ProcessTexture m_backgroundTexture{};
};

class WorldState : public GameState {
public:
  static WorldState *get();

  void enter(WorldMap &map, ProcessTexture &textureLoader,
             SDL_Renderer *renderer) override;
  bool exit() override;

  void handleEvent(SDL_Event &event, WorldMap &map) override;
  void update(WorldMap &map, float deltaTime) override;
  void render(SDL_Renderer *renderer, WorldMap &map, ProcessTexture &loader,
              int screenW, int screenH) override;

private:
  static WorldState m_WorldState;

  WorldState();
  PlayerClass m_Player;
};

}; // namespace Core
