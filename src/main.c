#include <SDL2/SDL.h>
#include <stdio.h>
#include "render.h"
#include "room.h"
#include "data/maps.h"
#include "input.h"
#include "player.h"
#include "entity.h"
#include "items.h"
#include "combat.h"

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

  int boss_heart_dropped = 0;
  room_enter(&OVERWORLD);
  entity_spawn_room(&OVERWORLD);

  Player player;
  player_place(&player, 7, 5);

  int running = 1;
  SDL_Event e;
  InputState input = {0};
  while (running) {
    while (SDL_PollEvent(&e)) {
      if (e.type == SDL_QUIT) running = 0;
      if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_ESCAPE) running = 0;
    }

    room_update();

    if (!room_is_transitioning()) {
      input_poll(&input);

      Room *r = room_current();

      /* player movement */
      int dx = input.right - input.left;
      int dy = input.down - input.up;
      if (r && player_update(&player, dx, dy, r->tiles)) {
        if (r->is_dungeon) {
          room_enter(&OVERWORLD);
          entity_spawn_room(&OVERWORLD);
        } else {
          boss_heart_dropped = 0;
          room_enter(&DUNGEON_BOSS);
          entity_spawn_room(&DUNGEON_BOSS);
        }
        player_place(&player, 7, 5);
        r = room_current();
      }

      /* item pickups */
      if (r) item_check_pickup(&player, r);

      /* sword swing */
      if (player.has_sword && input.b)
        combat_swing_start(&player);
      combat_swing_update();

      /* update entities */
      entity_update_all(player.x, player.y);

      /* contact damage */
      Entity *hit = NULL;
      if (entity_overlaps(player.x, player.y, PLAYER_W, PLAYER_H, &hit))
        player_take_damage(&player);

      entity_cleanup();

      /* boss death → drop heart */
      if (r && r->is_dungeon && !boss_heart_dropped) {
        int boss_alive = 0;
        for (int i = 0; i < g_entity_count; i++)
          if (g_entities[i].alive && g_entities[i].sprite_idx == SPRITE_BOSS)
            boss_alive = 1;
        if (!boss_alive) {
          r->tiles[5][7] = TILE_HEART;
          boss_heart_dropped = 1;
        }
      }
    }

    SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
    SDL_RenderClear(ren);

    if (room_current())
      render_room(ren, room_current());

    /* draw entities */
    for (int i = 0; i < g_entity_count; i++) {
      Entity *e = &g_entities[i];
      if (!e->alive) continue;
      render_sprite(ren, e->sprite_idx, e->x, e->y, e->dir == 2);
    }

    /* sword swing arc */
    if (player.has_sword)
      combat_swing_render(ren);

    /* draw player (blink during iframes) */
    if (player.iframes == 0 || (player.iframes / 4) % 2 == 0) {
      int sprite = player.has_sword ? SPRITE_HERO_SWORD : SPRITE_HERO;
      render_sprite(ren, sprite, player.x, player.y, player.dir == 3);
    }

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
