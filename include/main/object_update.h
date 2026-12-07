#ifndef MAIN_OBJECT_UPDATE_H
#define MAIN_OBJECT_UPDATE_H

#ifdef MMX4_PC
extern void func_80021158 (void);
#endif

void update_dialogue(void);

void update_effect_objects(void);
void update_misc_objects(void);
void update_quad_objects(void);
void update_unk_objects(void);

#endif
