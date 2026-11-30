#include "common.h"

#ifdef MMX4_WIN32
s32 win32_geometry_offset_x;
s32 win32_geometry_offset_y;
s32 win32_projection_distance;

MATRIX win32_geometry_matrix;

s32 win32_matrix_stack_depth;

s32 win32_cosine_table[4096];
s32 win32_sine_table[4096];
#endif
