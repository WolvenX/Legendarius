/* ═══════════════════════════════════════════════════════════════
 *  TILE DEFINITIONS
 *  To add a new tile type:
 *    1. Add a TILE_ name below
 *    2. Draw it in tools/gen_tileset.c
 *    3. If it needs a special collision property, add a flag
 *       in tile_flags[] in render.c
 * ═══════════════════════════════════════════════════════════════ */

#ifndef TILES_H_
#define TILES_H_

#include <stdint.h>

#define TILE_SIZE   32
#define ROOM_COLS   16
#define ROOM_ROWS   11
#define SCREEN_W    (ROOM_COLS * TILE_SIZE)  /* 512 */
#define SCREEN_H    (ROOM_ROWS * TILE_SIZE)  /* 352 */

/* Tile indices into tileset.bmp (8-column grid) */
enum {
  TILE_GROUND  = 0,
  TILE_WALL    = 1,
  TILE_DFLOOR  = 2,   /* dungeon floor */
  TILE_DWALL   = 3,   /* dungeon wall */
  TILE_STAIRS  = 4,
  TILE_DOOR    = 5,
  /* row 1 */
  TILE_SWORD   = 8,
  TILE_HEART   = 9,
  /* row 2 — sprites */
  SPRITE_HERO       = 16,
  SPRITE_HERO_SWORD = 17,
  SPRITE_MOBLIN     = 18,
  SPRITE_BOSS       = 19,
  SPRITE_SWORD_ARC  = 20,
};

/* Entity / enemy types */
enum {
  ENT_MOBLIN = 0,
  ENT_BOSS,
};

/* Tile property flags */
enum {
  TILE_SOLID  = 1 << 0,
  TILE_STAIR  = 1 << 1,
  TILE_DOOR_F = 1 << 2,
};

#define MAX_SPAWNS 8

/* A room is a grid of tile indices + metadata */
typedef struct {
  uint8_t tiles[ROOM_ROWS][ROOM_COLS];  /* tile index per cell */
  int     is_dungeon;                    /* 0 = overworld, 1 = dungeon */
  int     spawn_count;                   /* number of entity spawns */
  struct { int col, row, type; } spawns[MAX_SPAWNS];
} Room;

#endif /* TILES_H_ */
