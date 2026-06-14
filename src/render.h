#ifndef RENDER_H_
#define RENDER_H_

#include <SDL2/SDL.h>
#include "data/tiles.h"

/* Load tileset.bmp and create texture. Returns 0 on success. */
int  render_init(SDL_Renderer *ren, const char *path);

/* Draw a room's tile grid at (0,0). */
void render_room(SDL_Renderer *ren, const Room *room);

/* Draw a sprite (tile index) at pixel position (x,y). */
void render_sprite(SDL_Renderer *ren, int tile_idx, int x, int y, int flipped);

/* Get tile property flags for a tile index. */
int  tile_props(int idx);

void render_destroy(void);

#endif /* RENDER_H_ */
