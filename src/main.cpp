#include "engine.hpp"

int main() {
  try {
    Core::Engine engine{"Main window"};

    while (engine.isRunning()) {
      engine.update();
      // engine.updateInput();
      engine.draw();
    }
  } catch (const std::exception &e) {
    SDL_Log("Fatal error: %s\n", e.what());
    return -1;
  }
}
