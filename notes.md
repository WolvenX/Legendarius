# Lessons

- `Makefile`: `find` beats `wildcard` for recursive source trees
- `tools/gen_tileset.c`: BMP header widths >255 need proper LE32 packing, not `uint8_t` cast
- `room.c`: Room data must be mutable at runtime (pickups modify tiles) — memcpy from const template
- `player.c`: Separate X/Y movement with per-axis collision check prevents edge-case wall sticking
- `entity.c`: Enemy-wall collision skipped (enemies pass through walls) — acceptable for first pass
- `combat.c`: Arc hitbox fires every frame of the swing, so a fast-moving boss can take multiple hits per swing
- `main.c`: Stair transition compares `is_dungeon` flag, not pointer equality, since rooms are mutable copies
- `render.c`: Sprite tiles use pure black (0,0,0) as background — must call `SDL_SetColorKey` + `SDL_SetTextureBlendMode` for transparency, or sprites render as black boxes
