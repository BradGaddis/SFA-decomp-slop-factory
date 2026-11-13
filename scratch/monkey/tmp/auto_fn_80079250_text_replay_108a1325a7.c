#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802BF8B8;
extern u8 lbl_80385EB1;
extern const f32 lbl_80388178;
extern const f32 lbl_803881A0;

void fn_80079250(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    u8 sp_frame[48] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s16 *)(sp_frame - 0x10))
#define arg_sp14 (*(u16 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp1C (*(f32 *)(sp_frame - 0x4))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x10))

    s16 *var_r7;
    s16 temp_r0;
    s32 var_ctr;
    u32 temp_r3;
    u8 *var_r8;

    __typeof__(fn_80014E84((u32) &arg_sp30, arg4, 4U, arg3)) __m2c_bw1;
    if (arg5 != 0) {
        arg_sp18 = M2C_FIELD(arg5, f32 *, 0x80);
        arg_sp1C = M2C_FIELD(arg5, f32 *, 0x84);
        arg_sp20 = M2C_FIELD(arg5, f32 *, 0x88);
        arg_sp10 = (s16) M2C_FIELD(arg5, s32 *, 0x90);
        arg_sp10 = (s16) M2C_FIELD(arg5, s32 *, 0x94);
        arg_sp14 = (s16) M2C_FIELD(arg5, s32 *, 0x98);
        fn_80014E84(arg5 + 0x40, (u32) &arg_sp10, 4U, (u32) &arg_sp18);
        __m2c_bw1 = (fn_80014E84((u32) &arg_sp30, arg4, 4U, arg3));
        fn_800148BC((*( f32 *)(void *)&__m2c_bw1), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        arg_sp10 = 0;
        arg_sp10 = 0;
        arg_sp14 = 0;
        fn_80014A04((s32) &arg_sp30, (s32) &arg_sp10, 4, (s32) &arg_sp18);
        temp_r3 = fn_800797EC(arg0, arg1, arg2, (u32) &arg_sp18, (u32) &arg_sp10, arg5);
        if ((temp_r3 != 0) && ((u32) M2C_FIELD(temp_r3, u32 *, 0x100) != 0U)) {
            M2C_FIELD(temp_r3, s8 *, 0x1FE) = 7;
            M2C_FIELD(temp_r3, s8 *, 0x1FF) = 2;
            M2C_FIELD(temp_r3, s8 *, 0x216) = 1;
            fn_8008436C((s32) temp_r3, 2, (s32) M2C_FIELD(temp_r3, u32 *, 0x100));
            if (((s8) lbl_80385EB1 != 0) && ((s8) M2C_FIELD(temp_r3, u8 *, 0x1FA) == 0)) {
                var_r7 = (short *) ((u8 *)&lbl_802BF8B8 + 0x20);
                M2C_FIELD(temp_r3, s16 *, 0x21A) = (s16) M2C_FIELD(&lbl_802BF8B8, s16 *, 0);
                var_r8 = (unsigned char *) (temp_r3 + 0x20);
                M2C_FIELD(temp_r3, s16 *, 0x21C) = (s16) M2C_FIELD(&lbl_802BF8B8, s16 *, 2);
                M2C_FIELD(temp_r3, s16 *, 0x21E) = (s16) M2C_FIELD(&lbl_802BF8B8, s16 *, 4);
                M2C_FIELD(temp_r3, s16 *, 0x220) = (s16) M2C_FIELD(&lbl_802BF8B8, s16 *, 6);
                M2C_FIELD(temp_r3, s16 *, 0x222) = (s16) M2C_FIELD(&lbl_802BF8B8, s16 *, 8);
                M2C_FIELD(temp_r3, s16 *, 0x224) = (s16) M2C_FIELD(&lbl_802BF8B8, s16 *, 0xA);
                M2C_FIELD(temp_r3, s16 *, 0x226) = (s16) M2C_FIELD(&lbl_802BF8B8, s16 *, 0xC);
                M2C_FIELD(temp_r3, s16 *, 0x228) = (s16) M2C_FIELD(&lbl_802BF8B8, s16 *, 0xE);
                M2C_FIELD(temp_r3, s16 *, 0x22A) = (s16) M2C_FIELD(&lbl_802BF8B8, s16 *, 0x10);
                M2C_FIELD(temp_r3, s16 *, 0x22C) = (s16) M2C_FIELD(&lbl_802BF8B8, s16 *, 0x12);
                M2C_FIELD(temp_r3, s16 *, 0x22E) = (s16) M2C_FIELD(&lbl_802BF8B8, s16 *, 0x14);
                M2C_FIELD(temp_r3, s16 *, 0x230) = (s16) M2C_FIELD(&lbl_802BF8B8, s16 *, 0x16);
                M2C_FIELD(temp_r3, s16 *, 0x232) = (s16) M2C_FIELD(&lbl_802BF8B8, s16 *, 0x18);
                M2C_FIELD(temp_r3, s16 *, 0x234) = (s16) M2C_FIELD(&lbl_802BF8B8, s16 *, 0x1A);
                M2C_FIELD(temp_r3, s16 *, 0x236) = (s16) M2C_FIELD(&lbl_802BF8B8, s16 *, 0x1C);
                M2C_FIELD(temp_r3, s16 *, 0x238) = (s16) M2C_FIELD(&lbl_802BF8B8, s16 *, 0x1E);
                var_ctr = 0x11 - 0x10;
                if (0x10 < 0x11) {
                    do {
                        temp_r0 = *var_r7;
                        var_r7 += 2;
                        M2C_FIELD(var_r8, s16 *, 0x21A) = temp_r0;
                        var_r8 += 2;
                        var_ctr -= 1;
                    } while (var_ctr != 0);
                }
                M2C_FIELD(temp_r3, u8 *, 0xE7) = (u8) M2C_FIELD(&lbl_802BF8B8, u8 *, 0x22);
                M2C_FIELD(temp_r3, u8 *, 0xE8) = (u8) M2C_FIELD(&lbl_802BF8B8, u8 *, 0x23);
                M2C_FIELD(temp_r3, u8 *, 0xE9) = (u8) M2C_FIELD(&lbl_802BF8B8, u8 *, 0x24);
                fn_80084D5C((void *) temp_r3, 3, 0);
            }
            fn_80084D5C((void *) temp_r3, 3, -1);
            M2C_FIELD(temp_r3, s8 *, 0x201) = 3;
            M2C_FIELD(temp_r3, s8 *, 0x200) = 3;
            fn_80094D18(M2C_FIELD(temp_r3, s32 *, 0x32C), 0x24, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            fn_80094D18(temp_r3 + 0x330, 0x24, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            M2C_FIELD(temp_r3, s16 *, 0x360) = 0x24;
            M2C_FIELD(temp_r3, s16 *, 0x362) = 0x24;
            fn_80040EFC((s32) arg1, (s32) temp_r3);
            M2C_FIELD(temp_r3, u8 *, 0x3A1) = (u8) M2C_FIELD(temp_r3, u8 *, 0x3A0);
            fn_8003E69C((u32) (s8) M2C_FIELD(temp_r3, u8 *, 0x1FA), 2U, lbl_80388178);
            M2C_FIELD(temp_r3, u8 *, 0x3A0) = 2U;
            M2C_FIELD(temp_r3, f32 *, 0x250) = (f32) lbl_803881A0;
        }
    }
}
