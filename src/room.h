#ifndef ROOM_H_
#define ROOM_H_

#include "data/tiles.h"

/* Get current room */
const Room *room_current(void);

/* Switch rooms with fade transition. */
void room_enter(const Room *room);

/* Call each frame; returns 1 while fading. */
int  room_update(void);

/* Returns alpha (0-255) for fade overlay. 0 = fully visible. */
int  room_fade_alpha(void);

/* True if a fade is in progress. */
int  room_is_transitioning(void);

#endif /* ROOM_H_ */
