#include "types.h"

typedef struct _file_modes {
    unsigned int open_mode : 2;
    unsigned int io_mode : 3;
    unsigned int buffer_mode : 2;
    unsigned int file_kind : 3;
    unsigned int file_orientation : 2;
    unsigned int binary_io : 1;
} file_modes;

typedef struct _file_states {
    unsigned int io_state : 3;
    unsigned int free_buffer : 1;
    unsigned char eof;
    unsigned char error;
} file_states;

typedef struct _FILE {
    u32 handle;
    file_modes file_mode;
    file_states file_state;
    u8 is_dynamically_allocated;
    char char_buffer;
    char char_buffer_overflow;
    char ungetc_buffer[2];
    u16 ungetc_wide_buffer[2];
    u32 position;
    u8 *buffer;
    u32 buffer_size;
    u8 *buffer_ptr;
    u32 buffer_length;
    u32 buffer_alignment;
    u32 save_buffer_length;
    u32 buffer_position;
    void *position_fn;
    void *read_fn;
    void *write_fn;
    s32 (*close_fn)(u32);
    void *idle_fn;
    struct _FILE *next_file;
} FILE;

extern s32 __flush_all(void);
extern s32 ftell(FILE *);
extern s32 __flush_buffer(FILE *, u32 *);
extern void free(void *);

static inline s32 fflush(FILE *file) {
    u32 pos;

    if (file == 0) { return __flush_all(); }
    if (file->file_state.error != 0 || file->file_mode.file_kind == 0) { return -1; }
    if (file->file_mode.io_mode == 1) { return 0; }
    if (file->file_state.io_state >= 3) { file->file_state.io_state = 2; }
    if (file->file_state.io_state == 2) { file->buffer_length = 0; }
    if (file->file_state.io_state != 1) { file->file_state.io_state = 0; return 0; }
    if (file->file_mode.file_kind != 1 || (pos = ftell(file)) < 0) { pos = 0; }
    if (__flush_buffer(file, 0) != 0) {
        file->file_state.error = 1;
        file->buffer_length = 0;
        return -1;
    }
    file->file_state.io_state = 0;
    file->position = pos;
    file->buffer_length = 0;
    return 0;
}

s32 fn_801F6630(FILE *file) {
    s32 flush_result, close_result;

    if (file == 0) { return -1; }
    if (file->file_mode.file_kind == 0) { return 0; }
    flush_result = fflush(file);
    close_result = (*file->close_fn)(file->handle);
    file->file_mode.file_kind = 0;
    file->handle = 0;
    if (file->file_state.free_buffer) { free(file->buffer); }
    return ((flush_result || close_result) ? -1 : 0);
}
