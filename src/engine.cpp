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
  initISOEngine(&_isoTileMap, tileSize);
  setISOMapSize(&_isoTileMap, 16, 16);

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

  drawIsoMouse();

  SDL_RenderPresent(renderer.get());

  SDL_Delay(10);
}

void Engine::drawIsoMouse() {
  mousePoint.x = (mouseRect.x / TILESIZE) * TILESIZE;
  mousePoint.y = (mouseRect.y / TILESIZE) * TILESIZE;

  if ((mousePoint.x / TILESIZE) % 2) {
    mousePoint.y += TILESIZE * 0.5;
  }

  tilesTexture.cliprect = tilesRects.at(0);

  processTexture.textureRender(*renderer, &tilesTexture, mousePoint.x,
                               mousePoint.y);
}

void Engine::update() { SDL_GetMouseState(&mouseRect.x, &mouseRect.y); }

void Engine::updateInput() {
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

  processTexture.textureInit(&tilesTexture, 0, 0, 0, {0, 0}, {0, 0, 0, 0},
                             SDL_FLIP_NONE);

  for (int i = 0; i < NUM_ISOMETRIC_TILES; ++i) {
    // setupRect(&tilesRects.at(i), x, y, 64, 80);
    setupRect(&tilesRects.at(i), x, y, 32, 32);
    x += 32;
  }
}

void Engine::initTexture() {
  if (processTexture.loadTexture(*renderer, &tilesTexture,
                                 "assets/spritesheet.png") == false) {
    SDL_Log("loadTexture error\n");
    exit(1);
  }
}

void Engine::initISOEngine(isoTileMap *isoTileMap, int tileSizeInPixels) {
  if (isoTileMap == nullptr) {
    SDL_Log("isoTileMap is nullptr\n");
    return;
  }

  if (tileSizeInPixels <= 0) {
    TILESIZE = 32;
  } else {
    TILESIZE = tileSizeInPixels;
  }

  isoTileMap->scrollX = 0;
  isoTileMap->scrollY = 0;
  isoTileMap->mapHeight = 0;
  isoTileMap->mapWidth = 0;
}

void Engine::setISOMapSize(isoTileMap *isoTileMap, int width, int height) {
  if (isoTileMap == nullptr) {
    SDL_Log("isoTileMap is nullptr\n");
    return;
  }

  isoTileMap->mapWidth = width;
  isoTileMap->mapHeight = height;
}

void convert2dToISO(point2D *point) {
  int tmpX = point->x - point->y;
  int tmpY = (point->x + point->y) / 2;

  point->x = tmpX;
  point->y = tmpY;
}

point2D Engine::getTileCoordinates(const point2D &point) const {
  return {static_cast<int>(point.x / TILESIZE),
          static_cast<int>(point.y / TILESIZE)};
}
} // namespace Core
