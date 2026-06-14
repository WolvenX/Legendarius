#include "input.h"

void input_poll(InputState *out) {
  const uint8_t *ks = SDL_GetKeyboardState(NULL);
  out->up    = ks[SDL_SCANCODE_UP];
  out->down  = ks[SDL_SCANCODE_DOWN];
  out->left  = ks[SDL_SCANCODE_LEFT];
  out->right = ks[SDL_SCANCODE_RIGHT];
  out->a     = ks[SDL_SCANCODE_SPACE] || ks[SDL_SCANCODE_Z];
  out->b     = ks[SDL_SCANCODE_LSHIFT] || ks[SDL_SCANCODE_X];
}
