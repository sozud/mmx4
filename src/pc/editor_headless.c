#include "editor.h"
#include "editor_data.h"

void mmx4_pc_editor_register(void) { }

int mmx4_pc_editor_frame_boundary(void)
{
    mmx4_editor_tick();
    mmx4_editor_script_tick();
    if (mmx4_editor_script_paused())
        mmx4_editor_present_paused();
    return mmx4_editor_script_paused();
}

int mmx4_pc_editor_mask_keyboard(void) { return 0; }

int mmx4_editor_ui_command(const char* line)
{
    (void)line;
    return 0;
}
