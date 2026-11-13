#include "types.h"

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
    u32 unk10;
    u32 unk14;
    u32 unk18;
    u32 unk1C;
    u32 unk20;
    u32 unk24;
    u32 unk28;
    u32 unk2C;
    u32 unk30;
    u32 unk34;
    u32 unk38;
} Blk;

u32 fn_801DB734(Blk * __restrict dst, u32 * __restrict src) {
    Blk *self = dst;
    s32 i;
    u32 ret;
    u32 *p;

    ret = 0;
    *self = *(Blk *)src;
    i = 0;
    for (; i < 0xF; i++) {
        p = (u32 *)src[i];
        if (p == NULL) {
            break;
        }
        ret = ((u32(*)(u32, u32, u32, u32))p[0])(0, 0, 0, 0);
        if (ret != 0) {
            break;
        }
    }
    return ret;
}
