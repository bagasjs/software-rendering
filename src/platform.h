#ifndef PLATFORM_H_
#define PLATFORM_H_

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef struct { uint8_t r, g, b, a; } Color;
#define color(R, G, B, A) (Color){ .r=(R), .g=(G), .b=(B), .a=(A) }
#define color_static(R, G, B, A) { .r=(R), .g=(G), .b=(B), .a=(A) }
#define COLOR_BLACK (Color){ .a = 0xFF }
#define COLOR_WHITE (Color){ .r = 0xFF, .g = 0xFF, .b = 0xFF, .a = 0xFF }
#define COLOR_RED   (Color){ .r = 0xFF, .a = 0xFF }
#define COLOR_GREEN (Color){ .g = 0xFF, .a = 0xFF }
#define COLOR_BLUE  (Color){ .b = 0xFF, .a = 0xFF }

typedef struct GameConfig {
    const char *title;
    Color   *dpy;
    uint32_t dpy_width;
    uint32_t dpy_height;
} GameConfig;

GameConfig game_init(void);
void game_update(float dt);
void game_on_keypress(int key);
void game_on_keyrelease(int key);
void game_on_cursormove(int x, int y);

#endif // PLATFORM_H_
