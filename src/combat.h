#ifndef COMBAT_H_
#define COMBAT_H_

#include <SDL2/SDL.h>
#include "player.h"
#include "entity.h"

typedef struct {
  int active;       /* 1 while the swing arc is out */
  int timer;        /* countdown frames */
  int arc_x, arc_y; /* pixel position of the arc sprite */
  int hit_x, hit_y, hit_w, hit_h; /* arc hitbox */
  int dir;          /* direction of swing */
} SwordSwing;

extern SwordSwing g_sword;

/* Start a sword swing in front of the player. */
void combat_swing_start(const Player *p);

/* Update active swing: move timer, check hits against entities. */
void combat_swing_update(void);

/* Render the swing arc sprite. Call after entity rendering. */
void combat_swing_render(SDL_Renderer *ren);

#endif /* COMBAT_H_ */
