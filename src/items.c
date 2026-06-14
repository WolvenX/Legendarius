#include "items.h"

void item_check_pickup(Player *p, Room *room) {
  /* player center tile */
  int cx = p->x + PLAYER_W / 2;
  int cy = p->y + PLAYER_H / 2;
  int col = cx / TILE_SIZE;
  int row = cy / TILE_SIZE;
  if (col < 0 || col >= ROOM_COLS || row < 0 || row >= ROOM_ROWS) return;

  int tile = room->tiles[row][col];
  if (tile == TILE_SWORD && !p->has_sword) {
    p->has_sword = 1;
    room->tiles[row][col] = room->is_dungeon ? TILE_DFLOOR : TILE_GROUND;
  }
  else if (tile == TILE_HEART && p->hp < p->max_hp) {
    p->hp++;
    room->tiles[row][col] = room->is_dungeon ? TILE_DFLOOR : TILE_GROUND;
  }
}
