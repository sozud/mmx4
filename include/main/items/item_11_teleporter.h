#ifndef MAIN_ITEMS_ITEM_11_TELEPORTER_H
#define MAIN_ITEMS_ITEM_11_TELEPORTER_H

void teleporter_update(struct ItemObj*);

extern u8 teleporter_terrain_box[4];

#ifdef MMX4_PC
// Also used by the boss teleporter.
extern int mmx4_pc_fast_teleport;
#endif

#endif
