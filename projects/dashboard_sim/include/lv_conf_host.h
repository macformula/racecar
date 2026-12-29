#pragma once

// Host LVGL configuration. Keep the firmware configuration as the base so
// screen code sees the same widget/font settings on both targets.
#include "lv_conf.h"

#undef LV_USE_SDL
#define LV_USE_SDL 1
#define LV_SDL_INCLUDE_PATH <SDL2/SDL.h>
#define LV_SDL_RENDER_MODE LV_DISPLAY_RENDER_MODE_PARTIAL
#define LV_SDL_BUF_COUNT 1
#define LV_SDL_ACCELERATED 0
#define LV_SDL_FULLSCREEN 0
#define LV_SDL_DIRECT_EXIT 1
#define LV_SDL_MOUSEWHEEL_MODE LV_SDL_MOUSEWHEEL_MODE_ENCODER

#undef LV_USE_DRAW_DMA2D
#define LV_USE_DRAW_DMA2D 0
#undef LV_USE_ST_LTDC
#define LV_USE_ST_LTDC 0
