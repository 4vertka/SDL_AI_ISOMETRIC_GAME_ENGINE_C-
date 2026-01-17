#include "engine.hpp"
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

  window.reset(w);
  renderer.reset(r);

  initTileClip();

  int tileSize = 16;
  _worldMap.initISOEngine(&_worldMap._isoTileMap, tileSize);
  _worldMap.load(Levels::LargeLevel);
  _worldMap.setISOMapSize(&_worldMap._isoTileMap,
                          Levels::LargeLevel.at(0).size(),
                          Levels::LargeLevel.size());

  initTexture();
}

Engine::~Engine() {
  renderer.reset();
  window.reset();

  SDL_Quit();
}

void Engine::draw() {
  SDL_SetRenderDrawColor(renderer.get(), 50, 50, 50, 255);
  SDL_RenderClear(renderer.get());

  // processTexture.textureRender(renderer, &tilesTexture, mouseRect.x,
  //                              mouseRect.y, &tilesRects.at(0));

  _worldMap.drawIsoMap(renderer.get());

  _worldMap.drawIsoMouse(renderer.get());

  SDL_RenderPresent(renderer.get());

  SDL_Delay(10);
}

void Engine::update() {
  SDL_GetMouseState(&_worldMap.mouseRect.x, &_worldMap.mouseRect.y);
}

void Engine::updateInput() {

  const bool *keystate = SDL_GetKeyboardState(NULL);

  float speed = _worldMap.mapScrollSpeed;

  SDL_zero(event);
  while (SDL_PollEvent(&event) == true) {
    switch (event.type) {

    case SDL_EVENT_QUIT: {
      quitLoop = true;
      break;
    }

    case SDL_EVENT_KEY_UP: {

      switch (event.key.key) {
      case SDLK_ESCAPE: {
        quitLoop = true;
        break;
      }

      default:
        break;
      }
    }

    default:
      break;
    }
  }

  if (keystate[SDL_SCANCODE_W]) {
    _worldMap._isoTileMap.scrollY -= speed;
  }
  if (keystate[SDL_SCANCODE_A]) {
    _worldMap._isoTileMap.scrollX -= speed;
  }
  if (keystate[SDL_SCANCODE_S]) {
    _worldMap._isoTileMap.scrollY += speed;
  }
  if (keystate[SDL_SCANCODE_D]) {
    _worldMap._isoTileMap.scrollX += speed;
  }

  if (_worldMap._isoTileMap.scrollX < -1000)
    _worldMap._isoTileMap.scrollX = -1000;
  if (_worldMap._isoTileMap.scrollY < -1000)
    _worldMap._isoTileMap.scrollY = -1000;
}

void Engine::setupRect(SDL_FRect *rect, float x, float y, int width,
                       int height) {
  rect->x = x;
  rect->y = y;
  rect->w = (float)width;
  rect->h = (float)height;
}

void Engine::initTileClip() {
  float x{0}, y{0};
  int i{};

  processTexture.textureInit(&_worldMap.tilesTexture, 0, 0, 0, {0, 0},
                             {0, 0, 0, 0}, SDL_FLIP_NONE);

  for (int i = 0; i < NUM_ISOMETRIC_TILES; ++i) {
    // setupRect(&tilesRects.at(i), x, y, 64, 80);
    setupRect(&_worldMap.tilesRects.at(i), x, y, 32, 32);
    x += 32;
  }
}

void Engine::initTexture() {
  if (processTexture.loadTexture(*renderer, &_worldMap.tilesTexture,
                                 "assets/spritesheet.png") == false) {
    SDL_Log("loadTexture error\n");
    exit(1);
  }
}

} // namespace Core
