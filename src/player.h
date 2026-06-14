#ifndef PLAYER_H_
#define PLAYER_H_

#include <stdint.h>

typedef struct {
  int x, y;               /* pixel position (top-left) */
  int dir;                 /* 0=down,1=up,2=left,3=right */
  int has_sword;
  int hp;
  int max_hp;
  int iframes;            /* invincibility countdown */
} Player;

/* Place player at the given tile coords (converted to pixels). */
void player_place(Player *p, int tile_col, int tile_row);

/* Move player based on input, colliding against current room's tile map.
   Returns 1 if player stepped on a stair tile. */
int  player_update(Player *p, int dx, int dy, const uint8_t room_tiles[11][16]);

/* Take 1 damage (if not in iframes). */
void player_take_damage(Player *p);

/* Player bounding box in pixel coords (16x16 centered in 32x32 cell). */
#define PLAYER_W 16
#define PLAYER_H 20

#endif /* PLAYER_H_ */
