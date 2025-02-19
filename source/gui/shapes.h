#ifndef SHAPES_H
#define SHAPES_H

#include <SDL3/SDL.h>

void SDL_RenderCircleOutline(SDL_Renderer* renderer, float center_x, float center_y, float radius);
void SDL_RenderCircleFill(SDL_Renderer* renderer, float center_x, float center_y, float radius);

#endif
