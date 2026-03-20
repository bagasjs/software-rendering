#include "gm.h"
#include "platform.h"

#ifndef NDEBUG
#include <assert.h>
#include <stdio.h>
#define DEBUG_ASSERT(COND) assert(COND)
#define DEBUG_TRACE(...) printf(__VA_ARGS__)
#else
#define DEBUG_ASSERT(COND) assert(COND)
#define DEBUG_TRACE(...) printf(__VA_ARGS__)
#endif

#define DISPLAY_WIDTH  800
#define DISPLAY_HEIGHT 600
#define NEAR_CLIP 0.1f
#define FAR_CLIP  5.0f
#define MAX_KEYS 256

static Color display[DISPLAY_WIDTH*DISPLAY_HEIGHT] = {0};
static float zbuffer[DISPLAY_WIDTH*DISPLAY_HEIGHT] = {0};
static bool prev_key_state[MAX_KEYS] = {0};
static bool curr_key_state[MAX_KEYS] = {0};

void game_on_keypress(int key)
{
    DEBUG_ASSERT(0 <= key && key < MAX_KEYS);
    prev_key_state[key] = curr_key_state[key];
    curr_key_state[key] = true;
}

void game_on_keyrelease(int key)
{
    DEBUG_ASSERT(0 <= key && key < MAX_KEYS);
    prev_key_state[key] = curr_key_state[key];
    curr_key_state[key] = false;
}

bool is_key_pressed(int key)  { return !prev_key_state[key] && curr_key_state[key]; }
bool is_key_down(int key)     { return curr_key_state[key]; }
bool is_key_released(int key) { return prev_key_state[key] && !curr_key_state[key]; }
bool is_key_up(int key)       { return !curr_key_state[key]; }

GameConfig game_init(void)
{
    return (GameConfig) {
        .dpy_width  = DISPLAY_WIDTH,
        .dpy_height = DISPLAY_HEIGHT,
        .dpy = display,
        .title = "Hello, World",
    };
}

static V2f project_3d_to_2d(V3f v3d)
{
    return v2f(v3d.x/v3d.z, v3d.y/v3d.z);
}

static V2i project_normalized_screen(V2f world)
{
    return v2i(
        ((world.x + 1)/2 * DISPLAY_WIDTH),
        ((1 - (world.y + 1)/2) * DISPLAY_HEIGHT)
    );
}

Color mix_colors3(Color c1, Color c2, Color c3, V3i u)
{
    int det = u.x + u.y + u.z;
    Color result = {0};
    result.r = c1.r*(float)u.x/det + c2.r*(float)u.y/det + c3.r*(float)u.z/det;
    result.g = c1.g*(float)u.x/det + c2.g*(float)u.y/det + c3.g*(float)u.z/det;
    result.b = c1.b*(float)u.x/det + c2.b*(float)u.y/det + c3.b*(float)u.z/det;
    result.a = c1.a*(float)u.x/det + c2.a*(float)u.y/det + c3.a*(float)u.z/det;
    return result;
}

typedef struct {
    V3f   pos;
    Color color;
} Vertex;

#define VS_CAP 1024
#define IS_CAP 1024
struct {
    Vertex   vs[VS_CAP]; // vertices
    size_t   count_vs;
    uint32_t is[IS_CAP]; // indices
    size_t   count_is;

    // Fk so, uniform is basically just some sort of closure?
    const void *uniform;
    V3f (*position_transformer)(V3f pos, const void *uniform);
} renderer = {0}; 

void draw_triangle(V3f v1, V3f v2, V3f v3, Color c1, Color c2, Color c3)
{
    if(v1.z < NEAR_CLIP) return;
    if(v2.z < NEAR_CLIP) return;
    if(v3.z < NEAR_CLIP) return;
    if(renderer.position_transformer) {
        v1 = renderer.position_transformer(v1, renderer.uniform);
        v2 = renderer.position_transformer(v2, renderer.uniform);
        v3 = renderer.position_transformer(v3, renderer.uniform);
    }

    // Backface culling https://en.wikipedia.org/wiki/Back-face_culling
    // (View - V0) - P
    //  ^ View is ignored since we have transformed the triangle
    V3f L = v1;
    V3f N = v3f_cross(v3f_sub(v3, v1), v3f_sub(v2, v1));
    if(v3f_dot(L, N) >= 0.0f)
        return;

    V2i pv1 = project_normalized_screen(project_3d_to_2d(v1));
    V2i pv2 = project_normalized_screen(project_3d_to_2d(v2));
    V2i pv3 = project_normalized_screen(project_3d_to_2d(v3));
    int x1 = GM_MAX(GM_MIN(GM_MIN(pv1.x, pv2.x), pv3.x), 0);
    int y1 = GM_MAX(GM_MIN(GM_MIN(pv1.y, pv2.y), pv3.y), 0);
    int x2 = GM_MIN(GM_MAX(GM_MAX(pv1.x, pv2.x), pv3.x), DISPLAY_WIDTH - 1);
    int y2 = GM_MIN(GM_MAX(GM_MAX(pv1.y, pv2.y), pv3.y), DISPLAY_HEIGHT - 1);

    for(int y = y1; y <= y2; ++y) {
        for(int x = x1; x <= x2; ++x) {
            V3i u;
            if(barycentric(pv1, pv2, pv3, v2i(x, y), &u)) {
                size_t i = DISPLAY_WIDTH * y + x;
                int det = u.x + u.y + u.z;
                // We do 1.0f/(...) or inverse it so the nearest would be bigger but the most far 
                // would have smaller z. This is useful so we can just reset zbuffer to 0 for
                // each frame
                float z = 1.0f/(((float)u.x/det)*v1.z + ((float)u.y/det)*v2.z + ((float)u.z/det)*v3.z);
                if(z > zbuffer[i]) {
                    zbuffer[i] = z;
                    display[i] = mix_colors3(c1, c2, c3, u);
                }
            }
        }
    }
}

void renderer_reset(void)
{
    renderer.count_vs = 0;
    renderer.count_is = 0;
    renderer.uniform  = NULL;
    renderer.position_transformer = NULL;
}

void renderer_flush(void)
{
    for(size_t i = 0; i + 2 < renderer.count_is; i += 3) {
        uint32_t i1 = renderer.is[i];
        uint32_t i2 = renderer.is[i + 1];
        uint32_t i3 = renderer.is[i + 2];
        DEBUG_ASSERT(i1 < renderer.count_vs);
        DEBUG_ASSERT(i2 < renderer.count_vs);
        DEBUG_ASSERT(i3 < renderer.count_vs);
        draw_triangle(
                renderer.vs[i1].pos, 
                renderer.vs[i2].pos, 
                renderer.vs[i3].pos, 
                renderer.vs[i1].color, 
                renderer.vs[i2].color, 
                renderer.vs[i3].color);
    }
}

void renderer_push_index(uint32_t index)
{
    DEBUG_ASSERT(renderer.count_is <= IS_CAP);
    renderer.is[renderer.count_is++] = renderer.count_vs + index;
}

void renderer_push_vertex(V3f pos, Color color)
{
    DEBUG_ASSERT(renderer.count_vs <= VS_CAP);
    Vertex *v = &renderer.vs[renderer.count_vs++];
    v->pos   = pos;
    v->color = color;
}

static V3f camera_pos = v3f_static(0.0f, 0.0f, 0.0f);
typedef struct {
    V3f camera;
    V3f model;
} CubeUniform;
V3f place_cube_position_transformer(V3f pos, const void *uniform_ptr)
{
    const CubeUniform *uniform = uniform_ptr;
    return v3f_add(uniform->model, v3f_add(pos, uniform->camera));
}

void place_cube(V3f pos)
{
    static Vertex cube_vs[] = {
        // Front face
        { .pos = v3f_static(-1.0f, -1.0f, -1.0f), .color = color_static(0xFF, 0, 0, 0xFF), },
        { .pos = v3f_static( 1.0f, -1.0f, -1.0f), .color = color_static(0, 0xFF, 0, 0xFF), },
        { .pos = v3f_static( 1.0f,  1.0f, -1.0f), .color = color_static(0, 0, 0xFF, 0xFF), },
        { .pos = v3f_static(-1.0f,  1.0f, -1.0f), .color = color_static(0xFF, 0xFF, 0xFF, 0xFF), },

        // Back face
        { .pos = v3f_static(-1.0f, -1.0f,  1.0f), .color = color_static(0xFF, 0, 0, 0xFF), },
        { .pos = v3f_static( 1.0f, -1.0f,  1.0f), .color = color_static(0, 0xFF, 0, 0xFF), },
        { .pos = v3f_static( 1.0f,  1.0f,  1.0f), .color = color_static(0, 0, 0xFF, 0xFF), },
        { .pos = v3f_static(-1.0f,  1.0f,  1.0f), .color = color_static(0xFF, 0xFF, 0xFF, 0xFF), },
    };


    //    7   6
    //
    //  3   2
    //    4   5
    //
    //  0   1
    //

    static uint32_t cube_is[] = {
        0, 1, 2, 2, 3, 0, // Front
        3, 2, 6, 6, 7, 3, // Top
        1, 5, 6, 6, 2, 1, // Right

        5, 4, 7, 7, 6, 5, // Back
        4, 5, 1, 1, 0, 4, // Bottom
        4, 0, 3, 3, 7, 4, // Left
    };
    renderer_reset();
    for(size_t i = 0; i < GM_ARRAY_LEN(cube_is); ++i) {
        renderer_push_index(cube_is[i]);
    }
    for(size_t i = 0; i < GM_ARRAY_LEN(cube_vs); ++i) {
        renderer_push_vertex(v3f_add(cube_vs[i].pos, pos), cube_vs[i].color);
    }
    CubeUniform cube_uni = {0};
    cube_uni.camera = camera_pos;
    cube_uni.model  = pos;
    renderer.position_transformer = place_cube_position_transformer;
    renderer.uniform = &cube_uni;
    renderer_flush();
}

void place_rect(V3f pos)
{
    renderer_reset();
    renderer_push_index(0);
    renderer_push_index(1);
    renderer_push_index(2);
    renderer_push_index(2);
    renderer_push_index(3);
    renderer_push_index(0);
    renderer_push_vertex(v3f_add(pos, v3f(-0.5f, -0.5f, 1.0f)), COLOR_RED);
    renderer_push_vertex(v3f_add(pos, v3f( 0.5f, -0.5f, 1.0f)), COLOR_GREEN);
    renderer_push_vertex(v3f_add(pos, v3f( 0.5f,  0.5f, 1.0f)), COLOR_BLUE);
    renderer_push_vertex(v3f_add(pos, v3f(-0.5f,  0.5f, 1.0f)), COLOR_WHITE);
    renderer_flush();
}

void game_update(float dt)
{
    for(size_t y = 0; y < DISPLAY_HEIGHT; ++y) {
        for(size_t x = 0; x < DISPLAY_WIDTH; ++x) {
            size_t i = DISPLAY_WIDTH * y + x;
            zbuffer[i] = 0.0f;
            display[i] = COLOR_BLACK;
        }
    }

    if(is_key_down('p')) {
        DEBUG_TRACE("Camera: %f, %f, %f\n", 
                camera_pos.x,
                camera_pos.y,
                camera_pos.z);
    }

    if(is_key_down('w')) camera_pos.z -= 0.1f;
    if(is_key_down('s')) camera_pos.z += 0.1f;
    if(is_key_down('a')) camera_pos.x += 0.1f;
    if(is_key_down('d')) camera_pos.x -= 0.1f;
    place_cube(v3f(0.0f, 0.0f, 2.0f));
}
