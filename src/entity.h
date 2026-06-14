#ifndef ENTITY_H_
#define ENTITY_H_

#include <stdint.h>
#include "data/tiles.h"

#define MAX_ENTITIES 16

typedef struct {
  int x, y;           /* pixel position (top-left) */
  int hp, max_hp;
  int speed;
  int sprite_idx;
  int ai_type;
  int dir;            /* 0 down, 1 up, 2 left, 3 right */
  int alive;
} Entity;

/* Entity pool */
extern Entity g_entities[MAX_ENTITIES];
extern int     g_entity_count;

/* Spawn enemies for a room based on its spawn list. */
void entity_spawn_room(const Room *room);

/* Update all entities. player_x/y for target-based AI. */
void entity_update_all(int player_x, int player_y);

/* Returns 1 if any living entity overlaps (px,py)-(px+w,py+h). */
int  entity_overlaps(int px, int py, int pw, int ph, Entity **hit);

/* Remove dead entities, compact the pool. */
void entity_cleanup(void);

#endif /* ENTITY_H_ */
