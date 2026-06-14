/* ═══════════════════════════════════════════════════════════════
 *  ENEMY STATS
 *  To add: copy one entry, edit values, bump ENEMY_TYPE_COUNT
 * ═══════════════════════════════════════════════════════════════ */

#include "enemies.h"

const EnemyDef enemy_stats[] = {
  [ENT_MOBLIN] = { .hp = 1, .speed = 1, .sprite_idx = SPRITE_MOBLIN, .ai_type = AI_PATROL_H },
  [ENT_BOSS]   = { .hp = 6, .speed = 2, .sprite_idx = SPRITE_BOSS,   .ai_type = AI_BOSS },
};

const int ENEMY_TYPE_COUNT = sizeof(enemy_stats) / sizeof(enemy_stats[0]);
