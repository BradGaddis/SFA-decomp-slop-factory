#include "types.h"

typedef struct {
    /* 0x0 */ void* info;
    /* 0x4 */ char* toc;
    /* 0x8 */ s32 count;
} FragmentInfo;

extern u8 fragmentinfo_80384CC0[];

s32 __register_fragment(void* info, char* toc) {
    FragmentInfo* fi = (FragmentInfo*) fragmentinfo_80384CC0;

    if (fi->count == 0) {
        fi->info = info;
        fi->toc = toc;
        fi->count = 1;
        return 0;
    }
    return -1;
}
