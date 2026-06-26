#include "App.h"
#include <SDL3/SDL_scancode.h>

#include <random>
#include <vector>

const int frames = 65;

APP::APP(int width, int height, const char *name, Config config) {
  this->config = config;
  window = SDL_CreateWindow(name, width, height, SDL_WINDOW_RESIZABLE);
  renderer = SDL_CreateRenderer(window, nullptr);

  rows = height / config.snakeSize;
  cols = width / config.snakeSize;

  int remCol = width - cols * config.snakeSize;
  int remRow = height - rows * config.snakeSize;

  xPadding = remCol / 2;
  yPadding = remRow / 2;

  resetGame();
}

int getRandomInt(int min, int max) {
  // static ensures the generator is initialized only once for better
  // performance
  static random_device rd;
  static mt19937 gen(rd());

  uniform_int_distribution<int> dist(min, max-1);
  return dist(gen);
}

void APP::randomizeFoodPos() {
  int free[rows][cols];
  vector<Vec2> can;

  memset(free, 0, sizeof(free));
  for (auto &pos : snakeStack) {
    free[pos.y][pos.x] = 1;
  }

  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      if (free[i][j] == 0) {
        can.push_back({j, i});
      }
    }
  }

  if (can.size() == 0)
    return initiateGameOver();
  int randomPos = getRandomInt(0, can.size());

  foodPos = can[randomPos];
}

void APP::resetGame() {
  snakeStack.clear();
  paused = true;
  snakeStack.push_back({0, 0});
  randomizeFoodPos();
}

void APP::initiateGameOver() { 
  resetGame(); 
}

bool APP::checkBodyCollision(Vec2 newPos) {
  for (Vec2 &pos: snakeStack) {
    if (pos.x == newPos.x && pos.y == newPos.y) return true;
  }
  return false;
}

void APP::initateMoveMevement(int x, int y) {
  Vec2 lastPos = snakeStack.back();

  if (canGoThroughWalls) {
    // Go through walls and comeback on opposite side
    lastPos.x = (lastPos.x + x + cols) % cols;
    lastPos.y = (lastPos.y + y + rows) % rows;
  } else {
    // Gameover on wall collision
    lastPos.x += x;
    lastPos.y += y;
  }

  if ((!canGoThroughWalls && (lastPos.x < 0 || lastPos.x >= cols || lastPos.y < 0 ||
      lastPos.y >= rows)) || checkBodyCollision(lastPos)) {
    initiateGameOver();
    return;
  }

  if (lastPos.x == foodPos.x && lastPos.y == foodPos.y) {
    randomizeFoodPos();
  } else {
    snakeStack.pop_front();
  }

  snakeStack.push_back(lastPos);
}

void APP::moveSnake() {
  switch (direction) {
  case UP:
    initateMoveMevement(0, -1);
    break;
  case DOWN:
    initateMoveMevement(0, 1);
    break;
  case LEFT:
    initateMoveMevement(-1, 0);
    break;
  case RIGHT:
    initateMoveMevement(1, 0);
    break;
  default:
    break;
  }
}

void APP::changeDirection(Direction d) {
  if (direction == DOWN && d == UP) return;
  if (direction == UP && d == DOWN) return;
  if (direction == LEFT && d == RIGHT) return;
  if (direction == RIGHT && d == LEFT) return;
  direction = d;
  paused = false;
}

void APP::renderFood() {
  SDL_FRect rect = {(float)foodPos.x * config.snakeSize,
    (float)foodPos.y * config.snakeSize, (float)config.snakeSize,
    (float)config.snakeSize};
  SDL_RenderFillRect(renderer, &rect);
}

void APP::renderSnake() {
  for (Vec2& pos: snakeStack) {
    SDL_FRect rect = {(float)pos.x * config.snakeSize,
      (float)pos.y * config.snakeSize, (float)config.snakeSize,
      (float)config.snakeSize};
    SDL_RenderFillRect(renderer, &rect);
  }
}

void APP::render() {
  while (running) {
    Uint64 now = SDL_GetTicks();

    while (SDL_PollEvent(&e)) {
      if (e.type == SDL_EVENT_QUIT)
        running = false;

      if (e.type == SDL_EVENT_KEY_DOWN) {
        if (e.key.scancode == SDL_SCANCODE_CAPSLOCK) running = false;
        if (e.key.scancode == SDL_SCANCODE_LEFT || e.key.scancode == SDL_SCANCODE_A) {
          changeDirection(LEFT);
        } else if (e.key.scancode == SDL_SCANCODE_RIGHT || e.key.scancode == SDL_SCANCODE_D) {
          changeDirection(RIGHT);
        } else if (e.key.scancode == SDL_SCANCODE_UP || e.key.scancode == SDL_SCANCODE_W) {
          changeDirection(UP);
        } else if (e.key.scancode == SDL_SCANCODE_DOWN || e.key.scancode == SDL_SCANCODE_S) {
          changeDirection(DOWN);
        }
      }
    }

    SDL_SetRenderDrawColor(renderer, 20, 20, 20, 255);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 0, 200, 255, 255);

    renderSnake();
    SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
    renderFood();

    SDL_RenderPresent(renderer);

    if (!paused) {
      moveSnake();
    }

    Uint64 frameTime = SDL_GetTicks() - now;
    if (frameTime < frames)
      SDL_Delay(frames - frameTime);
  }
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();
}
