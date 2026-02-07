#include <SDL3/SDL.h>
#include "src/App.h"

int main() {
  SDL_Init(SDL_INIT_VIDEO);

  Config config({20, Vec4({2, 2, 2, 2})});
  APP app(500, 400, "Snake", config); 

  app.render();

  return 0;
}
