#include "types.h"

u32 fwrite(const void *buf, u32 size, u32 n, void *file);

void *__FileWrite(void *file, const void *buf, u32 size) {
    if (fwrite(buf, 1, size, file) == size) {
        return file;
    }
    return 0;
}
