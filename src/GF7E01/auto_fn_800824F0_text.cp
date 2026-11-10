#include "types.h"

typedef struct {
    u8 pad_000[0x6];
    s16 f_006;
    u8 pad_008[0x18];
    s8 f_020;
    u8 pad_021[0xF8];
    s8 f_119;
    u8 pad_11A[0xE2];
    s8 f_1FC;
    s8 f_1FD;
    s8 f_1FE;
    s8 f_1FF;
    s8 f_200;
    u8 pad_201[0x12B];
    s32 f_32C;
    u8 pad_330[0x37];
    s8 f_367;
} S;

typedef struct {
    u8 pad[8];
    s16 h8;
    u8 pad2[2];
} E;

extern "C" void fn_80094D18(s32, s32);

extern "C" E lbl_8022C1E0[];

extern "C" s32 fn_800824F0(S *arg0) {
    s32 t;
    u8 *d;
    s32 b;
    s32 ret;

    if (arg0->f_1FC != 0 && arg0->f_119 != 0) {
        ret = arg0->f_32C;
        if (*(s8 *)(ret + 0x20) == 0) {
            goto out;
        }
    }
    b = arg0->f_200;
    d = (u8 *)arg0 + 0x330;
    ret = arg0->f_32C;
    t = lbl_8022C1E0[arg0->f_1FE].h8;
    if (t != 1 && *(s16 *)(ret + 6) != b + 0x7D) {
        fn_80094D18(ret, b + 0x7D);
        if (t == 0) {
            fn_80094D18((s32)d, b + 0x7D);
        }
    }
    arg0->f_1FE = 1;
    arg0->f_1FF = 8;
    arg0->f_367 = 0;
    ret = 8;
out:
    return ret;
}
