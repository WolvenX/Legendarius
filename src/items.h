#ifndef ITEMS_H_
#define ITEMS_H_

#include "data/tiles.h"
#include "player.h"

/* Check if the player is standing on an item tile.
   If yes, apply the item effect and clear the tile from the room.
   Call this every frame. */
void item_check_pickup(Player *p, Room *room);

#endif /* ITEMS_H_ */
