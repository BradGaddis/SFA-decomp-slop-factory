#include "types.h"

typedef struct FILE FILE;

int fwide(FILE *file, int mode);
void __begin_critical_region(int region);
void __end_critical_region(int region);
void *__FileWrite(void *file, const void *buf, u32 size);
int __pformatter_801F779C(void *write, FILE *file, const char *format,
                          char *arg);

extern u8 __files[];

int vprintf(const char *format, char *arg) {
    FILE *stdout_file = (FILE *)(__files + 0x50);
    int ret;

    if (fwide(stdout_file, -1) >= 0) {
        return -1;
    }
    __begin_critical_region(2);
    ret = __pformatter_801F779C(&__FileWrite, stdout_file, format, arg);
    __end_critical_region(2);
    return ret;
}
