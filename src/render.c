#include "render.h"
#include <stdio.h>

static SDL_Texture *g_tileset = NULL;
static int g_tex_w = 0;

static const int g_tile_flags[] = {
  [TILE_GROUND] = 0,
  [TILE_WALL]   = TILE_SOLID,
  [TILE_DFLOOR] = 0,
  [TILE_DWALL]  = TILE_SOLID,
  [TILE_STAIRS] = TILE_STAIR,
  [TILE_DOOR]   = TILE_SOLID | TILE_DOOR_F,
  [TILE_SWORD]  = 0,
  [TILE_HEART]  = 0,
};

int tile_props(int idx) {
  if (idx < 0 || idx >= (int)(sizeof(g_tile_flags)/sizeof(g_tile_flags[0])))
    return TILE_SOLID; /* unknown tiles are solid by default */
  return g_tile_flags[idx];
}

int render_init(SDL_Renderer *ren, const char *path) {
  SDL_Surface *surf = SDL_LoadBMP(path);
  if (!surf) {
    fprintf(stderr, "SDL_LoadBMP(%s): %s\n", path, SDL_GetError());
    return -1;
  }
  SDL_SetColorKey(surf, SDL_TRUE, SDL_MapRGB(surf->format, 0, 0, 0));
  g_tileset = SDL_CreateTextureFromSurface(ren, surf);
  g_tex_w = surf->w;
  SDL_FreeSurface(surf);
  if (!g_tileset) {
    fprintf(stderr, "SDL_CreateTextureFromSurface: %s\n", SDL_GetError());
    return -1;
  }
  SDL_SetTextureBlendMode(g_tileset, SDL_BLENDMODE_BLEND);
  return 0;
}

void render_room(SDL_Renderer *ren, const Room *room) {
  if (!g_tileset) return;

  SDL_Rect src = {0, 0, TILE_SIZE, TILE_SIZE};
  SDL_Rect dst = {0, 0, TILE_SIZE, TILE_SIZE};

  int cols_per_row = g_tex_w / TILE_SIZE; /* tiles per row in spritesheet */

  for (int row = 0; row < ROOM_ROWS; row++) {
    for (int col = 0; col < ROOM_COLS; col++) {
      int idx = room->tiles[row][col];
      src.x = (idx % cols_per_row) * TILE_SIZE;
      src.y = (idx / cols_per_row) * TILE_SIZE;
      dst.x = col * TILE_SIZE;
      dst.y = row * TILE_SIZE;
      SDL_RenderCopy(ren, g_tileset, &src, &dst);
    }
  }
}

void render_sprite(SDL_Renderer *ren, int tile_idx, int x, int y, int flipped) {
  if (!g_tileset) return;
  int cols_per_row = g_tex_w / TILE_SIZE;
  SDL_Rect src = {
    (tile_idx % cols_per_row) * TILE_SIZE,
    (tile_idx / cols_per_row) * TILE_SIZE,
    TILE_SIZE, TILE_SIZE
  };
  SDL_Rect dst = {x, y, TILE_SIZE, TILE_SIZE};
  SDL_RenderCopyEx(ren, g_tileset, &src, &dst, 0, NULL,
                   flipped ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE);
}

void render_destroy(void) {
  if (g_tileset) SDL_DestroyTexture(g_tileset);
}
