#include <SDL2/SDL.h>
#include <stdio.h>
#include "render.h"

#define WINDOW_SCALE 2

int main(void) {
  if (SDL_Init(SDL_INIT_VIDEO) < 0) {
    fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
    return 1;
  }

  SDL_Window *win = SDL_CreateWindow(
    "Legendarius",
    SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
    SCREEN_W * WINDOW_SCALE, SCREEN_H * WINDOW_SCALE,
    SDL_WINDOW_SHOWN
  );
  if (!win) { fprintf(stderr, "SDL_CreateWindow: %s\n", SDL_GetError()); SDL_Quit(); return 1; }

  SDL_Renderer *ren = SDL_CreateRenderer(
    win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
  );
  if (!ren) { fprintf(stderr, "SDL_CreateRenderer: %s\n", SDL_GetError()); SDL_DestroyWindow(win); SDL_Quit(); return 1; }

  SDL_RenderSetScale(ren, WINDOW_SCALE, WINDOW_SCALE);

  if (render_init(ren, "assets/tileset.bmp") < 0) {
    SDL_DestroyRenderer(ren); SDL_DestroyWindow(win); SDL_Quit(); return 1;
  }

  /* ── test room: ground with surrounding walls ── */
  Room test_room = {0};
  for (int r = 0; r < ROOM_ROWS; r++)
    for (int c = 0; c < ROOM_COLS; c++)
      test_room.tiles[r][c] = TILE_GROUND;
  for (int c = 0; c < ROOM_COLS; c++) {
    test_room.tiles[0][c] = TILE_WALL;
    test_room.tiles[ROOM_ROWS-1][c] = TILE_WALL;
  }
  for (int r = 0; r < ROOM_ROWS; r++) {
    test_room.tiles[r][0] = TILE_WALL;
    test_room.tiles[r][ROOM_COLS-1] = TILE_WALL;
  }
  /* stairs in center */
  test_room.tiles[5][7] = TILE_STAIRS;

  int running = 1;
  SDL_Event e;
  while (running) {
    while (SDL_PollEvent(&e)) {
      if (e.type == SDL_QUIT) running = 0;
      if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_ESCAPE) running = 0;
    }

    SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
    SDL_RenderClear(ren);
    render_room(ren, &test_room);
    SDL_RenderPresent(ren);
    SDL_Delay(16);
  }

  render_destroy();
  SDL_DestroyRenderer(ren);
  SDL_DestroyWindow(win);
  SDL_Quit();
  return 0;
}
