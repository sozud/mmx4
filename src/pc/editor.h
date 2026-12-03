#ifndef MMX4_PC_EDITOR_H
#define MMX4_PC_EDITOR_H
#ifdef __cplusplus
extern "C" {
#endif
void mmx4_pc_editor_register(void);
void mmx4_editor_set_disc(const char* path);
int mmx4_pc_editor_frame_boundary(void);
int mmx4_pc_editor_mask_keyboard(void);
#ifdef __cplusplus
}
#endif
#endif
