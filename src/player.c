#include "player.h"
#include "render.h" /* tile_props, TILE_SIZE, TILE_STAIR */

#define SPEED 2

void player_place(Player *p, int tile_col, int tile_row) {
  p->x = tile_col * TILE_SIZE + (TILE_SIZE - PLAYER_W) / 2;
  p->y = tile_row * TILE_SIZE + (TILE_SIZE - PLAYER_H) / 2;
  p->dir = 0;
  p->has_sword = 0;
  p->hp = 3;
  p->max_hp = 3;
  p->iframes = 0;
}

static int tile_at(const uint8_t tiles[ROOM_ROWS][ROOM_COLS], int px, int py) {
  int col = px / TILE_SIZE;
  int row = py / TILE_SIZE;
  if (col < 0 || col >= ROOM_COLS || row < 0 || row >= ROOM_ROWS) return -1;
  return tiles[row][col];
}

static int is_solid(const uint8_t tiles[ROOM_ROWS][ROOM_COLS], int px, int py, int w, int h) {
  /* check all four corners */
  int corners[4][2] = {
    {px, py}, {px + w - 1, py},
    {px, py + h - 1}, {px + w - 1, py + h - 1}
  };
  for (int i = 0; i < 4; i++) {
    int ti = tile_at(tiles, corners[i][0], corners[i][1]);
    if (ti < 0) return 1;
    if (tile_props(ti) & TILE_SOLID) return 1;
  }
  return 0;
}

int player_update(Player *p, int dx, int dy, const uint8_t tiles[ROOM_ROWS][ROOM_COLS]) {
  if (dx != 0 || dy != 0) {
    if (dy < 0) p->dir = 1;       /* up */
    else if (dy > 0) p->dir = 0;  /* down */
    if (dx < 0) p->dir = 2;       /* left */
    else if (dx > 0) p->dir = 3;  /* right */
  }

  /* try X movement */
  if (dx != 0) {
    int nx = p->x + dx * SPEED;
    if (!is_solid(tiles, nx, p->y, PLAYER_W, PLAYER_H))
      p->x = nx;
  }

  /* try Y movement */
  if (dy != 0) {
    int ny = p->y + dy * SPEED;
    if (!is_solid(tiles, p->x, ny, PLAYER_W, PLAYER_H))
      p->y = ny;
  }

  /* count down iframes */
  if (p->iframes > 0) p->iframes--;

  /* check stairs */
  int cx = p->x + PLAYER_W / 2;
  int cy = p->y + PLAYER_H / 2;
  int ti = tile_at(tiles, cx, cy);
  if (ti >= 0 && (tile_props(ti) & TILE_STAIR)) return 1;

  return 0;
}

void player_take_damage(Player *p) {
  if (p->iframes > 0) return;
  p->hp--;
  if (p->hp < 0) p->hp = 0;
  p->iframes = 45; /* ~0.75s at 60fps */
}
