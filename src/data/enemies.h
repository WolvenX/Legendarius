/* ═══════════════════════════════════════════════════════════════
 *  ENEMY TYPE DEFINITIONS
 *  To add a new enemy type:
 *    1. Add an ENT_ name in tiles.h
 *    2. Add a row to enemy_stats[] below (hp, speed, sprite, ai)
 *    3. Write an AI_ function in ai.c if a new behavior is needed
 *    4. Bump ENEMY_TYPE_COUNT
 * ═══════════════════════════════════════════════════════════════ */

#ifndef ENEMIES_H_
#define ENEMIES_H_

#include "tiles.h"

typedef struct { int hp, speed, sprite_idx, ai_type; } EnemyDef;

enum {
  AI_PATROL_H = 0,  /* walk left-right */
  AI_BOSS,           /* charge at player */
};

extern const EnemyDef enemy_stats[];
extern const int ENEMY_TYPE_COUNT;

#endif /* ENEMIES_H_ */
