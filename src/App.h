#ifndef APP_H
#define APP_H

#include <iostream>
#include <SDL3/SDL.h>
#include <SDL3/SDL_render.h>
#include <deque>

using namespace std;

enum Direction { UP, DOWN, LEFT, RIGHT };

struct Vec4 {
  int a, b, c, d;
};

struct Vec2 {
  int x, y;
};

struct Config {
  int snakeSize;
  Vec4 snakeColor;
};

class APP {
public:
  SDL_Renderer *renderer;
  SDL_Window *window;
  bool running = true;
  SDL_Event e;
  Config config;
  bool paused = true;
  bool canGoThroughWalls = true;
  Vec2 foodPos;
  int rows, cols;
  int xPadding, yPadding;
  Direction direction;
  deque<Vec2> snakeStack;

  APP(int width, int height, const char *name, Config config);

  void randomizeFoodPos();

  void resetGame();

  void renderSnake();

  void renderFood();

  void initiateGameOver();

  void initateMoveMevement(int x, int y);

  bool checkBodyCollision(Vec2 newPos);

  void moveSnake();

  void changeDirection(Direction d);

  void render();
};
#endif
