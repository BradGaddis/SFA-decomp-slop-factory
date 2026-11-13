#include "types.h"

extern f32 lbl_80385B08;
extern const f32 lbl_8038A6D8;
extern f32 lbl_8038A6DC;
extern const f32 lbl_8038A6F0;
extern f32 lbl_8038A6F4;
extern const f32 lbl_8038A6F8;
extern f32 lbl_8038A6FC;
extern const f32 lbl_8038A700;
extern const f32 lbl_8038A704;
extern const f32 lbl_8038A708;
extern f32 lbl_8038A70C;

u32 fn_8011B37C(u32 arg0) {
    u8 sp_frame[80] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp1C (*(f32 *)(sp_frame - 0x4))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x10))
#define arg_sp40 (*(M2C_UNK *)(sp_frame + 0x20))
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp58 (*(f32 *)(sp_frame + 0x38))
#define arg_sp60 (*(M2C_UNK *)(sp_frame + 0x40))

    s32 temp_r0;
    s32 temp_r0_2;
    s32 var_r27;
    s8 var_r0;
    s8 var_r24;
    s8 var_r25;
    s8 var_r26;
    s8 var_r3_2;
    u32 temp_ret;
    u32 var_r31;
    u32 var_r3;
    u8 temp_r0_3;
    u8 *temp_r30;
    u8 *temp_r3;
    u8 *temp_r3_2;
    u8 *var_r29;

    f32 __m2c_bw1;
    var_r29 = M2C_FIELD(arg0, void **, 0xC0);
    var_r3 = fn_8001DA20(0U, (u32) &arg_sp60);
    var_r31 = arg0;
    var_r27 = 0;
    var_r26 = 0;
    var_r25 = 0;
    var_r24 = 0;
    goto loop_48;
block_1:
    temp_r0 = M2C_FIELD(var_r29, s32 *, 0xA8);
    if (!(temp_r0 == 0x484)) {
        return var_r3;
    }
        goto block_22;
        }
        if (temp_r0 >= 0x484) {
        goto block_5;
        }
        if (temp_r0 == 0x482) {
        goto block_7;
        }
        goto block_47;
        block_5:
        if (temp_r0 >= 0x486) {
        goto block_47;
        }
        goto block_23;
        block_7:
        if ((s32) (fn_8006F160(0x44) + 1) < var_r26) {
        goto block_11;
        }
        if (fn_8006F028(0x44U, (u32) var_r26, (u32) &arg_sp18, (u32) &arg_sp10) < 0) {
        goto block_11;
        }
        if (&arg_sp50 == NULL) {
        goto block_11;
        }
        arg_sp50 = arg_sp18;
        arg_sp54 = arg_sp1C;
        arg_sp58 = arg_sp20;
        block_11:
        if (!(M2C_FIELD(var_r29, u8 *, 0xB1) & 1)) {
        goto block_14;
        }
        M2C_FIELD(arg0, f32 *, 0xD0) = (f32) ((lbl_8038A6F0 * (lbl_8038A6F4 * lbl_80385B08)) + M2C_FIELD(arg0, f32 *, 0xD0));
        ((s32)0);
        if (M2C_FIELD(arg0, f32 *, 0xD0) != lbl_8038A6F4) {
        goto block_16;
        }
        M2C_FIELD(arg0, f32 *, 0xD0) = (f32) lbl_8038A6F4;
        M2C_FIELD(var_r29, u8 *, 0xB1) = (u8) (M2C_FIELD(var_r29, u8 *, 0xB1) & ~1);
        goto block_16;
        block_14:
        M2C_FIELD(arg0, f32 *, 0xD0) = (f32) -((lbl_8038A6F8 * (lbl_8038A6F4 * lbl_80385B08)) - M2C_FIELD(arg0, f32 *, 0xD0));
        ((s32)0);
        if (M2C_FIELD(arg0, f32 *, 0xD0) != lbl_8038A6FC) {
        goto block_16;
        }
        M2C_FIELD(arg0, f32 *, 0xD0) = (f32) lbl_8038A6FC;
        M2C_FIELD(var_r29, u8 *, 0xB1) = (u8) (M2C_FIELD(var_r29, u8 *, 0xB1) | 1);
        block_16:
        M2C_FIELD(var_r29, f32 *, 0x84) = (f32) (arg_sp54 + M2C_FIELD(arg0, f32 *, 0xD0));
        fn_8015E8A8(&arg_sp40, &arg_sp60, var_r29 + 0x80);
        temp_ret = fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0));
        var_r3 = temp_ret;
        if (!((*( f32 *)(void *)&(temp_ret)) < lbl_8038A700)) {
        goto block_19;
        }
        if ((s32) M2C_FIELD(var_r31, s32 *, 0xD4) >= 0) {
        goto block_21;
        }
        var_r3 = fn_800911D4(0x1DU, (u32) (var_r29 + 0x80), 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_8038A6DC, lbl_8038A6D8);
        M2C_FIELD(var_r31, s32 *, 0xD4) = (s32) var_r3;
        goto block_21;
        block_19:
        var_r3 = (u32) M2C_FIELD(var_r31, s32 *, 0xD4);
        if ((s32) var_r3 < 0) {
        goto block_21;
        }
        var_r3 = fn_80091020(var_r3, lbl_8038A6D8);
        M2C_FIELD(var_r31, s32 *, 0xD4) = -1;
        block_21:
        var_r31 += 4;
        var_r26 += 1;
        goto block_47;
        block_22:
        var_r3 = M2C_FIELD(var_r29, u32 *, 0x94);
        M2C_FIELD(var_r29, u32 *, 0x94) = (u32) (s32) -((lbl_8038A704 * lbl_80385B08) - (f32) var_r3);
        goto block_47;
        block_23:
        temp_r0_2 = var_r25 >> 1;
        if (var_r24 != 0) {
        goto block_46;
        }
        temp_r30 = (unsigned char *) (arg0 + (s8) temp_r0_2);
        temp_r0_3 = M2C_FIELD(temp_r30, u8 *, 0x16C);
        if ((s8) temp_r0_3 == 1) {
        goto block_33;
        }
        if ((s8) temp_r0_3 >= 1) {
        goto block_27;
        }
        goto block_29;
        block_27:
        if ((s8) temp_r0_3 >= 3) {
        goto block_29;
        }
        goto block_36;
        block_29:
        fn_8001DA20(0U, (u32) &arg_sp30);
        fn_8015E8A8(&arg_sp30, &arg_sp30, var_r29 + 0x70);
        __m2c_bw1 = (fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
        if (!((*( f32 *)(void *)&__m2c_bw1) < lbl_8038A708)) {
        goto block_31;
        }
        var_r0 = 1;
        goto block_32;
        block_31:
        var_r0 = 0;
        block_32:
        var_r3_2 = var_r0;
        goto block_39;
        block_33:
        if ((s32) M2C_FIELD(arg0 + (((s8) temp_r0_2 * 4) + 0xEC), M2C_UNK *, 0) != 0x4000) {
        goto block_35;
        }
        var_r3_2 = 0;
        M2C_FIELD(temp_r30, u8 *, 0x16C) = 2U;
        goto block_39;
        block_35:
        var_r3_2 = 1;
        goto block_39;
        block_36:
        if ((s32) M2C_FIELD(arg0 + (((s8) temp_r0_2 * 4) + 0xEC), M2C_UNK *, 0) != 0) {
        goto block_38;
        }
        var_r3_2 = 1;
        M2C_FIELD(temp_r30, u8 *, 0x16C) = 1U;
        goto block_39;
        block_38:
        var_r3_2 = 0;
        block_39:
        if (var_r3_2 == 0) {
        goto block_43;
        }
        temp_r3 = (unsigned char *) (arg0 + ((s8) temp_r0_2 * 4));
        M2C_FIELD(temp_r3, s32 *, 0xEC) = (s32) ((lbl_8038A704 * lbl_80385B08 * M2C_FIELD(temp_r3, f32 *, 0x14C)) + (f32) M2C_FIELD(temp_r3, s32 *, 0xEC));
        if ((s32) M2C_FIELD(temp_r3, s32 *, 0xEC) < 0x4000) {
        goto block_46;
        }
        M2C_FIELD(temp_r3, s32 *, 0xEC) = 0x4000;
        if ((s8) M2C_FIELD(temp_r30, u8 *, 0x174) != 0) {
        goto block_46;
        }
        fn_8009145C(0x2BU, (u32) (var_r29 + 0x70), 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_8038A70C, lbl_8038A6D8);
        M2C_FIELD(temp_r30, u8 *, 0x174) = 1U;
        goto block_46;
        block_43:
        temp_r3_2 = (unsigned char *) (arg0 + ((s8) temp_r0_2 * 4));
        M2C_FIELD(temp_r3_2, s32 *, 0xEC) = (s32) -((lbl_8038A704 * lbl_80385B08 * M2C_FIELD(temp_r3_2, f32 *, 0x14C)) - (f32) M2C_FIELD(temp_r3_2, s32 *, 0xEC));
        if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0xEC) > 0) {
        goto block_45;
        }
        M2C_FIELD(temp_r3_2, s32 *, 0xEC) = 0;
        block_45:
        M2C_FIELD(temp_r30, u8 *, 0x174) = 0U;
        block_46:
        var_r3 = ((s8) temp_r0_2 * 8) + (var_r24 * 4) + 0x10C;
        var_r24 ^= 1;
        var_r25 += 1;
        M2C_FIELD(var_r29, u8 ***, 0x98) = (unsigned char **) ((s32) (M2C_FIELD(arg0 + var_r3, u8 ***, 0) - M2C_FIELD(arg0 + (((s8) temp_r0_2 * 4) + 0xEC), M2C_UNK *, 0)));
        block_47:
        var_r27 += 1;
        var_r29 += 0xC0;
        loop_48:
        if (var_r27 < (s8) M2C_FIELD(arg0, u8 *, 0xC4)) {
        goto block_1;
}
