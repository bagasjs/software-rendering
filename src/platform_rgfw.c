#include "platform.h"

#define RGFW_IMPLEMENTATION
#include "RGFW.h"

int main(void)
{
    GameConfig config = game_init();
    RGFW_window *window = RGFW_createWindow(config.title, 0, 0, config.dpy_width, config.dpy_height, 
            RGFW_windowAllowDND | RGFW_windowCenter | RGFW_windowNoResize);
    RGFW_surface *surface = RGFW_createSurface((void*)config.dpy, config.dpy_width, config.dpy_height, RGFW_formatRGBA8);
    RGFW_event event;

    int running = 1;
    while(running) {
        while(RGFW_checkEvent(&event)) {
            if(event.type == RGFW_keyPressed) {
                game_on_keypress(event.key.value);
                if(event.key.value == RGFW_keyEscape) {
                    running = 0;
                }
            }
            if(event.type == RGFW_keyReleased) game_on_keyrelease(event.key.value);
            if(event.type == RGFW_windowClose) {
                running = 0;
            }
            if(event.type == RGFW_mousePosChanged) {
                game_on_cursormove(event.mouse.x, event.mouse.y);
            }
        }
        game_update(1.0f);
        RGFW_window_blitSurface(window, surface);
    }
    RGFW_surface_free(surface);
    RGFW_window_close(window);
    return 0;
}
