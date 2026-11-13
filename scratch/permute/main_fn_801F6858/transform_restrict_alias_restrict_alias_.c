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
    s32 (*position_fn)(u32, u32 *, s32, void *);
    void *read_fn;
    void *write_fn;
    void *close_fn;
    void *idle_fn;
    struct _FILE *next_file;
} FILE;

enum { __closed_file, __disk_file, __console_file, __unavailable_file };
enum { __neutral, __writing, __reading, __rereading };

extern s32 lbl_80386BE0;
extern s32 __flush_buffer(FILE *, u32 *);

s32 fn_801F6858(FILE * __restrict file, u32 offset, s32 mode) {
    FILE *self = file;
    u32 pos;
    s32 amount;
    u32 io_state;
    u32 buffered;
    u32 adjustment;
    u8 *buffer;
    s32 i;

    pos = offset;
    if (self->file_mode.file_kind != __disk_file || self->file_state.error != 0) {
        lbl_80386BE0 = 0x28;
        return -1;
    }
    if (self->file_state.io_state == __writing && __flush_buffer(self, 0) != 0) {
        self->file_state.error = 1;
        self->buffer_length = 0;
        lbl_80386BE0 = 0x28;
        return -1;
    }
    if (mode == 1) {
        mode = 0;
        adjustment = 0;
        if ((self->file_mode.file_kind != __disk_file && self->file_mode.file_kind != __console_file) ||
            self->file_state.error != 0) {
            lbl_80386BE0 = 0x28;
            amount = -1;
        } else {
            io_state = self->file_state.io_state;
            if (io_state == 0) {
                amount = (*self).position;
            } else {
                buffered = self->buffer_ptr - self->buffer;
                amount = self->buffer_position + buffered;
                if (io_state >= 3) {
                    adjustment = io_state - 2;
                    amount -= adjustment;
                }
                if (!self->file_mode.binary_io) {
                    buffer = self->buffer;
                    for (i = buffered - adjustment; i != 0; i--) {
                        if (*buffer++ == '\n') {
                            amount++;
                        }
                    }
                }
            }
        }
        pos += amount;
    }
    if (mode != 2 && self->file_mode.io_mode != 3 &&
        (self->file_state.io_state == __reading || self->file_state.io_state == __rereading)) {
        if (pos >= self->position || pos < self->buffer_position) {
            self->file_state.io_state = __neutral;
        } else {
            self->buffer_ptr = self->buffer + (pos - self->buffer_position);
            self->buffer_length = self->position - pos;
            self->file_state.io_state = __reading;
        }
    } else {
        self->file_state.io_state = __neutral;
    }
    if (self->file_state.io_state == 0) {
        if (self->position_fn != 0 &&
            self->position_fn(self->handle, &pos, mode, self->idle_fn) != 0) {
            self->file_state.error = 1;
            self->buffer_length = 0;
            lbl_80386BE0 = 0x28;
            return -1;
        }
        self->file_state.eof = 0;
        self->position = pos;
        self->buffer_length = 0;
    }
    return 0;
}
