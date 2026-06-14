#ifndef INPUT_H_
#define INPUT_H_

#include <SDL2/SDL.h>

typedef struct {
  int up, down, left, right;   /* movement */
  int a, b;                     /* action / sword */
} InputState;

/* Read raw keyboard state into an InputState. */
void input_poll(InputState *out);

#endif /* INPUT_H_ */
