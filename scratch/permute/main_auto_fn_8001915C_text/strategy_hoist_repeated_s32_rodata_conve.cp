#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" void fn_8001747C(s32, s32, ...);
extern "C" void fn_8001A598(s32, u8 *);
extern "C" void fn_8001A658(M2C_UNK);
extern "C" s32 lbl_80385C18;
extern "C" s32 lbl_80385C28;
extern "C" u8 lbl_802099BC[];
extern "C" u8 lbl_802099D0[];
extern "C" u8 lbl_8029BD9C[];

extern "C" s32 fn_8001915C(s32 arg0) {
    u8 sp8[0x48];
    s32 temp_r4;
    s32 temp_r5;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 var_ctr_2;
    s32 var_r31;
    s32 var_r3;
    s32 var_r8;
    u32 temp_r0;
    u32 var_ctr;
    u8 *temp_r9;
    u8 *var_r10;
    void *temp_r9_2;
    void *temp_r9_3;
    u8 *bp;

    if ((s32) lbl_80385C18 <= 0) {
        return -1;
    }
    bp = lbl_8029BD9C;
    var_r31 = 0;
    fn_8001A598(arg0, sp8);
    fn_8001747C((s32) lbl_802099BC, arg0, M2C_FIELD(sp8, u32 *, 0x14));
    if (M2C_FIELD(sp8, s16 *, 0x38) != 3) {
        var_r31 = -1;
        lbl_80385C28 = 0x20;
    }
    if (var_r31 != 0) {
        fn_8001747C((s32) lbl_802099D0, arg0, lbl_80385C28, M2C_FIELD(bp, u32 *, 0x18));
        fn_8001A658(M2C_FIELD(bp, u32 *, 0x18));
        if (a = (s32) lbl_80385C18;   /* once, before the first call that uses it */ > 0) {
            temp_r4 = lbl_80385C18 - 1;
            var_r8 = 0;
            var_r10 = lbl_8029BD9C;
            var_r3 = temp_r4;
            if (temp_r4 > 0) {
                temp_r0 = (u32) temp_r4 >> 1U;
                var_ctr = temp_r0;
                if (temp_r0 != 0) {
                    do {
                        temp_r5 = (var_r8 + 1) * 0x1C;
                        temp_r6 = var_r8 + 2;
                        var_r8 += 2;
                        temp_r9 = &lbl_8029BD9C[temp_r5];
                        M2C_FIELD(var_r10, s32 *, 0) = (s32) M2C_FIELD(temp_r9, s32 *, 0);
                        M2C_FIELD(var_r10, s32 *, 4) = (s32) M2C_FIELD(temp_r9, s32 *, 4);
                        M2C_FIELD(var_r10, s32 *, 8) = (s32) M2C_FIELD(temp_r9, s32 *, 8);
                        M2C_FIELD(var_r10, s32 *, 0xC) = (s32) M2C_FIELD(temp_r9, s32 *, 0xC);
                        M2C_FIELD(var_r10, s32 *, 0x10) = (s32) M2C_FIELD(temp_r9, s32 *, 0x10);
                        M2C_FIELD(var_r10, s32 *, 0x14) = (s32) M2C_FIELD(temp_r9, s32 *, 0x14);
                        temp_r9_2 = lbl_8029BD9C + (temp_r6 * 0x1C);
                        M2C_FIELD(var_r10, s32 *, 0x18) = (s32) M2C_FIELD(temp_r9, s32 *, 0x18);
                        M2C_FIELD(var_r10, s32 *, 0x1C) = (s32) M2C_FIELD(temp_r9_2, s32 *, 0);
                        M2C_FIELD(var_r10, s32 *, 0x20) = (s32) M2C_FIELD(temp_r9_2, s32 *, 4);
                        M2C_FIELD(var_r10, s32 *, 0x24) = (s32) M2C_FIELD(temp_r9_2, s32 *, 8);
                        M2C_FIELD(var_r10, s32 *, 0x28) = (s32) M2C_FIELD(temp_r9_2, s32 *, 0xC);
                        M2C_FIELD(var_r10, s32 *, 0x2C) = (s32) M2C_FIELD(temp_r9_2, s32 *, 0x10);
                        M2C_FIELD(var_r10, s32 *, 0x30) = (s32) M2C_FIELD(temp_r9_2, s32 *, 0x14);
                        M2C_FIELD(var_r10, s32 *, 0x34) = (s32) M2C_FIELD(temp_r9_2, s32 *, 0x18);
                        var_r10 += 0x38;
                        var_ctr -= 1;
                    } while (var_ctr != 0);
                    var_r3 &= 1;
                    if (var_r3 != 0) {
                        goto block_10;
                    }
                } else {
block_10:
                    var_ctr_2 = var_r3;
                    do {
                        temp_r6_2 = var_r8 + 1;
                        var_r8 += 1;
                        temp_r9_3 = lbl_8029BD9C + (temp_r6_2 * 0x1C);
                        M2C_FIELD(var_r10, s32 *, 0) = (s32) M2C_FIELD(temp_r9_3, s32 *, 0);
                        M2C_FIELD(var_r10, s32 *, 4) = (s32) M2C_FIELD(temp_r9_3, s32 *, 4);
                        M2C_FIELD(var_r10, s32 *, 8) = (s32) M2C_FIELD(temp_r9_3, s32 *, 8);
                        M2C_FIELD(var_r10, s32 *, 0xC) = (s32) M2C_FIELD(temp_r9_3, s32 *, 0xC);
                        M2C_FIELD(var_r10, s32 *, 0x10) = (s32) M2C_FIELD(temp_r9_3, s32 *, 0x10);
                        M2C_FIELD(var_r10, s32 *, 0x14) = (s32) M2C_FIELD(temp_r9_3, s32 *, 0x14);
                        M2C_FIELD(var_r10, s32 *, 0x18) = (s32) M2C_FIELD(temp_r9_3, s32 *, 0x18);
                        var_r10 += 0x1C;
                        var_ctr_2 -= 1;
                    } while (var_ctr_2 != 0);
                }
            }
            lbl_80385C18 = temp_r4;
        }
    }
    return var_r31;
}
