#include "common.h"

#ifdef MMX4_WIN32
struct Win32TextureCacheTile {
    s32 descriptor_index;
    s32 referenced;
    u16 pixels[16][16];
};

struct Win32TextureCacheDescriptor {
    s32 source_word_offset;
    u16 clut;
    u16 clut_generation;
    s32 tile_index;
};

u16* win32_vram_pixels;

u16 win32_clut_generations[576][64];
s32 win32_texture_cache_cursor;

struct Win32TextureCacheTile win32_texture_cache[1024];

struct Win32TextureCacheDescriptor win32_texture_descriptors[0x2400];
struct Win32DisplayState {
    DISPENV env;
    s16 mode;
};

struct Win32GpuState {
    s32 display_mask;
    RECT clip;
    s16 offset[2];
    RECT texture_window;
    u16 tpage;
    s32 texture_depth;
    s32 blend_mode;
    s32 page_x;
    s32 page_y;
    s16 clip_left;
    s16 clip_top;
    s16 clip_right;
    s16 clip_bottom;
    struct Win32DisplayState display;
};

s32 win32_edge_points[256][2];
s32 win32_span_right[512];
s32 win32_span_left[512];
u16 win32_scanline[1024];
struct Win32GpuState win32_gpu_state;
s32 win32_span_color_left[512];
s32 win32_span_color_right[512];
u16 win32_texel_span[256];
s32 win32_span_uv_left[512][2];
s32 win32_span_uv_right[512][2];
u8 win32_row_buffer[0x540];
s32 win32_palette_mode;
s32 win32_palette_stage;
s32 win32_palette_substage;
s32 win32_palette_variant;
s32 win32_palette_dirty;
u8 win32_system_palette[256][4];
u8 win32_palette[256][4];
s32 win32_display_depth;
s32 win32_display_mask;
s32 win32_display_area[4];
struct Win32DisplayState win32_display;
u32* win32_display_buffer;
s32 win32_frame_flag;
s32 win32_frame_flag_last;
s32 win32_frame_flag_prev;
#endif
