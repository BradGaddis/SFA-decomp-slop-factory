#include "types.h"

extern u8 *lbl_4_bss_270;
extern const f32 lbl_4_rodata_130;
extern u8 lbl_802A2E40[];

extern s32 fn_800203E4(s32);

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    s16 rot;
    s16 idx;
} Unk16;

s32 fn_4_37E0(f32 *arg0, s32 *arg1, s32 *arg2, s32 arg3) {
    u8 *base;
    Unk16 *e;
    s32 off;
    s32 k;
    s32 b4;
    s32 b8;
    s32 b2;
    s32 out;
    s32 v;

    if (lbl_4_bss_270 == 0) {
        goto fail;
    }
    if (arg3 < 0) {
        goto fail;
    }
    if (arg3 >= *(s32 *) (lbl_4_bss_270 + 0x44)) {
        goto fail;
    }
    if (lbl_802A2E40[6] & ~0xFFFFFFF1) {
        goto ok;
    }
fail:
    arg0[2] = lbl_4_rodata_130;
    arg0[1] = lbl_4_rodata_130;
    arg0[0] = lbl_4_rodata_130;
    arg1[2] = 0;
    arg1[1] = 0;
    arg1[0] = 0;
    *arg2 = 0;
    return -1;
ok:
    off = arg3 * 0x10;
    base = lbl_4_bss_270 + *(s32 *) (lbl_4_bss_270 + 0x14);
    e = (Unk16 *) base;
    *arg2 = e[arg3].idx;
    if (*arg2 == 6) {
        k = fn_800203E4(2);
        b4 = lbl_802A2E40[6] & 4;
        b8 = lbl_802A2E40[6] & 8;
        b2 = lbl_802A2E40[6] & 2;
        if (k >= 3) {
            k = 0;
        }
        switch (k) {
        case 0:
            if (b4 != 0) {
                out = 1;
                goto put;
            }
            break;
        case 1:
            if (b8 != 0) {
                out = 2;
                goto put;
            }
            break;
        case 2:
            if (b2 != 0) {
                out = 3;
                goto put;
            }
            break;
        }
        k += 1;
        if (k >= 3) {
            k = 0;
        }
        switch (k) {
        case 0:
            if (b4 != 0) {
                out = 1;
                goto put;
            }
            break;
        case 1:
            if (b8 != 0) {
                out = 2;
                goto put;
            }
            break;
        case 2:
            if (b2 != 0) {
                out = 3;
                goto put;
            }
            break;
        }
        k += 1;
        if (k >= 3) {
            k = 0;
        }
        switch (k) {
        case 0:
            if (b4 != 0) {
                out = 1;
                goto put;
            }
            break;
        case 1:
            if (b8 != 0) {
                out = 2;
                goto put;
            }
            break;
        case 2:
            if (b2 != 0) {
                out = 3;
                goto put;
            }
            break;
        }
        out = 0;
put:
        *arg2 = out;
    } else if (*arg2 == 1) {
        k = fn_800203E4(1);
        b4 = lbl_802A2E40[6] & 4;
        b8 = lbl_802A2E40[6] & 8;
        b2 = lbl_802A2E40[6] & 2;
        if (k >= 2) {
            k = 0;
        }
        switch (k) {
        case 0:
            if (b4 != 0) {
                out = 1;
                goto put2;
            }
            break;
        case 1:
            if (b8 != 0) {
                out = 2;
                goto put2;
            }
            break;
        case 2:
            if (b2 != 0) {
                out = 3;
                goto put2;
            }
            break;
        }
        k += 1;
        if (k >= 2) {
            k = 0;
        }
        switch (k) {
        case 0:
            if (b4 != 0) {
                out = 1;
                goto put2;
            }
            break;
        case 1:
            if (b8 != 0) {
                out = 2;
                goto put2;
            }
            break;
        case 2:
            if (b2 != 0) {
                out = 3;
                goto put2;
            }
            break;
        }
        out = 0;
put2:
        *arg2 = out;
    } else {
        if (!(lbl_802A2E40[6] & 2)) {
            *arg2 = 0;
        }
    }
    if (*arg2 != 0) {
        arg0[0] = e[arg3].x;
        arg0[1] = e[arg3].y;
        arg0[2] = e[arg3].z;
        arg1[0] = 0;
        v = e[arg3].rot << 16;
        arg1[1] = v / -360;
        arg1[2] = 0;
        return 0;
    }
    return -1;
}
