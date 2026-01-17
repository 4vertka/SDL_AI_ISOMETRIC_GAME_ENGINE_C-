#include "engine.hpp"
#include <cmath>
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

  // processTexture.textureRender(*renderer, &_worldMap.tilesTexture,
  //                              _worldMap.mouseRect.x, _worldMap.mouseRect.y);

  drawIsoMap();

  _worldMap.drawIsoMouse(renderer.get());

  SDL_RenderPresent(renderer.get());

  SDL_Delay(10);
}

void Engine::update() {
  uint32_t mouseState =
      SDL_GetMouseState(&_worldMap.mouseRect.x, &_worldMap.mouseRect.y);

  if (mouseState & SDL_BUTTON_LMASK) {
    getMouseTileClick(_worldMap.mouseRect.x, _worldMap.mouseRect.y, 2);
  }
}

void Engine::updateInput() {

  const bool *keystate = SDL_GetKeyboardState(NULL);
  float speed = _worldMap.mapScrollSpeed;

  while (SDL_PollEvent(&event)) {
    if (event.type == SDL_EVENT_QUIT)
      quitLoop = true;

    if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
      if (event.button.button == SDL_BUTTON_LEFT) {
        getMouseTileClick(event.button.x, event.button.y, 2);
      }
    }
  }

  if (keystate[SDL_SCANCODE_W])
    _worldMap._isoTileMap.scrollY -= speed;
  if (keystate[SDL_SCANCODE_S])
    _worldMap._isoTileMap.scrollY += speed;
  if (keystate[SDL_SCANCODE_A])
    _worldMap._isoTileMap.scrollX -= speed;
  if (keystate[SDL_SCANCODE_D])
    _worldMap._isoTileMap.scrollX += speed;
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

void Engine::drawIsoMap() {
  int tile{};

  point2D point;
  int centerX{16 * 30};
  int centerY{16 * 5};

  for (int i = 0; i < _worldMap._isoTileMap.mapHeight; ++i) {
    for (int j = 0; j < _worldMap._isoTileMap.mapWidth; ++j) {

      point.x = (j * _worldMap.TILESIZE) + _worldMap._isoTileMap.scrollX;
      point.y = (i * _worldMap.TILESIZE) + _worldMap._isoTileMap.scrollY;

      tile = _worldMap._grid.at(i).at(j);

      _worldMap.tilesTexture.cliprect = _worldMap.tilesRects.at(tile);

      _worldMap.convert2dToISO(&point);

      processTexture.textureRender(*renderer, &_worldMap.tilesTexture,
                                   point.x + centerX - 16,
                                   point.y + centerY - 16);
    }
  }
}

void Engine::getMouseTileClick(float mouseX, float mouseY, int newTileID) {
  const int centerX{16 * 30};
  const int centerY{16 * 5};

  float relX = mouseX - centerX;
  float relY = mouseY - centerY;

  float worldX = (relX / 2.0f + relY);
  float worldY = (relY - relX / 2.0f);

  int tileX = static_cast<int>(std::floor(
      (worldX - _worldMap._isoTileMap.scrollX) / _worldMap.TILESIZE));
  int tileY = static_cast<int>(std::floor(
      (worldY - _worldMap._isoTileMap.scrollY) / _worldMap.TILESIZE));

  _worldMap.setTile(tileX, tileY, newTileID);
}

} // namespace Core
