#include "common.h"

#ifdef MMX4_WIN32
void* win32_wave_resource = 0;
u8* win32_wave_data = 0;
char* win32_wave_path = 0;
void* win32_wave_view = 0;
void* win32_wave_file = 0;
s32 win32_wave_from_file = 0;
u8* win32_wave_end = 0;
void* win32_wave_mapping = 0;
u32 win32_wave_size = 0;
#endif
