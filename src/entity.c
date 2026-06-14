#include "entity.h"
#include "data/enemies.h"

Entity g_entities[MAX_ENTITIES];
int    g_entity_count = 0;

void entity_spawn_room(const Room *room) {
  g_entity_count = 0;
  for (int i = 0; i < room->spawn_count && g_entity_count < MAX_ENTITIES; i++) {
    int t = room->spawns[i].type;
    if (t < 0 || t >= ENEMY_TYPE_COUNT) continue;
    const EnemyDef *def = &enemy_stats[t];
    Entity *e = &g_entities[g_entity_count++];
    e->x = room->spawns[i].col * TILE_SIZE + 4;
    e->y = room->spawns[i].row * TILE_SIZE + 4;
    e->hp = def->hp;
    e->max_hp = def->hp;
    e->speed = def->speed;
    e->sprite_idx = def->sprite_idx;
    e->ai_type = def->ai_type;
    e->dir = 3; /* face left initially */
    e->alive = 1;
  }
}

static void ai_patrol_h(Entity *e) {
  /* walk left/right, reverse at screen edges or after a timer */
  if (e->x < 8 || e->x > SCREEN_W - 40) {
    e->dir = (e->dir == 3) ? 2 : 3; /* flip */
  }
  e->x += (e->dir == 3) ? e->speed : -e->speed;
}

static void ai_boss(Entity *e, int player_x, int player_y) {
  /* charge toward player */
  int dx = player_x - e->x;
  int dy = player_y - e->y;
  if (dx < 0) e->dir = 2; else e->dir = 3;
  /* move mostly horizontally, some vertical */
  if (dx > 0) e->x += e->speed; else if (dx < 0) e->x -= e->speed;
  if (dy > 0) e->y += e->speed/2; else if (dy < 0) e->y -= e->speed/2;
}

void entity_update_all(int player_x, int player_y) {
  for (int i = 0; i < g_entity_count; i++) {
    Entity *e = &g_entities[i];
    if (!e->alive) continue;
    switch (e->ai_type) {
      case AI_PATROL_H: ai_patrol_h(e); break;
      case AI_BOSS:     ai_boss(e, player_x, player_y); break;
    }
    /* clamp to screen */
    if (e->x < -8) e->x = -8;
    if (e->x > SCREEN_W - 24) e->x = SCREEN_W - 24;
    if (e->y < 0) e->y = 0;
    if (e->y > SCREEN_H - 32) e->y = SCREEN_H - 32;
  }
}

int entity_overlaps(int px, int py, int pw, int ph, Entity **hit) {
  for (int i = 0; i < g_entity_count; i++) {
    Entity *e = &g_entities[i];
    if (!e->alive) continue;
    if (px < e->x + 24 && px + pw > e->x &&
        py < e->y + 24 && py + ph > e->y) {
      if (hit) *hit = e;
      return 1;
    }
  }
  return 0;
}

void entity_cleanup(void) {
  int w = 0;
  for (int r = 0; r < g_entity_count; r++) {
    if (g_entities[r].alive)
      g_entities[w++] = g_entities[r];
  }
  g_entity_count = w;
}
