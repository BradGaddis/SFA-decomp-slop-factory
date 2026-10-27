#include "types.h"

typedef struct Unk8003693C_node {
    u32 unk0;
    s32 unk4;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    char padE[4];
    u8 unk12;
    s8 unk13;
} Unk8003693C_node;

extern u8 lbl_802B27B0[0x150];
extern f32 lbl_80385AF8;
extern const f32 lbl_8038736C;

u32 fn_8003693C(s32 arg0, u32 arg1, u32 arg2) {
    Unk8003693C_node *p;
    u32 var_r3;
    s32 temp_r5;
    s32 temp_r3;
    s32 i;

    var_r3 = arg0;
    if (arg0 >= 0) {
        if (arg0 >= 4) {
            return var_r3;
        }
        temp_r5 = arg0 * 0x50;
        var_r3 = (u32) &lbl_802B27B0;
        p = (Unk8003693C_node *) ((u8 *) var_r3 + temp_r5);
        for (i = 0; i < 4; i++) {
            if (arg1 == p->unk0) {
                p->unk0 = 0U;
                p->unk4 = 0;
                temp_r3 = (s32) (lbl_8038736C * -lbl_80385AF8);
                p->unk8 = temp_r3;
                p->unkC = 0;
                p->unkA = 0;
                p->unk12 = 255;
                p->unk13 = 0;
                return (u32) temp_r3;
            }
            p++;
        }
        return var_r3;
    }
    return var_r3;
}
