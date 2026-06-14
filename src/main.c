#include <SDL2/SDL.h>
#include <stdio.h>
#include "render.h"
#include "room.h"
#include "data/maps.h"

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

  room_enter(&OVERWORLD);

  int running = 1;
  SDL_Event e;
  while (running) {
    while (SDL_PollEvent(&e)) {
      if (e.type == SDL_QUIT) running = 0;
      if (e.type == SDL_KEYDOWN) {
        if (e.key.keysym.sym == SDLK_ESCAPE) running = 0;
        if (e.key.keysym.sym == SDLK_1) room_enter(&OVERWORLD);
        if (e.key.keysym.sym == SDLK_2) room_enter(&DUNGEON_BOSS);
      }
    }

    room_update();

    SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
    SDL_RenderClear(ren);

    if (room_current())
      render_room(ren, room_current());

    /* fade overlay */
    int alpha = room_fade_alpha();
    if (alpha > 0) {
      SDL_SetRenderDrawColor(ren, 0, 0, 0, (uint8_t)alpha);
      SDL_Rect full = {0, 0, SCREEN_W, SCREEN_H};
      SDL_RenderFillRect(ren, &full);
    }

    SDL_RenderPresent(ren);
    SDL_Delay(16);
  }

  render_destroy();
  SDL_DestroyRenderer(ren);
  SDL_DestroyWindow(win);
  SDL_Quit();
  return 0;
}
