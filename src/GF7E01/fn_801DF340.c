#include "types.h"

typedef struct {
    s32 status;
    s32 count;
    s32 field_8;
    void *buf;
    void *field_10;
    u32 pad[3];
} Hdr;

extern u8 lbl_8021A960[];
extern Hdr lbl_8037EF08;

void fn_801DF340(s32 count, u32 *dst) {
    s32 i;
    s32 *p = &lbl_8037EF08.count;

    if (lbl_8037EF08.status > 0) {
        return;
    }
    lbl_8037EF08.status++;
    lbl_8037EF08.field_10 = lbl_8021A960;
    for (i = 0; i < count; i++) {
        dst[i * 4 + 0] = 0;
        dst[i * 4 + 1] = 0;
        dst[i * 4 + 2] = 0;
        dst[i * 4 + 3] = 0;
    }
    lbl_8037EF08.count = count;
    p[1] = 0;
    p[2] = (s32) dst;
}
