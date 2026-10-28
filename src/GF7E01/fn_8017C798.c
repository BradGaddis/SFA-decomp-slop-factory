#include "types.h"

typedef struct {
    u16 f00;
    u8 pad02[0x0A];
    u16 f0C;
    u8 pad0E[0x03];
    u8 f11;
    u8 pad12[0x1E];
} Table;

extern s32 lbl_8038AE68;
extern s32 lbl_8038AE6C;
extern u32 lbl_80295BD0[];

s32 fn_8017C798(Table *ctx) {
    s32 tag;
    s32 id;
    u8 *base;
    u8 *entry;
    s32 n;
    s32 i;

    tag = lbl_8038AE68;
    id = lbl_8038AE6C;
    if (ctx->f0C <= 0x30) {
        return -1;
    }
    base = (u8 *)ctx + lbl_80295BD0[ctx->f11];
    for (i = 0; i < 4; i++) {
        if (((u8 *)&tag)[i] != base[0x30 + i]) {
            return -1;
        }
    }
    entry = base + 0x40;
    for (n = *(u32 *)(base + 0x38) >> 4; n > 0; n--) {
            for (i = 0; i < 4; i++) {
                if (((u8 *)&id)[i] != entry[i]) {
                    break;
                }
            }
            if (i == 4) {
                return *(s32 *)(entry + 8);
            }
            entry += 0x10;
    }
    return -1;
}
