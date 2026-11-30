#ifndef MMX4_TESTS_PROTO_TERRAIN_H
#define MMX4_TESTS_PROTO_TERRAIN_H
#include "support/shaped_terrain.h"
static u32 proto_terrain_cells[0x4000];
static void proto_terrain(u32 attribute, u32 shape)
{
    shaped_terrain(attribute, shape);
    memset(proto_terrain_cells, 0, sizeof(proto_terrain_cells));
    proto_terrain_cells[1] = shaped_attributes[1];
    TEST_BG_TILE_ATTRS = (u8*)proto_terrain_cells;
}
#endif
