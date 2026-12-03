#ifndef MMX4_EDITOR_SCREEN_H
#define MMX4_EDITOR_SCREEN_H

#include <stddef.h>
#include <stdint.h>

#define EDITOR_SCREEN_SIZE 256

#ifdef __cplusplus
extern "C" {
#endif

int editor_screen_render(const uint16_t* tiles, const uint32_t* attributes,
    size_t attribute_count, const uint16_t* vram, uint8_t* rgba,
    size_t rgba_bytes);
int editor_screen_wrap(int selected, int offset, int screen_count);

#ifdef __cplusplus
}
#endif

#endif
