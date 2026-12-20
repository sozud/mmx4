#include "pc_file_dialog.h"

#include <SDL3/SDL.h>
#include <stdio.h>

static SDL_AtomicInt state;
static char chosen[1024];

// SDL may call this from another thread.
static void SDLCALL dialog_done(void* userdata, const char* const* files, int filter)
{
    int result = PC_FILE_DIALOG_CHOSEN;

    (void)userdata;
    (void)filter;
    if (files == NULL) {
        fprintf(stderr, "MMX4 PC: file dialog: %s\n", SDL_GetError());
        result = PC_FILE_DIALOG_FAILED;
    } else if (files[0] == NULL) {
        result = PC_FILE_DIALOG_CANCELLED;
    } else if (SDL_strlcpy(chosen, files[0], sizeof(chosen)) >= sizeof(chosen)) {
        fprintf(stderr, "MMX4 PC: file dialog: path is too long\n");
        result = PC_FILE_DIALOG_FAILED;
    }
    SDL_SetAtomicInt(&state, result);
}

void mmx4_pc_file_dialog_request(void)
{
    if (SDL_GetAtomicInt(&state) != PC_FILE_DIALOG_OPEN)
        SDL_SetAtomicInt(&state, PC_FILE_DIALOG_REQUESTED);
}

void mmx4_pc_file_dialog_poll(void)
{
    static const SDL_DialogFileFilter filters[] = { { "Disc images", "cue;iso;chd;bin;img" } };
    SDL_Window** windows;

    if (!SDL_CompareAndSwapAtomicInt(&state, PC_FILE_DIALOG_REQUESTED, PC_FILE_DIALOG_OPEN))
        return;
    windows = SDL_GetWindows(NULL);
    SDL_ShowOpenFileDialog(dialog_done, NULL, windows != NULL ? windows[0] : NULL, filters, SDL_arraysize(filters), NULL, false);
    SDL_free(windows);
}

int mmx4_pc_file_dialog_result(char* path, unsigned long size)
{
    int result = SDL_GetAtomicInt(&state);

    if (result == PC_FILE_DIALOG_CHOSEN)
        SDL_strlcpy(path, chosen, size);
    if (result >= PC_FILE_DIALOG_CHOSEN)
        SDL_SetAtomicInt(&state, PC_FILE_DIALOG_CLOSED);
    return result;
}
