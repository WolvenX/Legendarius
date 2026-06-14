#include <stddef.h>
#include <string.h>
#include "room.h"

#define FADE_FRAMES 20

static Room g_room;                  /* mutable copy */
static int  g_fade = 0;              /* 0=not fading, positive=fade-out, negative=fade-in */
static int  g_initialized = 0;

Room *room_current(void) {
  return g_initialized ? &g_room : NULL;
}

void room_enter(const Room *tmpl) {
  if (tmpl)
    memcpy(&g_room, tmpl, sizeof(Room));
  g_initialized = 1;
  g_fade = FADE_FRAMES;
}

int room_update(void) {
  if (g_fade == 0) return 0;

  if (g_fade > 0) {
    g_fade--;
    if (g_fade == 0)
      g_fade = -FADE_FRAMES;
  } else {
    g_fade++;
  }
  return 1;
}

int room_fade_alpha(void) {
  if (g_fade == 0) return 0;
  if (g_fade > 0)
    return (255 * (FADE_FRAMES - g_fade)) / FADE_FRAMES;
  return (255 * (FADE_FRAMES + g_fade)) / FADE_FRAMES;
}

int room_is_transitioning(void) {
  return g_fade != 0;
}
