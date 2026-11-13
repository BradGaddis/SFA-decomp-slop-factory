#include "types.h"

extern M2C_UNK fn_80011CCC();          /* extern */
extern M2C_UNK memcpy();            /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8029A8B0;
extern s32 lbl_80385194;
extern const f32 lbl_80388E88;
extern f32 lbl_80388E8C;
extern const f32 lbl_80388E90;
extern const f32 lbl_80388E94;
extern f32 lbl_80388EEC;
extern const f32 lbl_80388EF0;
extern const f32 lbl_80388EF4;
extern const f32 lbl_80388EF8;
extern const f32 lbl_80388EFC;

u32 fn_800AAEF0(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    u8 sp_frame[148] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s16 *)(sp_frame - 0x10))
#define arg_sp14 (*(u16 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp1C (*(f32 *)(sp_frame - 0x4))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x10))
#define arg_sp70 (*(M2C_UNK *)(sp_frame + 0x50))

    f32 temp_f1;
    u32 temp_r3;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 temp_ret_5;
    u8 *temp_r30;
    s32 phi_r3;
    s32 phi_r3_2;
    s32 phi_r0;
    s32 phi_r0_2;
    s32 phi_r30;
    s32 phi_r30_2;
    u32 phi_r3_3;

    if ((s16) M2C_FIELD(&lbl_8029A8B0, s16 *, 0x56) < -0x32) {
        phi_r3 = M2C_FIELD(&lbl_8029A8B0, s16 *, 0x56) + 0x32;
    } else {
        phi_r3 = (M2C_FIELD(&lbl_8029A8B0, s16 *, 0x56) - 0x32) & ((((u32) M2C_FIELD(&lbl_8029A8B0, s16 *, 0x56) >> 0x1FU) - 0) - !M2C_CARRY);
    }
    M2C_FIELD(arg0, s32 *, 0x234) = (s32) -((lbl_80388EEC * (f32) phi_r3) - (f32) M2C_FIELD(arg0, s32 *, 0x234));
    if ((s16) M2C_FIELD(&lbl_8029A8B0, s16 *, 0x58) < -0x32) {
        phi_r3_2 = M2C_FIELD(&lbl_8029A8B0, s16 *, 0x58) + 0x32;
    } else {
        phi_r3_2 = (M2C_FIELD(&lbl_8029A8B0, s16 *, 0x58) - 0x32) & ((((u32) M2C_FIELD(&lbl_8029A8B0, s16 *, 0x58) >> 0x1FU) - 0) - !M2C_CARRY);
    }
    M2C_FIELD(arg0, s32 *, 0x230) = (s32) -((lbl_80388EEC * (f32) phi_r3_2) - (f32) M2C_FIELD(arg0, s32 *, 0x230));
    if ((s16) M2C_FIELD(&lbl_8029A8B0, s16 *, 0x70) < -0x32) {
        phi_r0 = M2C_FIELD(&lbl_8029A8B0, s16 *, 0x70) + 0x32;
    } else {
        phi_r0 = (M2C_FIELD(&lbl_8029A8B0, s16 *, 0x70) - 0x32) & ((((u32) M2C_FIELD(&lbl_8029A8B0, s16 *, 0x70) >> 0x1FU) - 0) - !M2C_CARRY);
    }
    M2C_FIELD(arg0, f32 *, 0x204) = (f32) -((lbl_80388EF0 * (f32) phi_r0) - M2C_FIELD(arg0, f32 *, 0x204));
    if ((s16) M2C_FIELD(&lbl_8029A8B0, s16 *, 0x6E) < -0x32) {
        phi_r0_2 = M2C_FIELD(&lbl_8029A8B0, s16 *, 0x6E) + 0x32;
    } else {
        phi_r0_2 = (M2C_FIELD(&lbl_8029A8B0, s16 *, 0x6E) - 0x32) & ((((u32) M2C_FIELD(&lbl_8029A8B0, s16 *, 0x6E) >> 0x1FU) - 0) - !M2C_CARRY);
    }
    M2C_FIELD(arg0, f32 *, 0x204) = (f32) ((lbl_80388EF0 * (f32) phi_r0_2) + M2C_FIELD(arg0, f32 *, 0x204));
    if ((s16) M2C_FIELD(&lbl_8029A8B0, s16 *, 0x5A) < -0x32) {
        phi_r30 = M2C_FIELD(&lbl_8029A8B0, s16 *, 0x5A) + 0x32;
    } else {
        phi_r30 = (M2C_FIELD(&lbl_8029A8B0, s16 *, 0x5A) - 0x32) & ((((u32) M2C_FIELD(&lbl_8029A8B0, s16 *, 0x5A) >> 0x1FU) - 0) - !M2C_CARRY);
    }
    if (!(phi_r30 != 0)) {
        return phi_r3_3;
    }
        M2C_FIELD(arg0, f32 *, 0x200) = (f32) ((lbl_80388EF4 * ((f32) phi_r30 * fn_8015EFD0(M2C_FIELD(arg0, s32 *, 0x234)))) + M2C_FIELD(arg0, f32 *, 0x200));
        M2C_FIELD(arg0, f32 *, 0x208) = (f32) -((lbl_80388EF4 * ((f32) phi_r30 * fn_8015F068(M2C_FIELD(arg0, s32 *, 0x234)))) - M2C_FIELD(arg0, f32 *, 0x208));
        }
        if ((s16) M2C_FIELD(&lbl_8029A8B0, s16 *, 0x5C) < -0x32) {
        phi_r30_2 = M2C_FIELD(&lbl_8029A8B0, s16 *, 0x5C) + 0x32;
        } else {
        phi_r30_2 = (M2C_FIELD(&lbl_8029A8B0, s16 *, 0x5C) - 0x32) & ((((u32) M2C_FIELD(&lbl_8029A8B0, s16 *, 0x5C) >> 0x1FU) - 0) - !M2C_CARRY);
        }
        if (phi_r30_2) {
        M2C_FIELD(arg0, f32 *, 0x200) = (f32) -((lbl_80388EF4 * ((f32) phi_r30_2 * fn_8015F068(M2C_FIELD(arg0, s32 *, 0x234)))) - M2C_FIELD(arg0, f32 *, 0x200));
        M2C_FIELD(arg0, f32 *, 0x208) = (f32) -((lbl_80388EF4 * ((f32) phi_r30_2 * fn_8015EFD0(M2C_FIELD(arg0, s32 *, 0x234)))) - M2C_FIELD(arg0, f32 *, 0x208));
        }
        fn_8017703C(lbl_80388E88, lbl_80388E88, lbl_80388E90, lbl_80388E94, lbl_80388E88, lbl_80388E8C);
        fn_8015CD34();
        fn_8015D1C4();
        fn_8015D840(((s32)0), ((s32)0), ((s32)0));
        temp_ret = fn_8015D660(M2C_FIELD(arg0, u32 *, 0x238), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        temp_ret_2 = fn_8015D484((u32) M2C_FIELD(arg0, s32 *, 0x234), (u32) (u64) temp_ret, ((s32)0), (*( f32 *)(void *)&(temp_ret)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        fn_8015D2A4((u32) M2C_FIELD(arg0, s32 *, 0x230), (u32) (u64) temp_ret_2, ((s32)0), (*( f32 *)(void *)&(temp_ret_2)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        fn_8015E974(arg0 + 0x210, arg0 + 0x100);
        fn_8015D1C4();
        temp_ret_3 = fn_8015D660(M2C_FIELD(arg0, u32 *, 0x238), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        temp_ret_4 = fn_8015D484((u32) M2C_FIELD(arg0, s32 *, 0x234), (u32) (u64) temp_ret_3, ((s32)0), (*( f32 *)(void *)&(temp_ret_3)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        fn_8015D2A4((u32) M2C_FIELD(arg0, s32 *, 0x230), (u32) (u64) temp_ret_4, ((s32)0), (*( f32 *)(void *)&(temp_ret_4)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        fn_8015E974(arg0 + 0x220, arg0 + 0x110);
        fn_8015CD98();
        fn_801800C4(arg0 + 0x200, arg0 + 0x210, arg0 + 0x220);
        temp_r30 = (unsigned char *) (fn_8003E944(0) + 0x40);
        arg_sp18 = M2C_FIELD(arg0, f32 *, 0x200);
        arg_sp1C = M2C_FIELD(arg0, f32 *, 0x204);
        arg_sp20 = M2C_FIELD(arg0, f32 *, 0x208);
        arg_sp10 = (s16) M2C_FIELD(arg0, s32 *, 0x230);
        arg_sp10 = (s16) M2C_FIELD(arg0, s32 *, 0x234);
        arg_sp14 = (s16) M2C_FIELD(arg0, u32 *, 0x238);
        fn_800138A0((u32) &arg_sp70, (u32) &arg_sp10, 0U, (u32) &arg_sp18, ((s32)0));
        fn_80011CCC(&arg_sp30, &arg_sp70);
        memcpy(temp_r30 + 0x50, &arg_sp30, 0x40);
        M2C_FIELD(temp_r30, f32 *, 0x1C) = (f32) M2C_FIELD(arg0, s32 *, 0xF8);
        M2C_FIELD(temp_r30, f32 *, 0x3C) = (f32) ((lbl_80388EF8 * (f32) M2C_FIELD(arg0, s32 *, 0xF8)) / lbl_80388EFC);
        M2C_FIELD(temp_r30, f32 *, 0x2C) = (f32) lbl_80388E88;
        M2C_FIELD(temp_r30, f32 *, 0x30) = (f32) lbl_80388E88;
        M2C_FIELD(temp_r30, f32 *, 0x34) = (f32) lbl_80388E90;
        M2C_FIELD(temp_r30, f32 *, 0x38) = (f32) lbl_80388E94;
        temp_ret_5 = fn_800182F0((u32) temp_r30, 0U);
        temp_f1 = (*( f32 *)(void *)&(temp_ret_5));
        temp_r3 = temp_ret_5;
        lbl_80385194 = 1;
        phi_r3_3 = temp_r3;
        if (!(M2C_FIELD(arg0, s32 *, 0x250) & 0x200)) {
        phi_r3_3 = fn_8008ADC0(0U, temp_f1, ((s32)0), ((s32)0));
}
