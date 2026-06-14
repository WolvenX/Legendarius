/* ═══════════════════════════════════════════════════════════════
 *  ROOM MAP DATA
 *  To add a new room:
 *    1. Define a const Room in maps.c (copy-paste one)
 *    2. Declare it as extern here
 *    3. Each cell is a tile index from tiles.h
 * ═══════════════════════════════════════════════════════════════ */

#ifndef MAPS_H_
#define MAPS_H_

#include "tiles.h"

extern const Room OVERWORLD;
extern const Room DUNGEON_BOSS;

#endif /* MAPS_H_ */
