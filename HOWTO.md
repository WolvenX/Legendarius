# Legendarius — How to Add Content

Every recipe below is copy-paste. You only edit **one file** per recipe
(the one listed under "open"). The comments in each data file repeat
these instructions inline.

---

## Add a new enemy type

**Open:** `src/data/enemies.c`

1. Add an `ENT_` name to the enum in `src/data/tiles.h`:
   ```c
   ENT_MOBLIN = 0,
   ENT_BOSS,
   ENT_SLIME,   // ← add yours
   ```
2. Add a line to `enemy_stats[]` in `enemies.c`:
   ```c
   [ENT_SLIME] = { .hp = 2, .speed = 1, .sprite_idx = SPRITE_MOBLIN, .ai_type = AI_PATROL_H },
   ```
3. If you need a new behavior, write an AI function in `src/entity.c`
   (copy `ai_patrol_h`), add a case to the `switch` in `entity_update_all`,
   and register the AI type in `src/data/enemies.h`:
   ```c
   enum { AI_PATROL_H = 0, AI_BOSS, AI_BOUNCE };
   ```
4. Spawn it by adding a spawn entry to a room in `src/data/maps.c`:
   ```c
   .spawns = { { .col = 4, .row = 3, .type = ENT_SLIME } },
   ```

---

## Add a new boss

**Open:** `src/data/maps.c`

Same as enemy, but give it higher HP and a boss AI type:
```c
[ENT_MY_BOSS] = { .hp = 10, .speed = 2, .sprite_idx = SPRITE_BOSS, .ai_type = AI_BOSS },
```

Boss drops a heart when killed automatically (see `src/main.c` lines 94–103).

---

## Add a new overworld room (screen)

**Open:** `src/data/maps.c`

1. Copy one `Room` definition, paste below, give it a name:
   ```c
   const Room OVERWORLD_2 = {
     .is_dungeon = 0,
     .tiles = {
       // 11 rows × 16 cols — use tile IDs from src/data/tiles.h
       // Tile IDs: 0=ground, 1=wall, 4=stairs, 8=sword, 9=heart
       {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
       {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
       // ... fill 9 more rows ...
       {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
     },
     .spawn_count = 1,
     .spawns = { { .col = 4, .row = 3, .type = ENT_MOBLIN } },
   };
   ```
2. Declare it in `src/data/maps.h`:
   ```c
   extern const Room OVERWORLD_2;
   ```
3. Wire it to the game in `src/main.c` — add a condition in the stair
   transition block (around line 65) to choose which room to enter.

---

## Add a new dungeon room

Same as above but `is_dungeon = 1` and use dungeon tile IDs (2=floor, 3=wall).

---

## Add a new item (collectible)

**Open:** `src/data/tiles.h` + `tools/gen_tileset.c`

1. Pick a tile slot in the sprite sheet (add to `gen_tileset.c`):
   - Draw the item sprite in a `tile_myitem()` function
   - Call it in `main()` in the tile grid section
2. Add a `TILE_MYITEM` constant in `tiles.h`
3. Add pickup logic in `src/items.c`:
   ```c
   else if (tile == TILE_MYITEM) {
     // apply effect
     room->tiles[row][col] = room->is_dungeon ? TILE_DFLOOR : TILE_GROUND;
   }
   ```
4. Place the item tile in any room's tile map (use the tile number).

---

## Add a new tile type (terrain)

**Open:** `src/data/tiles.h` + `tools/gen_tileset.c`

1. Draw the 32×32 sprite in `gen_tileset.c` (add a tile slot in the grid)
2. Regenerate: `gcc tools/gen_tileset.c -o gen_tileset && ./gen_tileset`
3. Add a `TILE_` constant in `tiles.h`
4. Set collision flags in `src/render.c` `g_tile_flags[]`:
   ```c
   [TILE_LAVA] = TILE_SOLID,   // or 0 if walkable
   ```

---

## Expand the sprite sheet

**Open:** `tools/gen_tileset.c`

The sheet is 8 columns × 6 rows of 32×32 tiles (256×192 px). To add more:
- Increase `COLS` or `ROWS` at the top
- Draw your new tile in a row's section of `main()`
- Re-run the generator (see above)
- Add the tile index constant to `tiles.h` (index = row × 8 + col)

---

## Quick reference: tile IDs

```
TILE_GROUND   = 0   TILE_WALL     = 1   TILE_DFLOOR = 2   TILE_DWALL   = 3
TILE_STAIRS   = 4   TILE_DOOR     = 5
TILE_SWORD    = 8   TILE_HEART    = 9
SPRITE_HERO   = 16  SPRITE_HERO_S = 17  SPRITE_MOBLIN = 18  SPRITE_BOSS = 19
SPRITE_ARC    = 20
```
