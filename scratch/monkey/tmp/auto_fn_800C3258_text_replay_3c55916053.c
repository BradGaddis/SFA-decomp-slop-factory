#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802119D4;
__declspec(section ".data") extern M2C_UNK lbl_8025A4A8;
__declspec(section ".data") extern M2C_UNK lbl_8029A8B0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2D0C;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;
extern void *lbl_80386138;
extern s8 lbl_80386148;
extern const f32 lbl_80389140;
extern const f32 lbl_80389144;
extern const f32 lbl_80389148;
extern const f32 lbl_8038914C;
extern const f32 lbl_80389150;
extern const f32 lbl_80389154;
extern const f32 lbl_80389168;
extern const f32 lbl_8038916C;

void fn_800C3258(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    u8 sp_frame[80] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s32 *)(sp_frame - 0x10))
#define arg_sp14 (*(M2C_UNK *)(sp_frame - 0xC))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp58 (*(f32 *)(sp_frame + 0x38))
#define arg_sp5C (*(f32 *)(sp_frame + 0x3C))
#define arg_sp60 (*(f32 *)(sp_frame + 0x40))
#define arg_sp64 (*(f32 *)(sp_frame + 0x44))
#define arg_sp68 (*(s32 *)(sp_frame + 0x48))
#define arg_sp6C (*(s32 *)(sp_frame + 0x4C))
#define arg_sp70 (*(f32 *)(sp_frame + 0x50))
#define arg_sp74 (*(f32 *)(sp_frame + 0x54))
#define arg_sp78 (*(f32 *)(sp_frame + 0x58))
#define arg_sp7C (*(f32 *)(sp_frame + 0x5C))
#define arg_sp80 (*(s32 *)(sp_frame + 0x60))
#define arg_sp84 (*(s32 *)(sp_frame + 0x64))
#define arg_sp90 (*(s32 *)(sp_frame + 0x70))
#define arg_sp94 (*(s32 *)(sp_frame + 0x74))

    f32 temp_f1;
    f32 temp_f2;
    f32 var_f1;
    f32 var_f5;
    s16 temp_r3_3;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r5_2;
    s32 temp_r6;
    u16 temp_r5;
    u32 temp_r30;
    u32 temp_r3_2;
    u32 temp_r4_3;
    u32 temp_r4_4;
    u32 temp_ret;
    u32 temp_ret_3;
    u32 var_r4;
    u8 temp_r0_3;
    u8 *temp_r3;
    u8 *temp_ret_2;
    u8 *var_r3;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x54);
    if (temp_r0 != 1) {
        if (temp_r0 < 1) {
            if (temp_r0 < 0) {
                goto block_10;
            }
            if ((u32) M2C_FIELD(((u8 *)&lbl_8025A4A8 + (M2C_FIELD(arg0, s32 *, 0x58) * 0x14)), u32 *, 4) != 0U) {
                fn_801F7320((u32) &arg_sp14, (u32) &lbl_802119D4, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                lbl_80386148 = 1;
                fn_800C4AF0((s32) &arg_sp14);
                fn_800C53EC(M2C_FIELD(arg0, s32 *, 0xAC), 0);
                M2C_FIELD(arg0, s32 *, 0x54) = (s32) (M2C_FIELD(arg0, s32 *, 0x54) + 1);
                goto block_7;
            }
            fn_800C3824(arg0);
            M2C_FIELD(arg0, s32 *, 0x54) = 2;
            goto block_10;
        }
        goto block_10;
    }
block_7:
    if (fn_800C5468() == 0) {
        fn_800C3824(arg0);
        M2C_FIELD(arg0, s32 *, 0x54) = (s32) (M2C_FIELD(arg0, s32 *, 0x54) + 1);
block_10:
        fn_80195924(&arg_sp10);
        M2C_FIELD(arg0, s32 *, 0x60) = fn_80195A3C();
        if (M2C_FIELD(&lbl_8029A8B0, s32 *, 0x10) & 0x1000) {
            if ((s8) M2C_FIELD(arg0, u8 *, 0x6A) == 0) {
                if ((u32) M2C_FIELD(arg0, u32 *, 0x80) == 0U) {
                    if ((s32) M2C_FIELD(arg0, s32 *, 0x64) >= 0x1E) {
                        M2C_FIELD(arg0, u32 *, 0x80) = 1U;
                        M2C_FIELD(arg0, f32 *, 0x6C) = (f32) lbl_8038914C;
                        M2C_FIELD(arg0, f32 *, 0x70) = (f32) lbl_80389144;
                        M2C_FIELD(arg0, f32 *, 0x74) = (f32) lbl_80389144;
                        M2C_FIELD(arg0, s32 *, 0x8C) = fn_80195950();
                    }
                }
            }
        }
        temp_r3 = (u8 *)&lbl_8025A4A8 + (M2C_FIELD(arg0, s32 *, 0x58) * 0x14);
        temp_r0_2 = M2C_FIELD(temp_r3, s32 *, 0xC);
        if (temp_r0_2 != 0) {
            temp_r4 = M2C_FIELD(temp_r3, s32 *, 0x10);
            if ((s32) M2C_FIELD(arg0, s32 *, 0x60) >= (s32) (temp_r0_2 - temp_r4)) {
                if ((s8) M2C_FIELD(arg0, u8 *, 0x6A) == 0) {
                    if ((u32) M2C_FIELD(arg0, u32 *, 0x80) == 0U) {
                        if ((s32) M2C_FIELD(arg0, s32 *, 0x64) >= 0x1E) {
                            M2C_FIELD(arg0, u32 *, 0x80) = 1U;
                            M2C_FIELD(arg0, f32 *, 0x6C) = (f32) ((f32) temp_r4 / lbl_80389168);
                            M2C_FIELD(arg0, f32 *, 0x70) = (f32) lbl_80389144;
                            M2C_FIELD(arg0, f32 *, 0x74) = (f32) lbl_80389144;
                            M2C_FIELD(arg0, s32 *, 0x8C) = fn_80195950();
                        }
                    }
                }
            }
        }
        if (arg_sp10 == 2) {
            fn_801775E4();
            arg_sp50 = lbl_80389144;
            arg_sp48 = lbl_80389140;
            arg_sp54 = lbl_80389144;
            arg_sp40 = lbl_80389144;
            temp_r4_2 = M2C_FIELD(lbl_80386138, s32 *, 0x58) * 0x14;
            if ((u32) M2C_FIELD(((u8 *)&lbl_8025A4A8 + temp_r4_2), u32 *, 4) != 0U) {
                var_f5 = lbl_80389148;
            } else {
                var_f5 = lbl_8038914C;
            }
            var_f1 = lbl_80389140;
            temp_r5 = M2C_FIELD(((u8 *)&lbl_8025A4A8 + temp_r4_2), u16 *, 0xA);
            arg_sp94 = (s32) temp_r5;
            arg_sp90 = 0x43300000;
            arg_sp58 = lbl_80389154;
            arg_sp5C = lbl_80389150;
            arg_sp80 = 0x01020014;
            arg_sp60 = var_f1;
            arg_sp64 = var_f1;
            arg_sp44 = (lbl_80389150 - (f32) temp_r5) * var_f5;
            arg_sp68 = 0;
            arg_sp6C = 0;
            arg_sp70 = var_f1;
            arg_sp74 = var_f1;
            arg_sp78 = var_f1;
            if ((u32) M2C_FIELD(lbl_80386138, u32 *, 0x80) != 0U) {
                var_f1 -= M2C_FIELD(lbl_80386138, f32 *, 0x70);
            }
            arg_sp7C = var_f1;
            arg_sp84 = fn_80195A1C();
            fn_8016F89C((u32) &arg_sp40);
            if ((s8) M2C_FIELD(arg0, u8 *, 0x69) != 0) {
                fn_8009F818(M2C_FIELD(arg0, s32 *, 0xAC), 0);
                fn_800A90E0(((s32)0));
                temp_ret = fn_800A8E6C(0, 0x17C);
                temp_r3_2 = temp_ret;
                temp_r4_3 = (u32) (u64) temp_ret;
                if ((u32) M2C_FIELD(arg0, u32 *, 0x80) != 0U) {

                }
                fn_800A8E04((s32) temp_r3_2, (s32) temp_r4_3, ((s32)0), ((s32)0));
                if ((u32) M2C_FIELD(arg0, u32 *, 0x80) != 0U) {

                }
                fn_800A7134(((s32)0), ((s32)0), ((s32)0), ((s32)0));
                fn_800A8DF0(((s32)0), ((s32)0));
                fn_800A8D94(-1, 0);
                temp_r30 = (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU;
                fn_8009F818(M2C_FIELD(arg0, s32 *, 0xAC), 1);
                temp_ret_2 = (unsigned char *) (fn_800A9010(((s32)0), (s8) M2C_FIELD(arg0, u8 *, 0x69) - 1, (s32) temp_r30));
                var_r3 = temp_ret_2;
                var_r4 = (u32) (u64) temp_ret_2;
                if (var_r3 != NULL) {
                    temp_ret_3 = fn_800A7D78(0x280U, (u32) var_r3, 2U, (*( f32 *)(void *)&(temp_ret_2)), ((s32)0), ((s32)0));
                    var_r3 = (unsigned char *) (temp_ret_3);
                    var_r4 = (u32) (u64) temp_ret_3;
                }
                fn_800A8E04((s32) var_r3, (s32) var_r4, ((s32)0), ((s32)0));
                fn_800A7134(((s32)0), ((s32)0), ((s32)0), ((s32)0));
            }
            fn_80177604();
        }
        temp_r4_4 = M2C_FIELD(((u8 *)&lbl_8025A4A8 + (M2C_FIELD(arg0, s32 *, 0x58) * 0x14)), u32 *, 4);
        if (temp_r4_4 != 0U) {
            temp_r5_2 = (s8) M2C_FIELD(arg0, u8 *, 0x68) * 4;
            temp_r3_3 = M2C_FIELD(temp_r4_4 + temp_r5_2, M2C_UNK *, 0);
            ((s32)0);
            if ((f32) temp_r3_3 == lbl_80389144) {
                temp_r6 = M2C_FIELD(arg0, s32 *, 0x60) * 2;
                if (temp_r6 >= temp_r3_3) {
                    M2C_FIELD(arg0, s32 *, 0x5C) = (s32) (temp_r6 + M2C_FIELD((temp_r4_4 + temp_r5_2), s16 *, 2));
                    temp_r0_3 = M2C_FIELD(arg0, u8 *, 0x68) + 1;
                    M2C_FIELD(arg0, u8 *, 0x68) = temp_r0_3;
                    M2C_FIELD(arg0, u8 *, 0x69) = temp_r0_3;
                }
            }
        }
        if ((s8) M2C_FIELD(arg0, u8 *, 0x69) != 0) {
            if ((s32) M2C_FIELD(arg0, s32 *, 0x5C) < (s32) (M2C_FIELD(arg0, s32 *, 0x60) * 2)) {
                M2C_FIELD(arg0, u8 *, 0x69) = 0U;
            }
        }
        if (arg_sp10 == 2) {
            M2C_FIELD(arg0, u32 *, 0x84) = 0U;
            if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1)) {
                M2C_FIELD(arg0, s32 *, 0x64) = (s32) (M2C_FIELD(arg0, s32 *, 0x64) + 1);
            }
            goto block_50;
        }
        if ((u32) M2C_FIELD(arg0, u32 *, 0x84) == 0U) {
            fn_8003CFD0((u32) &lbl_802B2900, arg0);
            return;
        }
block_50:
        if ((s8) M2C_FIELD(arg0, u8 *, 0x6A) == 0) {
            if ((u32) M2C_FIELD(arg0, u32 *, 0x80) != 0U) {
                if (arg_sp10 != 3) {
                    temp_f2 = M2C_FIELD(arg0, f32 *, 0x74) + lbl_80385B08;
                    M2C_FIELD(arg0, f32 *, 0x74) = temp_f2;
                    temp_f1 = temp_f2 / M2C_FIELD(arg0, f32 *, 0x6C);
                    M2C_FIELD(arg0, f32 *, 0x70) = temp_f1;
                    ((s32)0);
                    if (temp_f1 == lbl_80389140) {
                        M2C_FIELD(arg0, f32 *, 0x70) = (f32) lbl_80389140;
                    }
                    fn_80195998(M2C_FIELD(arg0, s32 *, 0x8C) - (s32) (lbl_8038916C * M2C_FIELD(arg0, f32 *, 0x70)));
                    ((s32)0);
                    if (M2C_FIELD(arg0, f32 *, 0x74) == M2C_FIELD(arg0, f32 *, 0x6C)) {
                        fn_8019586C();
                    }
                }
            }
        }
    }
}
