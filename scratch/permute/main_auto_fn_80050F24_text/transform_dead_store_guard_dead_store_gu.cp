#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8002010C(M2C_UNK, M2C_UNK, f32, M2C_UNK);
extern "C" M2C_UNK fn_80020288(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8003A450(M2C_UNK);
extern "C" M2C_UNK fn_8003CFD0(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8003D1D4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800447A4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800464D8(M2C_UNK);
extern "C" M2C_UNK fn_800466A4(void *, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80047334(void *);
extern "C" M2C_UNK fn_80047A38(M2C_UNK);
extern "C" M2C_UNK fn_800483B8(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80049B98(M2C_UNK);
extern "C" M2C_UNK fn_8008C92C(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, f32, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80106D18();
extern "C" M2C_UNK fn_80106FBC(void *);
extern "C" M2C_UNK fn_80107438();

M2C_UNK fn_80047A38(u32);                           /* extern */
M2C_UNK fn_80047A90(u32);                           /* extern */
M2C_UNK fn_80047C18(u32, M2C_UNK);                  /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80223CE8;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern M2C_UNK lbl_802B2B40;
extern "C" const f32 lbl_80387918;
extern "C" const f32 lbl_8038791C;
extern "C" const f32 lbl_80387920;
extern "C" const f32 lbl_80387924;
extern "C" const f32 lbl_80387928;
extern "C" const f32 lbl_8038792C;
extern "C" const f32 lbl_80387930;
extern "C" const f32 lbl_80387934;

    extern M2C_UNK fn_800512C4;
    extern M2C_UNK fn_80051344;
    extern M2C_UNK fn_80051458;
    extern M2C_UNK fn_800514B8;
    extern M2C_UNK fn_80054F7C;
    extern M2C_UNK fn_80054EE0;
extern "C" u32 fn_80050F24(u32 arg0, void * __restrict arg_sp0, M2C_UNK arg_sp10) {
    void *self = arg_sp0;
    s32 temp_ret;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r6;
    u32 temp_r5;

    u8 *sp;
    u32 saved_reg_r31;
    u32 saved_reg_lr;
    *(sp + (-0x30 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, s32 *, -4) = (s32) saved_reg_r31;
    temp_r3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x3D0);
    if (temp_r3 != 0) {
        temp_r3_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x150);
        if (temp_r3_2 != 0) {
            M2C_FIELD(temp_r3, u32 *, 0x300) = temp_r3_2;
            M2C_FIELD(temp_r3_2, s32 *, 0x118) = 0x191D;
            M2C_FIELD(temp_r3_2, s8 *, 0x11C) = 2;
            M2C_FIELD(temp_r3_2, f32 *, 0xF0) = (f32) M2C_FIELD(&lbl_80223CE8, f32 *, 0x260);
            if (M2C_FIELD(temp_r3_2, f32 *, 0xF0)) M2C_FIELD(temp_r3_2, f32 *, 0xF4) = (f32) M2C_FIELD(&lbl_80223CE8, f32 *, 0x264);
            M2C_FIELD(temp_r3_2, f32 *, 0xF8) = (f32) M2C_FIELD(&lbl_80223CE8, f32 *, 0x268);
            M2C_FIELD(temp_r3_2, s32 *, 0x108) = 0;
            M2C_FIELD(temp_r3_2, s32 *, 0x104) = 0;
            M2C_FIELD(temp_r3_2, s32 *, 0x100) = 0;
            M2C_FIELD(temp_r3_2, f32 *, 0x10C) = (f32) M2C_FIELD(&lbl_80223CE8, f32 *, 0x26C);
            M2C_FIELD(temp_r3_2, f32 *, 0x110) = (f32) M2C_FIELD(&lbl_80223CE8, f32 *, 0x270);
            M2C_FIELD(temp_r3_2, f32 *, 0x114) = (f32) M2C_FIELD(&lbl_80223CE8, f32 *, 0x274);
            M2C_FIELD(temp_r3_2, s16 *, 0x120) = 0;
            M2C_FIELD(temp_r3, s8 *, 0x100) = 1;
            M2C_FIELD(temp_r3, s16 *, 0x102) = 0;
            fn_800466A4((void *) temp_r3, 1, 0);
            M2C_FIELD(temp_r3, s8 *, 0x251) = 0;
            M2C_FIELD(temp_r3, s8 *, 0x252) = 0;
            M2C_FIELD(temp_r3, s8 *, 0x253) = 0;
            fn_8002010C(temp_r3, 6U, M2C_BITWISE(f32, fn_800483B8(temp_r3, 1U)), ((s32)0));
            M2C_FIELD(temp_r3, s16 *, 0xDC) = -1;
            M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0x20);
            M2C_FIELD(temp_r3, s32 (**)(void *, s32, s32), 0xC4) = (int (*)(void *, int, int)) (fn_80054EE0);
            M2C_FIELD(temp_r3, s8 *, 0xE6) = 6;
            M2C_FIELD(temp_r3, u32 (**)(s32), 0xF4) = (unsigned int (*)(int)) (fn_80054F7C);
            fn_80106FBC(&lbl_802B2B40);
            M2C_FIELD(temp_r3, M2C_UNK **, 0x2B0) = &lbl_802B2B40;
            M2C_FIELD(temp_r3, f32 *, 0x2C8) = (f32) lbl_80387918;
            M2C_FIELD(temp_r3, f32 *, 0x2C4) = (f32) lbl_80387918;
            M2C_FIELD(temp_r3, f32 *, 0x2C0) = (f32) lbl_80387918;
            M2C_FIELD(temp_r3, f32 *, 0x2D4) = (f32) lbl_80387918;
            M2C_FIELD(temp_r3, f32 *, 0x2D0) = (f32) lbl_80387918;
            M2C_FIELD(temp_r3, f32 *, 0x2CC) = (f32) lbl_80387918;
            M2C_FIELD(temp_r3, f32 *, 0x2E0) = (f32) lbl_80387918;
            M2C_FIELD(temp_r3, f32 *, 0x2DC) = (f32) lbl_80387918;
            M2C_FIELD(temp_r3, f32 *, 0x2D8) = (f32) lbl_80387918;
            M2C_FIELD(temp_r3, f32 *, 0x2E4) = (f32) lbl_80387918;
            M2C_FIELD(temp_r3, f32 *, 0x2E8) = (f32) lbl_80387918;
            M2C_FIELD(temp_r3, s8 *, 0x2EC) = 0;
            M2C_FIELD(temp_r3, f32 *, 0x2F0) = (f32) lbl_80387918;
            M2C_FIELD(temp_r3, f32 *, 0x2F4) = (f32) lbl_8038791C;
            fn_8003A450(temp_r3 + 0x104);
            M2C_FIELD(temp_r3, s16 *, 0x10C) = 0;
            fn_80047A90(temp_r3);
            fn_80047A38(temp_r3);
            fn_80047334((void *) temp_r3);
            fn_800464D8((s32) temp_r3);
            M2C_FIELD(temp_r3, f32 *, 0x280) = (f32) lbl_80387920;
            fn_80047C18(temp_r3, 0);
            M2C_FIELD(temp_r3, f32 *, 0x2B4) = (f32) lbl_80387924;
            M2C_FIELD(temp_r3, f32 *, 0x2B8) = (f32) (M2C_FIELD(&lbl_802B2B40, f32 *, 0x18) / lbl_80387928);
            M2C_FIELD(temp_r3, f32 *, 0x2BC) = (f32) lbl_80387918;
            M2C_FIELD(M2C_FIELD(temp_r3, u32 *, 0x300), s8 *, 0x130) = 0;
            M2C_FIELD(temp_r3, s32 *, 0x310) = 0;
            M2C_FIELD(temp_r3, s8 *, 0x314) = 0;
            M2C_FIELD(temp_r3, f32 *, 0x318) = (f32) lbl_8038792C;
            M2C_FIELD(temp_r3, s16 *, 0x320) = -1;
            M2C_FIELD(temp_r3, s16 *, 0x322) = 0;
            M2C_FIELD(temp_r3, f32 *, 0x32C) = (f32) lbl_80387918;
            M2C_FIELD(temp_r3, f32 *, 0x334) = (f32) lbl_80387918;
            M2C_FIELD(temp_r3, f32 *, 0x330) = (f32) lbl_80387918;
            M2C_FIELD(temp_r3, f32 *, 0x360) = (f32) lbl_80387918;
            M2C_FIELD(temp_r3, f32 *, 0x380) = (f32) lbl_80387930;
            M2C_FIELD(temp_r3, s16 *, 0x384) = 1;
            M2C_FIELD(temp_r3, s8 *, 0x386) = 0;
            M2C_FIELD(temp_r3, s8 *, 0x387) = 0;
            M2C_FIELD(temp_r3, f32 *, 0x388) = (f32) lbl_80387918;
            M2C_FIELD(temp_r3, s16 *, 0x38C) = 0;
            M2C_FIELD(temp_r3, s16 *, 0x38E) = fn_80107438();
            M2C_FIELD(temp_r3, f32 *, 0x390) = (f32) lbl_80387918;
            M2C_FIELD(temp_r3, f32 *, 0x394) = (f32) lbl_80387934;
            M2C_FIELD(temp_r3, s8 *, 0x398) = 0;
            M2C_FIELD(temp_r3, s8 *, 0x399) = 0;
            M2C_FIELD(temp_r3, s8 *, 0x39A) = 0;
            M2C_FIELD(temp_r3, s8 *, 0x39B) = 0xFF;
            M2C_FIELD(temp_r3, f32 *, 0x39C) = (f32) lbl_80387918;
            temp_ret = fn_80106D18();
            M2C_FIELD(temp_r3, s32 *, 0x3A0) = temp_ret;
            M2C_FIELD(M2C_FIELD(temp_r3, u32 *, 0x300), s8 *, 0xA0) = 1;
            M2C_FIELD(M2C_FIELD(temp_r3, u32 *, 0x300), s32 *, 0xA4) = -1;
            temp_r6 = M2C_FIELD(temp_r3, u32 *, 0x300);
            temp_r5 = M2C_FIELD(temp_r3, u32 *, 0x300);
            fn_8008C92C(temp_r3 + 0x80, temp_r5 + 0x68, temp_r5 + 0x8C, (u32) &arg_sp10, temp_r3, 6U, 1U, M2C_BITWISE(f32, fn_8008C92C(temp_r3 + 0x80, temp_r6 + 0x50, temp_r6 + 0x80, temp_r6 + 0x40, temp_r3, 6U, 0U, M2C_BITWISE(f32, temp_ret), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0))), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            fn_80049B98(temp_r3);
            fn_800447A4(temp_r3, 0U, 0U, ((s32)0), ((s32)0));
            fn_800447A4(temp_r3, 1U, 0U, ((s32)0), ((s32)0));
            fn_80020288((s32) temp_r3, 6);
            M2C_FIELD(temp_r3, u32 (**)(u32, f32, f32, f32), 0x20) = (unsigned int (*)(unsigned int, float, float, float)) (fn_800514B8);
            M2C_FIELD(temp_r3, void (**)(void *), 0x24) = (void (*)(void *)) (fn_80051458);
            M2C_FIELD(temp_r3, void (**)(s32), 0x2C) = (void (*)(int)) (fn_80051344);
            M2C_FIELD(temp_r3, void (**)(void *), 0x28) = (void (*)(void *)) (fn_800512C4);
            M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
            goto block_5;
        }
        fn_8003CFD0((u32) &lbl_802B2900, temp_r3);
        return 0U;
    }
block_5:
    return temp_r3;
}
