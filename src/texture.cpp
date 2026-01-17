#include "texture.hpp"

namespace Core {

bool ProcessTexture::loadTexture(SDL_Renderer &renderer, textureInfo *texture,
                                 const std::string &path) {
  SDL_Surface *loadSurface = IMG_Load(path.c_str());

  if (loadSurface == nullptr) {
    SDL_Log("IMG_Load error: %s\n", SDL_GetError());
    return false;
  }

  texture->texture.reset(SDL_CreateTextureFromSurface(&renderer, loadSurface));

  if (texture->texture == nullptr) {
    SDL_Log("SDL_CreateTextureFromSurface error: %s\n", SDL_GetError());
    SDL_DestroySurface(loadSurface);
    return false;
  }

  texture->width = loadSurface->w;
  texture->height = loadSurface->h;

  SDL_DestroySurface(loadSurface);

  return true;
}

void ProcessTexture::textureInit(textureInfo *texture, int x, int y,
                                 double angle, SDL_FPoint center,
                                 SDL_FRect cliprect, SDL_FlipMode flipType) {

  texture->x = (float)x;
  texture->y = (float)y;
  texture->angle = angle;
  texture->center = center;
  texture->flipType = flipType;
  texture->cliprect = cliprect;
}

void ProcessTexture::textureRender(SDL_Renderer &renderer, textureInfo *texture,
                                   int x, int y) {

  if (texture == nullptr || texture->texture.get() == nullptr) {
    SDL_Log("textureRender, texture is nullptr");
    return;
  }

  float renderW =
      (texture->cliprect.w > 0) ? texture->cliprect.w : (float)texture->width;
  float renderH =
      (texture->cliprect.h > 0) ? texture->cliprect.h : (float)texture->height;

  SDL_FRect quad{(float)x, (float)y, renderW, renderH};

  const SDL_FRect *srcRect =
      (texture->cliprect.w > 0 && texture->cliprect.h > 0) ? &texture->cliprect
                                                           : nullptr;

  SDL_RenderTextureRotated(&renderer, texture->texture.get(), srcRect, &quad,
                           texture->angle, &texture->center, texture->flipType);
}

} // namespace Core
