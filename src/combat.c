#include "combat.h"
#include "render.h"

#define SWING_FRAMES 10

SwordSwing g_sword = {0};

static void calc_arc(int px, int py, int dir, int *ax, int *ay, int *hx, int *hy, int *hw, int *hh) {
  switch (dir) {
    case 0: /* down */
      *ax = px - 4; *ay = py + PLAYER_H;
      *hx = px - 8; *hy = py + PLAYER_H; *hw = PLAYER_W + 16; *hh = TILE_SIZE / 2;
      break;
    case 1: /* up */
      *ax = px - 4; *ay = py - TILE_SIZE + 4;
      *hx = px - 8; *hy = py - TILE_SIZE / 2; *hw = PLAYER_W + 16; *hh = TILE_SIZE / 2;
      break;
    case 2: /* left */
      *ax = px - TILE_SIZE + 4; *ay = py - 8;
      *hx = px - TILE_SIZE / 2; *hy = py - 8; *hw = TILE_SIZE / 2; *hh = PLAYER_H + 16;
      break;
    case 3: /* right */
      *ax = px + PLAYER_W - 4; *ay = py - 8;
      *hx = px + PLAYER_W - 8; *hy = py - 8; *hw = TILE_SIZE / 2; *hh = PLAYER_H + 16;
      break;
  }
}

void combat_swing_start(const Player *p) {
  if (g_sword.active) return;
  g_sword.active = 1;
  g_sword.timer  = SWING_FRAMES;
  g_sword.dir    = p->dir;
  calc_arc(p->x, p->y, p->dir,
           &g_sword.arc_x, &g_sword.arc_y,
           &g_sword.hit_x, &g_sword.hit_y, &g_sword.hit_w, &g_sword.hit_h);
}

void combat_swing_update(void) {
  if (!g_sword.active) return;
  g_sword.timer--;
  if (g_sword.timer <= 0) {
    g_sword.active = 0;
    return;
  }

  /* check hits against all alive entities */
  for (int i = 0; i < g_entity_count; i++) {
    Entity *e = &g_entities[i];
    if (!e->alive) continue;
    /* simple AABB overlap between arc hitbox and entity */
    if (g_sword.hit_x < e->x + 24 && g_sword.hit_x + g_sword.hit_w > e->x &&
        g_sword.hit_y < e->y + 24 && g_sword.hit_y + g_sword.hit_h > e->y) {
      e->hp--;
      if (e->hp <= 0) e->alive = 0;
    }
  }
}

void combat_swing_render(SDL_Renderer *ren) {
  if (!g_sword.active) return;
  render_sprite(ren, SPRITE_SWORD_ARC, g_sword.arc_x, g_sword.arc_y, g_sword.dir == 2);
}
