#include "types.h"

extern M2C_UNK memset();            /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A3050;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;
extern const f32 lbl_803870B8;
extern const f64 lbl_803870C0;
extern const f32 lbl_803870C8;
extern const f32 lbl_803870D8;
extern f32 lbl_803870E4;
extern const f32 lbl_803870F0;

    extern M2C_UNK fn_800264B8;
u32 fn_8002731C(u32 arg0, u32 arg1) {
    u8 sp_frame[304] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp18 (*(M2C_UNK *)(sp_frame - 0x8))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp40 (*(u32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp4C (*(f32 *)(sp_frame + 0x2C))
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp60 (*(u8 *)(sp_frame + 0x40))
#define arg_sp64 (*(s32 *)(sp_frame + 0x44))
#define arg_sp68 (*(u16 *)(sp_frame + 0x48))
#define arg_sp6C (*(u32 *)(sp_frame + 0x4C))
#define arg_sp70 (*(f32 *)(sp_frame + 0x50))
#define arg_sp74 (*(f32 *)(sp_frame + 0x54))
#define arg_sp78 (*(f32 *)(sp_frame + 0x58))
#define arg_sp7C (*(f32 *)(sp_frame + 0x5C))
#define arg_sp8C (*(u8 *)(sp_frame + 0x6C))
#define arg_sp90 (*(s32 *)(sp_frame + 0x70))
#define arg_sp94 (*(u16 *)(sp_frame + 0x74))
#define arg_sp98 (*(s16 *)(sp_frame + 0x78))
#define arg_sp9C (*(s16 *)(sp_frame + 0x7C))
#define arg_spA0 (*(f32 *)(sp_frame + 0x80))
#define arg_spA4 (*(f32 *)(sp_frame + 0x84))
#define arg_spA8 (*(f32 *)(sp_frame + 0x88))
#define arg_spAC (*(f32 *)(sp_frame + 0x8C))
#define arg_spB0 (*(f32 *)(sp_frame + 0x90))
#define arg_spB4 (*(f32 *)(sp_frame + 0x94))
#define arg_spB8 (*(s32 *)(sp_frame + 0x98))
#define arg_spBC (*(s32 *)(sp_frame + 0x9C))
#define arg_spC0 (*(s32 *)(sp_frame + 0xA0))
#define arg_spC4 (*(f32 *)(sp_frame + 0xA4))
#define arg_spC8 (*(u32 *)(sp_frame + 0xA8))
#define arg_spCC (*(s16 *)(sp_frame + 0xAC))
#define arg_spD0 (*(s16 *)(sp_frame + 0xB0))
#define arg_spD4 (*(f32 *)(sp_frame + 0xB4))
#define arg_spD8 (*(f32 *)(sp_frame + 0xB8))
#define arg_spDC (*(f32 *)(sp_frame + 0xBC))
#define arg_spE0 (*(f32 *)(sp_frame + 0xC0))
#define arg_spE4 (*(f32 *)(sp_frame + 0xC4))
#define arg_spE8 (*(f32 *)(sp_frame + 0xC8))
#define arg_spEC (*(s32 *)(sp_frame + 0xCC))
#define arg_spF0 (*(s32 *)(sp_frame + 0xD0))
#define arg_spF4 (*(s32 *)(sp_frame + 0xD4))
#define arg_spF8 (*(f32 *)(sp_frame + 0xD8))
#define arg_spFC (*(u32 *)(sp_frame + 0xDC))
#define arg_sp100 (*(u32 *)(sp_frame + 0xE0))
#define arg_sp104 (*(f32 *)(sp_frame + 0xE4))
#define arg_sp108 (*(f32 *)(sp_frame + 0xE8))
#define arg_sp10C (*(f32 *)(sp_frame + 0xEC))
#define arg_sp110 (*(f32 *)(sp_frame + 0xF0))
#define arg_sp114 (*(f32 *)(sp_frame + 0xF4))
#define arg_sp118 (*(f32 *)(sp_frame + 0xF8))
#define arg_sp11C (*(f32 *)(sp_frame + 0xFC))
#define arg_sp120 (*(u8 *)(sp_frame + 0x100))

    f32 temp_f1;
    f32 temp_f1_2;
    f32 __attribute__((aligned(16))) temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f31;
    f32 var_f29;
    f32 var_f30;
    s16 temp_r0;
    s16 temp_r0_2;
    s16 var_r29;
    s32 temp_r28;
    s32 temp_r28_2;
    s32 temp_r30;
    s32 temp_r30_2;
    s32 var_r30;
    u32 temp_r24;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 var_r25;
    u32 var_r31;
    u8 temp_r25;
    u8 temp_r31;
    u8 temp_r31_2;
    u8 *temp_r24_2;
    u8 *temp_r26;

    f32 __m2c_bw1;
    var_r31 = 0;
    var_r29 = 0;
    temp_f31 = M2C_FIELD(arg0, f32 *, 0x1C) * lbl_80385B08;
    fn_8015E8DC(&arg_sp30, arg0 + 0x10, ((s32)0));
    fn_8015E874(&arg_sp30, &arg_sp30, (void *) arg0);
    ((s32)0);
    if (temp_f31 != lbl_803870F0) {
        goto block_4;
    }
    M2C_FIELD(arg0, f32 *, 0) = arg_sp30;
    M2C_FIELD(arg0, f32 *, 4) = arg_sp34;
    M2C_FIELD(arg0, f32 *, 8) = arg_sp38;
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x20) - lbl_80385B08;
    M2C_FIELD(arg0, f32 *, 0x20) = temp_f1;
    ((s32)0);
    if (temp_f1 != lbl_803870B8) {
        goto block_3;
    }
    var_r31 = 1;
block_3:
    return var_r31;
block_4:
    var_r30 = 0;
    __m2c_bw1 = (fn_80061F84(arg0, arg0 + 0x10, (u32) &arg_spCC, 0U, 0x10U, lbl_803870E4, temp_f31, ((s32)0), ((s32)0), ((s32)0)));
    var_f29 = (*( f32 *)(void *)&__m2c_bw1);
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) != 0x1E) {
        goto block_9;
    }
    var_f30 = lbl_803870B8;
    ((s32)0);
    if (var_f29 != var_f30) {
        goto block_7;
    }
    var_f30 = var_f29;
block_7:
    fn_80076534();
    ((s32)0);
    if (((s32)0) != lbl_803870B8) {
        goto block_9;
    }
    var_f29 = ((s32)0) + var_f30;
    arg_spCC = arg_sp98;
    arg_spCC = arg_sp98;
    arg_spD0 = arg_sp9C;
    arg_spD0 = arg_sp9C;
    arg_spD4 = arg_spA0;
    arg_spD8 = arg_spA4;
    arg_spDC = arg_spA8;
    arg_spE0 = arg_spAC;
    arg_spE4 = arg_spB0;
    arg_spE8 = arg_spB4;
    arg_spEC = arg_spB8;
    arg_spF0 = arg_spBC;
    arg_spF4 = arg_spC0;
    arg_spF8 = arg_spC4;
    arg_spFC = arg_spC8;
block_9:
    ((s32)0);
    if (var_f29 != lbl_803870B8) {
        goto block_13;
    }
    var_r30 = 1;
    if (arg_spFC == 0) {
        goto block_12;
    }
    var_r30 = 2;
    arg_sp100 = arg_spFC;
    arg_sp108 = arg_spE0;
    arg_sp10C = arg_spE4;
    arg_sp110 = arg_spE8;
    arg_sp114 = arg_spD4;
    arg_sp118 = arg_spD8;
    arg_sp11C = arg_spDC;
    arg_sp104 = (temp_f31 - arg_spF8) / temp_f31;
    arg_sp120 = (s8) arg_spD0;
block_12:
    var_r29 = arg_spD0;
    fn_8015E8DC(&arg_sp20, arg0 + 0x10, ((s32)0));
    fn_8015E874(&arg_sp20, &arg_sp20, (void *) arg0);
block_13:
    M2C_FIELD(arg0, f32 *, 0x28) = (f32) M2C_FIELD(arg0, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x2C) = (f32) M2C_FIELD(arg0, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x30) = (f32) M2C_FIELD(arg0, f32 *, 8);
    fn_8015E8DC(arg0 + 0x34, arg0 + 0x10, ((s32)0));
    M2C_FIELD(arg0, f32 *, 0x34) = (f32) (M2C_FIELD(arg0, f32 *, 0x34) + M2C_FIELD(arg0, f32 *, 0));
    M2C_FIELD(arg0, f32 *, 0x38) = (f32) (M2C_FIELD(arg0, f32 *, 0x38) + M2C_FIELD(arg0, f32 *, 4));
    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x3C);
    M2C_FIELD(arg0, f32 *, 0x3C) = (f32) (temp_f1_2 + M2C_FIELD(arg0, f32 *, 8));
    if (fn_80025774(arg0 + 0x24, arg0 + 0x50, temp_f1_2, ((s32)0)) == 0) {
        goto block_26;
    }
    temp_r30 = M2C_FIELD(arg0, s32 *, 0x74);
    temp_r28 = temp_r30 * 0x28;
    temp_r26 = (u8 *)&lbl_802A3050 + 6;
    temp_r0 = *(temp_r26 + temp_r28);
    if (temp_r0 <= 0) {
        goto block_24;
    }
    temp_r31 = M2C_FIELD(arg0, u8 *, 0x4E);
    temp_r25 = M2C_FIELD(arg0, u8 *, 0x70);
    temp_r24 = M2C_FIELD(arg0, u32 *, 0x50);
    if (temp_r30 < 0) {
        goto block_25;
    }
    if (temp_r30 >= 0xA8) {
        goto block_25;
    }
    if (temp_r30 == 0x17) {
        goto block_19;
    }
    if (temp_r30 != 0x20) {
        goto block_22;
    }
block_19:
    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, M2C_FIELD(&lbl_802A2B60, s32 *, 0x18C), -1, 0x400);
    temp_r3 = temp_ret;
    if (temp_r3 == 0) {
        goto block_21;
    }
    temp_r3_2 = fn_8001F194((u32) (u16) temp_r30, (u32) (u64) temp_ret);
    M2C_FIELD(temp_r3, u32 (**)(u32), 0x20) = (unsigned int (*)(unsigned int)) (fn_800264B8);
    M2C_FIELD(temp_r3, s32 *, 0x2C) = 0;
    M2C_FIELD(temp_r3, s32 *, 0xC0) = temp_r30;
    M2C_FIELD(temp_r3, s16 *, 0xD4) = (s16) temp_r31;
    M2C_FIELD(temp_r3, f32 *, 0xC4) = (f32) lbl_803870B8;
    M2C_FIELD(temp_r3, f32 *, 0xC8) = (f32) lbl_803870D8;
    M2C_FIELD(temp_r3, f32 *, 0xCC) = (f32) lbl_803870B8;
    M2C_FIELD(temp_r3, f32 *, 0xD0) = (f32) M2C_FIELD(temp_r3_2, s16 *, 6);
    M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x58);
    M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x5C);
    M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x60);
    M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
    fn_800D335C((u32) &arg_sp18, temp_r3 + 0xD8, 0U, 0x2A2U, arg0 + 0x58, 0U, 0U, 1U, lbl_803870C8);
block_21:
    fn_8009145C(0x85U, arg0 + 0x58, 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_803870C8, lbl_803870B8);
    goto block_25;
block_22:
    if (temp_r0 < 0) {
        goto block_25;
    }
    fn_8009145C(0x82U, arg0 + 0x58, 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_803870C8, lbl_803870B8);
    fn_800CDEF4(0U, (u32) temp_r30, (u32) temp_r25, arg0 + 0x58, 0U, 1U, lbl_803870C8, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    memset(&arg_sp6C, 0, 0x2C);
    arg_sp90 = 0xF70;
    arg_sp6C = temp_r24;
    arg_sp8C = 1;
    arg_sp70 = M2C_FIELD(arg0, f32 *, 0x58);
    arg_sp74 = M2C_FIELD(arg0, f32 *, 0x5C);
    temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x60);
    arg_sp78 = temp_f1_3;
    arg_sp7C = (f32) *(temp_r26 + temp_r28);
    arg_sp94 = (s16) temp_r30;
    arg_sp94 = temp_r31;
    fn_80025264((u32) &arg_sp6C, temp_f1_3);
    goto block_25;
block_24:
    fn_800CDEF4(M2C_FIELD(arg0, u32 *, 0x50), (u32) temp_r30, (u32) M2C_FIELD(arg0, u8 *, 0x70), arg0 + 0x58, arg0 + 0x64, 1U, lbl_803870C8, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
block_25:
    var_r31 = 2;
    M2C_FIELD(arg0, f32 *, 0) = (f32) M2C_FIELD(arg0, f32 *, 0x58);
    M2C_FIELD(arg0, f32 *, 4) = (f32) M2C_FIELD(arg0, f32 *, 0x5C);
    M2C_FIELD(arg0, f32 *, 8) = (f32) M2C_FIELD(arg0, f32 *, 0x60);
    goto block_44;
block_26:
    M2C_FIELD(arg0, f32 *, 0) = (f32) M2C_FIELD(arg0, f32 *, 0x34);
    M2C_FIELD(arg0, f32 *, 4) = (f32) M2C_FIELD(arg0, f32 *, 0x38);
    M2C_FIELD(arg0, f32 *, 8) = (f32) M2C_FIELD(arg0, f32 *, 0x3C);
    if (var_r30 != 0) {
        goto block_28;
    }
    if ((s32) arg1 == 0) {
        goto block_42;
    }
block_28:
    var_r25 = 0;
    if (var_r30 < 2) {
        goto block_30;
    }
    fn_80025960(arg0 + 0x24, (s32) &arg_sp100);
    var_r25 = arg_sp100;
block_30:
    temp_r30_2 = M2C_FIELD(arg0, s32 *, 0x74);
    temp_r28_2 = temp_r30_2 * 0x28;
    temp_r24_2 = (u8 *)&lbl_802A3050 + 6;
    temp_r0_2 = *(temp_r24_2 + temp_r28_2);
    if (temp_r0_2 <= 0) {
        goto block_40;
    }
    temp_r31_2 = M2C_FIELD(arg0, u8 *, 0x4E);
    if (temp_r30_2 < 0) {
        goto block_41;
    }
    if (temp_r30_2 >= 0xA8) {
        goto block_41;
    }
    if (temp_r30_2 == 0x17) {
        goto block_35;
    }
    if (temp_r30_2 != 0x20) {
        goto block_38;
    }
block_35:
    temp_ret_2 = fn_8003D1D4((s32) &lbl_802B2900, M2C_FIELD(&lbl_802A2B60, s32 *, 0x18C), -1, 0x400);
    temp_r3_3 = temp_ret_2;
    if (temp_r3_3 == 0) {
        goto block_37;
    }
    temp_r3_4 = fn_8001F194((u32) (u16) temp_r30_2, (u32) (u64) temp_ret_2);
    M2C_FIELD(temp_r3_3, u32 (**)(u32), 0x20) = (unsigned int (*)(unsigned int)) (fn_800264B8);
    M2C_FIELD(temp_r3_3, s32 *, 0x2C) = 0;
    M2C_FIELD(temp_r3_3, s32 *, 0xC0) = temp_r30_2;
    M2C_FIELD(temp_r3_3, s16 *, 0xD4) = (s16) temp_r31_2;
    M2C_FIELD(temp_r3_3, f32 *, 0xC4) = (f32) lbl_803870B8;
    M2C_FIELD(temp_r3_3, f32 *, 0xC8) = (f32) lbl_803870D8;
    M2C_FIELD(temp_r3_3, f32 *, 0xCC) = (f32) lbl_803870B8;
    M2C_FIELD(temp_r3_3, f32 *, 0xD0) = (f32) M2C_FIELD(temp_r3_4, s16 *, 6);
    M2C_FIELD(temp_r3_3, f32 *, 0x80) = arg_sp20;
    M2C_FIELD(temp_r3_3, f32 *, 0x84) = arg_sp24;
    M2C_FIELD(temp_r3_3, f32 *, 0x88) = arg_sp28;
    M2C_FIELD(temp_r3_3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_3, u16 *, 6) | 1);
    fn_800D335C((u32) &arg_sp10, temp_r3_3 + 0xD8, 0U, 0x2A2U, (u32) &arg_sp20, 0U, 0U, 1U, lbl_803870C8);
block_37:
    fn_8009145C(0x85U, (u32) &arg_sp20, 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_803870C8, lbl_803870B8);
    goto block_41;
block_38:
    if (temp_r0_2 < 0) {
        goto block_41;
    }
    fn_8009145C(0x82U, (u32) &arg_sp20, 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_803870C8, lbl_803870B8);
    fn_800CDEF4(0U, (u32) temp_r30_2, (u32) (u16) var_r29, (u32) &arg_sp20, 0U, 1U, lbl_803870C8, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    memset(&arg_sp40, 0, 0x2C);
    arg_sp40 = var_r25;
    arg_sp64 = 0xF70;
    arg_sp60 = 1;
    arg_sp44 = arg_sp20;
    arg_sp48 = arg_sp24;
    arg_sp4C = arg_sp28;
    arg_sp50 = (f32) *(temp_r24_2 + temp_r28_2);
    arg_sp68 = (s16) temp_r30_2;
    arg_sp68 = temp_r31_2;
    fn_80025264((u32) &arg_sp40, (f32) lbl_803870C0);
    goto block_41;
block_40:
    fn_800CDEF4(0U, (u32) temp_r30_2, (u32) (u16) var_r29, (u32) &arg_sp20, 0U, 1U, lbl_803870C8, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
block_41:
    var_r31 = 3;
    goto block_44;
block_42:
    temp_f1_4 = M2C_FIELD(arg0, f32 *, 0x20) - lbl_80385B08;
    M2C_FIELD(arg0, f32 *, 0x20) = temp_f1_4;
    ((s32)0);
    if (temp_f1_4 != lbl_803870B8) {
        goto block_44;
    }
    var_r31 = 1;
block_44:
    return var_r31;
}
