#include "types.h"

extern M2C_UNK fn_11_3C238();         /* extern */
extern s32 fn_11_3D880();                   /* extern */
extern s16 fn_11_3D8E0();                            /* extern */
extern s32 fn_11_B24C();                /* extern */
extern void fn_11_3BF48();
extern void fn_11_9754();
extern void fn_11_9AB8();
extern void fn_11_A1C0();
extern void fn_11_B1DC();
__declspec(section ".data") extern M2C_UNK lbl_11_data_450;
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_8A0;
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_8A8;
__declspec(section ".data") extern const f32 lbl_11_rodata_8B4;
__declspec(section ".data") extern f32 lbl_11_rodata_8B8;
__declspec(section ".data") extern f32 lbl_11_rodata_8BC;
__declspec(section ".data") extern f32 lbl_11_rodata_8C0;
__declspec(section ".data") extern f32 lbl_11_rodata_8C4;
__declspec(section ".data") extern f32 lbl_11_rodata_8C8;
extern M2C_UNK lbl_802B2900;
extern void *lbl_80386450;

void fn_11_93A8(u32 arg0, void const * __restrict arg1, f32 farg0, f32 farg1) {
    void *self = arg1;
    u8 sp_frame[36] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s32 *)(sp_frame - 0x10))
#define arg_sp14 (*(s32 *)(sp_frame - 0xC))
#define arg_sp18 (*(s32 *)(sp_frame - 0x8))
#define arg_sp1C (*(s32 *)(sp_frame - 0x4))
#define arg_sp20 (*(s32 *)(sp_frame + 0x0))
#define arg_sp24 (*(s32 *)(sp_frame + 0x4))
#define arg_sp28 (*(s32 *)(sp_frame + 0x8))
#define arg_sp2C (*(s32 *)(sp_frame + 0xC))
#define arg_sp30 (*(s32 *)(sp_frame + 0x10))
#define arg_sp34 (*(u16 *)(sp_frame + 0x14))
#define arg_sp40 (*(s32 *)(sp_frame + 0x20))
#define arg_sp44 (*(s32 *)(sp_frame + 0x24))
#define arg_sp48 (*(s32 *)(sp_frame + 0x28))

    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    s32 temp_r3_4;
    s32 var_r29;
    s8 var_r0;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_ret;
    u32 var_r27;
    u32 var_r28;
    u32 var_r28_2;
    u32 var_r29_2;
    u8 *temp_r3_3;
    u8 *temp_r3_5;

    fn_8002010C(arg0, 4U, farg0, farg1);
    M2C_FIELD(arg0, s8 *, 0xAC) = 2;
    M2C_FIELD(arg0, s32 *, 0xA8) = fn_11_3D880(M2C_FIELD(arg0, void **, 0x100), 0);
    M2C_FIELD(arg0, s16 *, 0xF4) = fn_11_3D8E0(M2C_FIELD(arg0, void **, 0x100));
    M2C_FIELD(arg0, M2C_UNK **, 0x20) = (int *) (&fn_11_9754);
    M2C_FIELD(arg0, M2C_UNK **, 0x2C) = (int *) (&fn_11_B1DC);
    temp_f2 = M2C_FIELD(self, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x130) = (f32) lbl_11_rodata_8B4;
    temp_f1 = M2C_FIELD(self, f32 *, 4);
    M2C_FIELD(arg0, s32 *, 0xC4) = 0;
    M2C_FIELD(arg0, f32 *, 0x80) = temp_f2;
    M2C_FIELD(arg0, f32 *, 0x84) = temp_f1;
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(self, f32 *, 8);
    fn_11_3C238(arg0, M2C_FIELD(arg0, void **, 0x100), temp_f1, temp_f2);
    M2C_FIELD(arg0, f32 *, 0xEC) = (f32) lbl_11_rodata_8B8;
    if ((void *) lbl_80386450 == NULL) {
        var_r28 = 0;
    } else {
        temp_r3 = fn_8003D1D4((s32) &lbl_802B2900, M2C_FIELD(lbl_80386450, s32 *, 0x10C), -1, 0xD0);
        var_r28 = temp_r3;
        if (var_r28 != 0) {
            fn_80020288((s32) temp_r3, 0);
            var_r27 = var_r28;
            M2C_FIELD(var_r28, M2C_UNK **, 0x20) = (int *) (&fn_11_9AB8);
            var_r29 = 0;
            M2C_FIELD(var_r28, u32 *, 0x38) = arg0;
            M2C_FIELD(var_r28, s32 *, 0x4C) = (s32) M2C_FIELD(arg0, u8 *, 4);
            M2C_FIELD(var_r28, s32 *, 0x50) = (s32) M2C_FIELD(arg0, s32 *, 0);
            do {
                temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) var_r28, -1, 0x1A0);
                temp_r3_2 = temp_ret;
                if (temp_r3_2 != 0) {
                    fn_8002010C(temp_r3_2, 4U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
                    M2C_FIELD(temp_r3_2, s8 *, 0xAC) = 2;
                    temp_r3_3 = (unsigned char *) (temp_r3_2 + 0x9C);
                    M2C_FIELD(temp_r3_2, s32 *, 0xA8) = 0x69C;
                    M2C_FIELD(temp_r3_2, s16 *, 0xF4) = 0x73;
                    M2C_FIELD(temp_r3_2, M2C_UNK **, 0x20) = (int *) (&fn_11_A1C0);
                    fn_8015E8DC(temp_r3_3, temp_r3_3, (s32) &lbl_11_rodata_8BC);
                    M2C_FIELD(temp_r3_2, f32 *, 0xEC) = (f32) lbl_11_rodata_8C0;
                    M2C_FIELD(temp_r3_2, s32 *, 0x100) = var_r29;
                    M2C_FIELD(temp_r3_2, f32 *, 0x104) = (f32) lbl_11_rodata_8B4;
                    M2C_FIELD(temp_r3_2, M2C_UNK **, 0xC4) = (int *) (&fn_11_3BF48);
                }
                var_r29 += 1;
                M2C_FIELD(var_r27, u32 *, 0x3C) = temp_r3_2;
                var_r27 += 4;
            } while (var_r29 < 3);
            M2C_FIELD(var_r28, f32 *, 0xBC) = (f32) lbl_11_rodata_8C0;
        }
    }
    M2C_FIELD(arg0, u32 *, 0x13C) = var_r28;
    var_r28_2 = arg0;
    var_r29_2 = 0U;
    do {
        temp_r3_4 = fn_11_B24C(arg0, var_r29_2, &lbl_11_data_450);
        var_r29_2 += 1;
        M2C_FIELD(var_r28_2, s32 *, 0x1B0) = temp_r3_4;
        var_r28_2 += 4;
    } while (var_r29_2 < 2U);
    temp_r3_5 = M2C_FIELD(arg0, void **, 0x100);
    if (temp_r3_5 == NULL) {
        var_r0 = 0;
    } else {
        var_r0 = (s8) M2C_FIELD(temp_r3_5, u8 *, 4);
    }
    temp_f1_2 = lbl_11_rodata_8C4 * (f32) var_r0;
    ((s32)0);
    if ((temp_f1_2 == lbl_11_rodata_8C8) || (((s32)0), ((temp_f1_2 == lbl_11_rodata_8B4) != 0))) {
        M2C_FIELD(arg0, f32 *, 0x130) = (f32) lbl_11_rodata_8B4;
    } else {
        M2C_FIELD(arg0, f32 *, 0x130) = temp_f1_2;
    }
    arg_sp30 = M2C_FIELD(&lbl_11_rodata_8A0, s32 *, 0);
    arg_sp34 = M2C_FIELD(&lbl_11_rodata_8A0, u16 *, 4);
    arg_sp40 = M2C_FIELD(&lbl_11_rodata_8A8, s32 *, 0);
    arg_sp44 = M2C_FIELD(&lbl_11_rodata_8A8, s32 *, 4);
    arg_sp48 = M2C_FIELD(&lbl_11_rodata_8A8, s32 *, 8);
    fn_800D335C((u32) &arg_sp28, 0U, arg0, 0xDAU, (u32) &arg_sp40, (u32) &arg_sp30, 2U, 1U, lbl_11_rodata_8B4);
    M2C_FIELD(arg0, s32 *, 0x140) = arg_sp28;
    M2C_FIELD(arg0, s32 *, 0x144) = arg_sp2C;
    arg_sp20 = M2C_FIELD(arg0, s32 *, 0x140);
    arg_sp24 = M2C_FIELD(arg0, s32 *, 0x144);
    fn_800D2EF8(&arg_sp20, arg0 + 0x40);
    arg_sp18 = M2C_FIELD(arg0, s32 *, 0x140);
    arg_sp1C = M2C_FIELD(arg0, s32 *, 0x144);
    fn_800D27A8(&arg_sp18);
    arg_sp10 = M2C_FIELD(arg0, s32 *, 0x140);
    arg_sp14 = M2C_FIELD(arg0, s32 *, 0x144);
    fn_800D1780((u32) &arg_sp10, 0xFFU, 0xFFU, 0xFFU, 0x80U, -1U);
    fn_800911D4(0x6FU, arg0 + 0x80, 0U, arg0, ((s32)0), ((s32)0), ((s32)0), lbl_11_rodata_8B4, lbl_11_rodata_8C8);
}
