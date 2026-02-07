
#include <SDL3/SDL.h>

int main() {
  SDL_Init(SDL_INIT_VIDEO);

  SDL_Window *window =
      SDL_CreateWindow("SDL3 Input + 60 FPS", 800, 600, SDL_WINDOW_RESIZABLE);

  SDL_Renderer *renderer = SDL_CreateRenderer(window, nullptr);

  bool running = true;
  SDL_Event e;

  SDL_FRect rect = {350, 250, 100, 100};
  const float speed = 300.0f; // pixels per second

  Uint64 last = SDL_GetTicks();

  while (running) {
    Uint64 now = SDL_GetTicks();
    float delta = (now - last) / 1000.0f;
    last = now;

    while (SDL_PollEvent(&e)) {
      if (e.type == SDL_EVENT_QUIT)
        running = false;

      if (e.type == SDL_EVENT_KEY_DOWN) {
        if (e.key.scancode == SDL_SCANCODE_S)
          SDL_Log("S key pressed");
      }
    }

    const bool *keys = SDL_GetKeyboardState(nullptr);

    if (keys[SDL_SCANCODE_LEFT])
      rect.x -= speed * delta;
    if (keys[SDL_SCANCODE_RIGHT])
      rect.x += speed * delta;
    if (keys[SDL_SCANCODE_UP])
      rect.y -= speed * delta;
    if (keys[SDL_SCANCODE_DOWN])
      rect.y += speed * delta;

    SDL_SetRenderDrawColor(renderer, 20, 20, 20, 255);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 0, 200, 255, 255);
    SDL_RenderFillRect(renderer, &rect);

    SDL_RenderPresent(renderer);

    // 60 FPS cap
    Uint64 frameTime = SDL_GetTicks() - now;
    if (frameTime < 16)
      SDL_Delay(16 - frameTime);
  }

  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();
  return 0;
}
