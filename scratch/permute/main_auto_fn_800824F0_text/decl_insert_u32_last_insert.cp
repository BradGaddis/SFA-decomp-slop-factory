#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

typedef struct S_auto_fn_800824F0_text_0 {
    u8 pad_000[0x6];
    s16 f_006;
    u8 pad_008[0x18];
    u8 f_020;
    u8 pad_021[0xF8];
    u8 f_119;
    u8 pad_11A[0xE2];
    u8 f_1FC;
    u8 pad_1FD[0x1];
    u8 f_1FE;
    u8 f_1FF;
    u8 f_200;
    u8 pad_201[0x12B];
    s32 f_32C;
    u8 pad_330[0x37];
    u8 f_367;
    u32 b0;
} S_auto_fn_800824F0_text_0;
extern "C" void fn_80094D18(s32, s32);
extern "C" u8 lbl_8022C1E0[];

extern "C" s32 fn_800824F0(S_auto_fn_800824F0_text_0 *arg0) {
    s16 temp_r30;
    s32 temp_r3;
    s32 temp_r4;
    s32 var_r3;
    u8 temp_r28;

    if (((s8) arg0->f_1FC == 0) || ((s8) arg0->f_119 == 0) || (var_r3 = arg0->f_32C, (((s8) M2C_FIELD(var_r3, u8 *, 0x20) == 0) == 0))) {
        temp_r28 = arg0->f_200;
        temp_r3 = arg0->f_32C;
        temp_r30 = M2C_FIELD((lbl_8022C1E0 + ((s8) arg0->f_1FE * 0xC)), s16 *, 8);
        if (temp_r30 != 1) {
            temp_r4 = (s8) temp_r28 + 0x7D;
            if ((s16) M2C_FIELD(temp_r3, s16 *, 6) != temp_r4) {
                fn_80094D18(temp_r3, temp_r4);
                if (temp_r30 == 0) {
                    fn_80094D18((s32) arg0->pad_330, (s8) temp_r28 + 0x7D);
                }
            }
        }
        var_r3 = 8;
        arg0->f_1FE = 1;
        arg0->f_1FF = 8;
        arg0->f_367 = 0;
    }
    return var_r3;
}
