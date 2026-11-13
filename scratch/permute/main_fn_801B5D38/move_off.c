#include "types.h"

typedef struct {
    u8 pad[0x1338];
    void **vt;
    void *cb;
    void *ctx;
} Slot;

s32 fn_801B48A8(s32);
void *memcpy(void *, void *, s32);
extern u32 fn_801B5BAC();

u32 fn_801B5D38(u32 arg0, u32 arg1, u32 arg2) {
    s32 ret;
    s32 r31;
    s32 i;
    s32 len;
    s32 f;
    s32 off;
    s32 buf1[2];
    s32 buf2[2];
    void **vt;
    Slot *s;

    ret = 0;
    r31 = 0;
    i = 4;
    f = M2C_FIELD(arg0, s32 *, 0x1334);
    while (i < (s32) (arg2 - 3)) {
        if (fn_801B48A8(arg1 + i) != 0) {
            break;
        }
        i += 1;
    }
    if (i == (s32) (arg2 - 3)) {
        r31 = -1;
    }
    len = i;
    if (f == 1) {
        ret = fn_801B5BAC(arg0, arg1, len);
    }
    off = f * 0xC;
    s = (Slot *) (arg0 + off);
    vt = s->vt;
    if (vt != NULL) {
        M2C_FIELD(*vt, void (**)(void *, s32, s32, s32 *), 0x18)(vt, 0, len, buf1);
        memcpy((void *) buf1[0], (void *) arg1, buf1[1]);
        M2C_FIELD(*vt, void (**)(void *, s32, s32 *, void *), 0x20)(vt, 1, buf1, *vt);
        if (buf1[1] < len) {
            M2C_FIELD(*vt, void (**)(void *, s32, s32, s32 *), 0x18)(vt, 0, len - buf1[1], buf2);
            memcpy((void *) buf2[0], (void *) (arg1 + buf1[1]), buf2[1]);
            M2C_FIELD(*vt, void (**)(void *, s32, s32 *, void *), 0x20)(vt, 1, buf2, *vt);
        }
        s = (Slot *) (arg0 + off);
        if (s->cb != NULL) {
            ((void (*)(s32, s32)) s->cb)(M2C_FIELD(s, s32 *, 0x1340), f);
        }
    }
    if ((f == 3) && (M2C_FIELD(arg0, u32 *, 0x1368) != 0)) {
        s32 n = M2C_FIELD(arg0, s32 *, 0x136C);
        if (len < n) {
            n = len;
        }
        M2C_FIELD(arg0, s32 *, 0x1370) = n;
        memcpy((void *) M2C_FIELD(arg0, u32 *, 0x1368), (void *) arg1, M2C_FIELD(arg0, s32 *, 0x1370));
    }
    if (ret != 0) {
        return ret;
    }
    return r31;
}
