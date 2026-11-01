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
    void *close_fn;
    void *idle_fn;
    struct _FILE *next_file;
} FILE;

#define _IONBF 0
#define _IOLBF 1
#define _IOFBF 2

enum { __closed_file, __disk_file, __console_file, __unavailable_file };
enum { __unoriented, __char_oriented, __wide_oriented };
enum { __neutral, __writing, __reading, __rereading };
enum { __read = 1, __write = 2, __read_write = 3, __append = 4 };
enum { __no_io_error, __io_error, __io_EOF };

extern int fwide(FILE *stream, int mode);
extern void __stdio_atexit(void);
extern void __prep_buffer(FILE *file);
extern int __flush_buffer(FILE *file, u32 *length);
extern void *__memrchr(const void *buffer, int ch, u32 count);
extern void *memcpy(void *dst, const void *src, u32 count);
extern int fseek(FILE *file, u32 offset, int mode);

#define set_error(file)                                                                            \
    do {                                                                                           \
        (file)->file_state.error = 1;                                                               \
        (file)->buffer_length = 0;                                                                  \
    } while (0)

u32 __fwrite(const void *buffer, u32 size, u32 count, FILE *stream) {
    u8 *write_ptr;
    u32 num_bytes, bytes_to_go, bytes_written;
    int ioresult, always_buffer;

    if (fwide(stream, 0) == 0) {
        fwide(stream, -1);
    }

    bytes_to_go = size * count;

    if (!bytes_to_go || stream->file_state.error || stream->file_mode.file_kind == __closed_file) {
        return 0;
    }

    if (stream->file_mode.file_kind == __console_file) {
        __stdio_atexit();
    }

    always_buffer = !stream->file_mode.binary_io || stream->file_mode.buffer_mode == _IOFBF ||
                    stream->file_mode.buffer_mode == _IOLBF;

    if (stream->file_state.io_state == __neutral) {
        if (stream->file_mode.io_mode & __write) {
            if (stream->file_mode.io_mode & __append) {
                if (fseek(stream, 0, 2)) {
                    return 0;
                }
            }
            stream->file_state.io_state = __writing;

            __prep_buffer(stream);
        }
    }

    if (stream->file_state.io_state != __writing) {
        set_error(stream);
        return 0;
    }

    write_ptr = (u8 *)buffer;
    bytes_written = 0;

    if (bytes_to_go && (stream->buffer_ptr != stream->buffer || always_buffer)) {
        stream->buffer_length = stream->buffer_size - (stream->buffer_ptr - stream->buffer);

        do {
            u8 *newline = 0;

            num_bytes = stream->buffer_length;

            if (num_bytes > bytes_to_go) {
                num_bytes = bytes_to_go;
            }

            if (stream->file_mode.buffer_mode == _IOLBF && num_bytes) {
                if ((newline = (u8 *)__memrchr(write_ptr, 0xA, num_bytes)) != 0) {
                    num_bytes = newline + 1 - write_ptr;
                }
            }

            if (num_bytes) {
                memcpy(stream->buffer_ptr, write_ptr, num_bytes);

                write_ptr += num_bytes;
                bytes_written += num_bytes;
                bytes_to_go -= num_bytes;

                stream->buffer_ptr += num_bytes;
                stream->buffer_length -= num_bytes;
            }

            if (!stream->buffer_length || newline != 0 ||
                (stream->file_mode.buffer_mode == _IONBF)) {
                ioresult = __flush_buffer(stream, 0);

                if (ioresult) {
                    set_error(stream);
                    bytes_to_go = 0;
                    break;
                }
            }
        } while (bytes_to_go && always_buffer);
    }

    if (bytes_to_go && !always_buffer) {
        u8 *save_buffer = stream->buffer;
        u32 save_size = stream->buffer_size;

        stream->buffer = write_ptr;
        stream->buffer_size = bytes_to_go;
        stream->buffer_ptr = write_ptr + bytes_to_go;

        if (__flush_buffer(stream, &num_bytes) != __no_io_error) {
            set_error(stream);
        }

        bytes_written += num_bytes;

        stream->buffer = save_buffer;
        stream->buffer_size = save_size;

        __prep_buffer(stream);

        stream->buffer_length = 0;
    }

    if (stream->file_mode.buffer_mode != _IOFBF) {
        stream->buffer_length = 0;
    }

    return ((bytes_written + size - 1) / size);
}
