/* gen_tileset.c — generates assets/tileset.bmp
 * Each tile is 32×32 pixels, laid out in an 8-column grid.
 * Run once: gcc tools/gen_tileset.c -o gen_tileset && ./gen_tileset
 */

#include <stdio.h>
#include <stdint.h>
#include <string.h>

static void le32b(uint32_t v, uint8_t *out) {
  out[0] = (uint8_t)(v);
  out[1] = (uint8_t)(v>>8);
  out[2] = (uint8_t)(v>>16);
  out[3] = (uint8_t)(v>>24);
}
static void le16b(uint16_t v, uint8_t *out) {
  out[0] = (uint8_t)(v);
  out[1] = (uint8_t)(v>>8);
}

#define TILE_PX  32
#define COLS     8
#define ROWS     6
#define W        (COLS * TILE_PX)
#define H        (ROWS * TILE_PX)

/* ── palette (R, G, B) ── */
static uint8_t pal[][3] = {
  /*0*/ { 0x00, 0x00, 0x00 }, /* black */
  /*1*/ { 0x38, 0xb0, 0x48 }, /* grass green */
  /*2*/ { 0x20, 0x80, 0x30 }, /* grass dark */
  /*3*/ { 0x88, 0x88, 0x88 }, /* wall light */
  /*4*/ { 0x60, 0x60, 0x60 }, /* wall mid */
  /*5*/ { 0x40, 0x40, 0x40 }, /* wall dark */
  /*6*/ { 0x80, 0x60, 0x40 }, /* dirt brown */
  /*7*/ { 0x60, 0x48, 0x30 }, /* dirt dark */
  /*8*/ { 0xf8, 0xd8, 0x60 }, /* gold / sword */
  /*9*/ { 0xc0, 0xc0, 0xc0 }, /* silver / sword blade */
  /*10*/ { 0xf0, 0x40, 0x40 }, /* heart red */
  /*11*/ { 0x38, 0x70, 0xc0 }, /* hero blue (tunic) */
  /*12*/ { 0xf8, 0xc0, 0x80 }, /* skin */
  /*13*/ { 0xa0, 0x30, 0x30 }, /* moblin red */
  /*14*/ { 0x60, 0x20, 0x80 }, /* boss purple */
  /*15*/ { 0xff, 0xff, 0xff }, /* white */
};

/* helper: fill a tile with a single color */
static void fill_rect(uint8_t *buf, int tx, int ty, int w, int h, uint8_t ci) {
  for (int y = 0; y < h; y++)
    for (int x = 0; x < w; x++)
      buf[(ty + y) * W + (tx + x)] = ci;
}

/* helper: plot one pixel */
static void px(uint8_t *buf, int tx, int ty, uint8_t ci) {
  buf[ty * W + tx] = ci;
}

/* ── tile builders ── */
static void tile_ground(uint8_t *buf, int tx, int ty) {
  fill_rect(buf, tx, ty, TILE_PX, TILE_PX, 1);
  for (int y = 0; y < TILE_PX; y += 4)
    for (int x = (y % 8); x < TILE_PX; x += 8)
      px(buf, tx + x, ty + y, 2);
}

static void tile_wall(uint8_t *buf, int tx, int ty) {
  fill_rect(buf, tx, ty, TILE_PX, TILE_PX, 4);
  for (int y = 0; y < TILE_PX; y += 4)
    for (int x = 0; x < TILE_PX; x++)
      if ((x + (y / 4) * 4) % 8 == 0 || x == TILE_PX - 1)
        px(buf, tx + x, ty + y, 3);
  for (int x = 0; x < TILE_PX; x++)
    px(buf, tx + x, ty, 5);
  for (int x = 0; x < TILE_PX; x++)
    px(buf, tx + x, ty + TILE_PX - 1, 5);
}

static void tile_dfloor(uint8_t *buf, int tx, int ty) {
  fill_rect(buf, tx, ty, TILE_PX, TILE_PX, 6);
  for (int y = 0; y < TILE_PX; y += 8)
    for (int x = 0; x < TILE_PX; x += 8)
      px(buf, tx + x, ty + y, 7);
}

static void tile_dwall(uint8_t *buf, int tx, int ty) {
  fill_rect(buf, tx, ty, TILE_PX, TILE_PX, 4);
  for (int y = 0; y < TILE_PX; y += 8)
    for (int x = 0; x < TILE_PX; x++)
      px(buf, tx + x, ty + y, 5);
  for (int x = 0; x < TILE_PX; x++)
    px(buf, tx + x, ty, 5);
  for (int x = 0; x < TILE_PX; x++)
    px(buf, tx + x, ty + TILE_PX - 1, 5);
}

static void tile_stairs(uint8_t *buf, int tx, int ty) {
  fill_rect(buf, tx, ty, TILE_PX, TILE_PX, 6);
  for (int i = 0; i < TILE_PX; i += 4) {
    int indent = i / 2;
    for (int x = indent; x < TILE_PX - indent; x++)
      px(buf, tx + x, ty + i, 8);
  }
  int cx = TILE_PX / 2 - 1, cy = TILE_PX / 2;
  fill_rect(buf, tx + cx - 2, ty + cy - 2, 4, 4, 0);
}

static void tile_door(uint8_t *buf, int tx, int ty) {
  fill_rect(buf, tx, ty, TILE_PX, TILE_PX, 5);
  fill_rect(buf, tx + 2, ty + 2, TILE_PX - 4, TILE_PX - 4, 4);
  fill_rect(buf, tx + 6, ty + 6, TILE_PX - 12, TILE_PX - 12, 8);
}

static void tile_sword(uint8_t *buf, int tx, int ty) {
  fill_rect(buf, tx, ty, TILE_PX, TILE_PX, 0);
  /* blade */
  fill_rect(buf, tx + 14, ty + 2, 4, 18, 9);
  /* guard */
  fill_rect(buf, tx + 10, ty + 20, 12, 3, 8);
  /* handle */
  fill_rect(buf, tx + 14, ty + 23, 4, 6, 7);
  /* tip */
  px(buf, tx + 15, ty + 1, 15);
  px(buf, tx + 16, ty + 1, 15);
  px(buf, tx + 15, ty, 9);
  px(buf, tx + 16, ty, 9);
}

static void tile_heart(uint8_t *buf, int tx, int ty) {
  fill_rect(buf, tx, ty, TILE_PX, TILE_PX, 0);
  int hx = tx + 6, hy = ty + 6;
  for (int y = 0; y < 8; y++) {
    for (int x = 0; x < 8; x++) {
      int inside =
        (x == 0 && y >= 2 && y <= 5) ||
        (x == 1 && y >= 1 && y <= 6) ||
        (x == 2 && y >= 0 && y <= 7) ||
        (x == 3 && y >= 0 && y <= 7) ||
        (x == 4 && y >= 1 && y <= 6) ||
        (x == 5 && y >= 2 && y <= 5) ||
        (x == 6 && y >= 3 && y <= 4);
      if (inside) px(buf, hx + x + 2, hy + y, 10);
    }
  }
}

static void sprite_hero(uint8_t *buf, int tx, int ty) {
  fill_rect(buf, tx, ty, TILE_PX, TILE_PX, 0);
  /* hair */
  fill_rect(buf, tx + 10, ty, 12, 6, 15);
  px(buf, tx + 9, ty + 1, 15);
  px(buf, tx + 22, ty + 1, 15);
  /* face */
  fill_rect(buf, tx + 10, ty + 6, 12, 8, 12);
  /* eyes */
  px(buf, tx + 13, ty + 8, 0);
  px(buf, tx + 19, ty + 8, 0);
  /* body (tunic) */
  fill_rect(buf, tx + 8, ty + 14, 16, 10, 11);
  fill_rect(buf, tx + 6, ty + 16, 20, 6, 11);
  /* legs */
  fill_rect(buf, tx + 10, ty + 24, 5, 6, 11);
  fill_rect(buf, tx + 17, ty + 24, 5, 6, 11);
  /* feet */
  fill_rect(buf, tx + 9, ty + 30, 7, 2, 3);
  fill_rect(buf, tx + 16, ty + 30, 7, 2, 3);
}

static void sprite_hero_sword(uint8_t *buf, int tx, int ty) {
  sprite_hero(buf, tx, ty);
  /* sword at side */
  fill_rect(buf, tx + 24, ty + 16, 4, 10, 9);
  fill_rect(buf, tx + 23, ty + 16, 3, 2, 8);
  fill_rect(buf, tx + 24, ty + 26, 4, 4, 7);
}

static void sprite_moblin(uint8_t *buf, int tx, int ty) {
  fill_rect(buf, tx, ty, TILE_PX, TILE_PX, 0);
  /* body */
  fill_rect(buf, tx + 6, ty + 6, 20, 18, 13);
  /* snout */
  fill_rect(buf, tx + 10, ty + 10, 12, 6, 12);
  /* eyes */
  px(buf, tx + 10, ty + 8, 15);
  px(buf, tx + 21, ty + 8, 15);
  px(buf, tx + 11, ty + 8, 0);
  px(buf, tx + 22, ty + 8, 0);
  /* snout tip */
  fill_rect(buf, tx + 13, ty + 13, 6, 2, 0);
  /* legs */
  fill_rect(buf, tx + 8, ty + 24, 6, 6, 6);
  fill_rect(buf, tx + 18, ty + 24, 6, 6, 6);
}

static void sprite_boss(uint8_t *buf, int tx, int ty) {
  fill_rect(buf, tx, ty, TILE_PX, TILE_PX, 0);
  /* big body */
  fill_rect(buf, tx + 2, ty + 2, 28, 20, 14);
  /* eyes */
  fill_rect(buf, tx + 6, ty + 6, 6, 6, 15);
  fill_rect(buf, tx + 20, ty + 6, 6, 6, 15);
  px(buf, tx + 8, ty + 8, 0);
  px(buf, tx + 22, ty + 8, 0);
  /* mouth */
  fill_rect(buf, tx + 8, ty + 16, 16, 4, 10);
  /* horns */
  fill_rect(buf, tx + 4, ty, 6, 4, 3);
  fill_rect(buf, tx + 22, ty, 6, 4, 3);
  /* legs */
  fill_rect(buf, tx + 4, ty + 22, 8, 8, 6);
  fill_rect(buf, tx + 20, ty + 22, 8, 8, 6);
}

static void sprite_sword_arc(uint8_t *buf, int tx, int ty) {
  fill_rect(buf, tx, ty, TILE_PX, TILE_PX, 0);
  fill_rect(buf, tx + 2, ty + 2, 28, 28, 0);
  /* arc shape */
  for (int a = 0; a < 180; a += 6) {
    double rad = a * 3.14159 / 180.0;
    int sx = (int)(14 + 14 * rad * 0.3);
    int sy = ty + TILE_PX - 4 - (int)(a * 0.12);
    if (sx >= 0 && sx < TILE_PX && sy >= 0 && sy < TILE_PX)
      px(buf, tx + sx, sy, 15);
  }
}

int main(void) {
  uint8_t pixels[H][W];
  memset(pixels, 0, sizeof(pixels));

  /* row 0 — terrain tiles */
  tile_ground(pixels[0], 0, 0);
  tile_wall  (pixels[0], TILE_PX, 0);
  tile_dfloor(pixels[0], TILE_PX * 2, 0);
  tile_dwall (pixels[0], TILE_PX * 3, 0);
  tile_stairs(pixels[0], TILE_PX * 4, 0);
  tile_door  (pixels[0], TILE_PX * 5, 0);

  /* row 1 — items */
  tile_sword (pixels[1], 0, 0);
  tile_heart (pixels[1], TILE_PX, 0);

  /* row 2 — sprites */
  sprite_hero      (pixels[2], 0, 0);
  sprite_hero_sword(pixels[2], TILE_PX, 0);
  sprite_moblin    (pixels[2], TILE_PX * 2, 0);
  sprite_boss      (pixels[2], TILE_PX * 3, 0);
  sprite_sword_arc (pixels[2], TILE_PX * 4, 0);

  /* ── write BMP ── */
  int row_bytes = W * 3;
  int pad_bytes = (4 - row_bytes % 4) % 4;
  int stride    = row_bytes + pad_bytes;
  int data_size = stride * H;
  int file_size = 14 + 40 + data_size;

  FILE *fp = fopen("assets/tileset.bmp", "wb");
  if (!fp) { perror("fopen"); return 1; }

  /* file header */
  uint8_t fh[14];
  memcpy(fh + 0, "BM", 2);
  le32b(file_size, fh + 2);
  memset(fh + 6, 0, 4);
  le32b(54, fh + 10);
  fwrite(fh, 1, 14, fp);

  /* info header */
  uint8_t ih[40];
  le32b(40, ih +  0);
  le32b(W,  ih +  4);
  le32b(H,  ih +  8);
  le16b(1,  ih + 12);
  le16b(24, ih + 14);
  memset(ih + 16, 0, 24);
  fwrite(ih, 1, 40, fp);

  /* pixel data — bottom-up, BGR */
  uint8_t pad[4] = {0};
  for (int y = H - 1; y >= 0; y--) {
    for (int x = 0; x < W; x++) {
      uint8_t ci = pixels[y][x];
      fwrite(&pal[ci][2], 1, 1, fp); /* B */
      fwrite(&pal[ci][1], 1, 1, fp); /* G */
      fwrite(&pal[ci][0], 1, 1, fp); /* R */
    }
    fwrite(pad, 1, pad_bytes, fp);
  }

  fclose(fp);
  printf("assets/tileset.bmp generated (%d x %d, %d bytes)\n", W, H, file_size);
  return 0;
}
