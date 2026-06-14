#include <stddef.h>
#include "room.h"

#define FADE_FRAMES 20

static const Room *g_room = NULL;
static int g_fade = 0; /* 0 = not fading; positive = fading out; negative = fading in */

const Room *room_current(void) {
  return g_room;
}

void room_enter(const Room *room) {
  g_room  = room;
  g_fade  = FADE_FRAMES; /* start fade-out */
}

int room_update(void) {
  if (g_fade == 0) return 0;

  if (g_fade > 0) {
    g_fade--;
    if (g_fade == 0)
      g_fade = -FADE_FRAMES; /* reached black, start fade-in */
  } else {
    g_fade++;
  }
  return 1;
}

int room_fade_alpha(void) {
  if (g_fade == 0) return 0;
  if (g_fade > 0) {
    /* fading out: 0 → 255 */
    return (255 * (FADE_FRAMES - g_fade)) / FADE_FRAMES;
  }
  /* fading in: 255 → 0 */
  return (255 * (FADE_FRAMES + g_fade)) / FADE_FRAMES;
}

int room_is_transitioning(void) {
  return g_fade != 0;
}
