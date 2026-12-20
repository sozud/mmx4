#ifndef MMX4_PC_FILE_DIALOG_H
#define MMX4_PC_FILE_DIALOG_H

enum PcFileDialog {
    PC_FILE_DIALOG_CLOSED,
    PC_FILE_DIALOG_REQUESTED,
    PC_FILE_DIALOG_OPEN,
    PC_FILE_DIALOG_CHOSEN,
    PC_FILE_DIALOG_CANCELLED,
    PC_FILE_DIALOG_FAILED
};

void mmx4_pc_file_dialog_request(void);
// Call from the main stack: the game threads' stacks are too small for the dialog.
void mmx4_pc_file_dialog_poll(void);
int mmx4_pc_file_dialog_result(char* path, unsigned long size);

#endif
