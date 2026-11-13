#include "types.h"

M2C_UNK fn_6_C108(M2C_UNK, M2C_UNK, M2C_UNK *);     /* extern */
u64 fn_6_C1B8(s32, s32, M2C_UNK, M2C_UNK *);        /* extern */
f32 fn_6_C3CC(s32, s32, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK *); /* extern */
__declspec(section ".data") extern f32 lbl_6_rodata_790;
__declspec(section ".data") extern f32 lbl_6_rodata_794;
__declspec(section ".data") extern f32 lbl_6_rodata_798;
__declspec(section ".data") extern f32 lbl_6_rodata_79C;
__declspec(section ".data") extern f32 lbl_6_rodata_7A0;
__declspec(section ".data") extern f32 lbl_6_rodata_7A4;
__declspec(section ".data") extern f32 lbl_6_rodata_7A8;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_7C0;
__declspec(section ".data") extern f32 lbl_6_rodata_7C4;
__declspec(section ".data") extern f32 lbl_6_rodata_7C8;
__declspec(section ".data") extern f32 lbl_6_rodata_7CC;
__declspec(section ".data") extern f32 lbl_6_rodata_7F0;
__declspec(section ".data") extern f32 lbl_6_rodata_7F4;
__declspec(section ".data") extern f32 lbl_6_rodata_7F8;
__declspec(section ".data") extern f32 lbl_6_rodata_7FC;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_800;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_820;
__declspec(section ".data") extern f32 lbl_6_rodata_828;
__declspec(section ".data") extern f32 lbl_6_rodata_82C;
__declspec(section ".data") extern f32 lbl_6_rodata_830;
__declspec(section ".data") extern f32 lbl_6_rodata_834;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_838;
__declspec(section ".data") extern f32 lbl_6_rodata_840;
__declspec(section ".data") extern f32 lbl_6_rodata_844;
__declspec(section ".data") extern f32 lbl_6_rodata_848;
__declspec(section ".data") extern f32 lbl_6_rodata_84C;
__declspec(section ".data") extern f32 lbl_6_rodata_850;
__declspec(section ".data") extern f32 lbl_6_rodata_854;
__declspec(section ".data") extern f32 lbl_6_rodata_858;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_85C;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_864;
extern M2C_UNK lbl_802A2D0C;

void fn_6_DC70(void *arg0) {
    M2C_UNK sp14;
    M2C_UNK sp8;
    f32 *var_r3;
    f32 temp_f26;
    f32 temp_f26_2;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f2;
    s32 temp_r21;
    f32 temp_f2_3;
    f32 temp_f30;
    f32 temp_f31;
    f32 var_f1;
    s32 temp_r18;
    s32 temp_r18_2;
    f32 temp_f2_2;
    s32 temp_r21_2;
    s32 temp_r22;
    s32 temp_r22_2;
    s32 temp_r23;
    s32 temp_r24;
    s32 temp_r25;
    s32 temp_r26;
    s32 var_r19;
    s32 var_r20;
    s32 var_r20_2;
    s32 var_r21;
    u32 temp_ret;
    u8 temp_r0;

    M2C_FIELD((M2C_FIELD(M2C_FIELD(arg0, void **, 0x1D4), s32 *, 0x10) + (M2C_FIELD(arg0, s32 *, 0x98) * 0x10)), s8 *, 8) = 1;
    if ((s32) M2C_FIELD(arg0, s32 *, 0x88) == 1) {
        fn_801775E4();
        fn_8017703C(lbl_6_rodata_790, lbl_6_rodata_790, lbl_6_rodata_794, lbl_6_rodata_798, lbl_6_rodata_790, lbl_6_rodata_79C);
        fn_800A7134((s32) &lbl_6_rodata_79C, (s32) (u32) (u64) fn_80180218(0x2000U, lbl_6_rodata_7A0, lbl_6_rodata_7A4, lbl_6_rodata_7A8, ((s32)0), ((s32)0)), ((s32)0), ((s32)0));
        fn_800A7134((s32) &lbl_6_rodata_79C, (s32) (u32) fn_6_C1B8(0, 9, 0x280, &lbl_6_rodata_820), ((s32)0), ((s32)0));
        temp_r0 = M2C_FIELD(arg0, u8 *, 0x50);
        if ((s32) temp_r0 < 0x54) {
            if ((s32) temp_r0 < 0x52) {

            } else {
                fn_800A70F4((s32) &lbl_6_rodata_79C, ((s32)0));
                fn_800A719C(0x1B, 0x37);
                fn_800A6CF4(0x96U, M2C_BITWISE(f32, fn_8001C924((u32) (s8) M2C_FIELD(arg0, u8 *, 0x2FD))), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                temp_r25 = (s32) lbl_6_rodata_828;
                temp_r24 = (s32) lbl_6_rodata_82C;
                temp_f26 = lbl_6_rodata_834;
                temp_f27 = lbl_6_rodata_840;
  temp_f28 = lbl_6_rodata_844;
                 temp_r26 = fn_8001CAB4((s32) (s8) M2C_FIELD(arg0, u8 *, 0x2FD));
                temp_f29 = lbl_6_rodata_848;
                temp_f30 = lbl_6_rodata_850;
                var_r20 = 0;
                temp_f31 = lbl_6_rodata_830;
loop_18:
                if ((var_r20 < 6) && (var_r20 < (s8) M2C_FIELD(temp_r26, u8 *, 0x14))) {
                    temp_r18 = var_r20 + (s8) M2C_FIELD(arg0, u8 *, 0x140);
                    if (temp_r18 == (s32) M2C_FIELD(arg0, u8 *, 0x302)) {
                        fn_800A0FF0(0x10020082U, (u32) temp_r25, (u32) (s32) (((f32) var_r20 * lbl_6_rodata_834) + lbl_6_rodata_830), ((s32)0), ((s32)0), M2C_FIELD(arg0, f32 *, 0xB4), lbl_6_rodata_79C, lbl_6_rodata_79C, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    }
                    fn_801F7320((u32) &sp14, (u32) &lbl_6_rodata_838, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    temp_r23 = (s32) (((f32) var_r20 * temp_f26) + temp_f27);
                    fn_801F7320((u32) &sp14, (u32) &lbl_6_rodata_7C0, fn_6_C3CC(temp_r24, temp_r23, 0, 0, 0, &sp14), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    fn_800A719C((s32) (temp_f28 + (temp_f29 - (f32) fn_800A6FE8(&sp14))), temp_r23);
                    temp_r21 = 1 << temp_r18;
                    if (M2C_FIELD(temp_r26, u16 *, 0x64) & temp_r21) {
                        var_r3 = &lbl_6_rodata_79C;
                    } else {
                        var_r3 = &lbl_6_rodata_84C;
                    }
                    fn_800A7134((s32) var_r3, ((s32)0), ((s32)0), ((s32)0));
                    /* add `extern f32 fn_800A6738(s32);` at file scope if retail shows a bare `bl` with no conversion */
                    temp_ret = fn_800A6738(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    fn_800A7134(temp_ret, (s32) (u32) (u64) temp_ret, ((s32)0), ((s32)0));
                    var_r19 = 0;
                    temp_r22 = (s32) (temp_f30 + ((temp_f26 * (f32) var_r20) + temp_f31));
                    do {
                        if (M2C_FIELD(temp_r26 + ((((4 - var_r19) & ((s32) (-var_r19 | var_r19) >> 0x1F)) * 2) + 0x1A), M2C_UNK *, 0) & temp_r21) {
                            temp_f2 = (f32) var_r19;
                            fn_800A1160(var_r19 + 0x1002007C, (u32) (s32) ((lbl_6_rodata_858 * temp_f2) + lbl_6_rodata_854), (u32) temp_r22, ((s32)0), ((s32)0), lbl_6_rodata_79C, temp_f2, lbl_6_rodata_858, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                        }
                        var_r19 += 1;
                    } while (var_r19 < 4);
                    temp_r21_2 = temp_r18 + 0x22;
                    if ((s8) M2C_FIELD(temp_r21_2 + temp_r26, M2C_UNK *, 0) != 0) {
                        temp_f2_2 = (f32) var_r19;
                        fn_800A1160(var_r19 + 0x1002007C, (u32) (s32) ((lbl_6_rodata_858 * temp_f2_2) + lbl_6_rodata_854), (u32) temp_r22, ((s32)0), ((s32)0), lbl_6_rodata_79C, temp_f2_2, lbl_6_rodata_858, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                        if ((s8) M2C_FIELD(temp_r26 + temp_r21_2, M2C_UNK *, 0) >= 1) {
                            fn_800A719C((s32) ((lbl_6_rodata_858 * (f32) (var_r19 + 1)) + lbl_6_rodata_854), temp_r23);
                            fn_800A6738(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                        }
                    }
                    var_r20 += 1;
                    goto loop_18;
                }
                if (((u8) M2C_FIELD(arg0, u8 *, 0x50) != 0x53) && ((s32) M2C_FIELD(arg0, u8 *, 0x302) < (s8) M2C_FIELD(temp_r26, u8 *, 0x14))) {
                    fn_801F7320((u32) &sp14, (u32) &lbl_6_rodata_85C, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    fn_6_C108(0x1B, 0x15C, &sp14);
                }
            }
        }
        if ((s32) M2C_FIELD(arg0, u8 *, 0x50) != 0x53) {

        } else {
            temp_r18_2 = (s32) lbl_6_rodata_7C4;
            fn_800A1160(0x10020081U, (u32) temp_r18_2, (u32) (s32) lbl_6_rodata_7C8, ((s32)0), ((s32)0), lbl_6_rodata_79C, M2C_BITWISE(f32, (s32) lbl_6_rodata_7C4), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            fn_800A719C(temp_r18_2, (s32) lbl_6_rodata_7CC);
            if ((u8) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 1) {

            }
            fn_800A6CF4(0xB4U, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            temp_f2_3 = lbl_6_rodata_7F4 + (f32) (M2C_FIELD(arg0, u8 *, 0x303) * 0x24);
            var_f1 = M2C_BITWISE(f32, fn_800A1160(0x10020083U, (u32) (s32) lbl_6_rodata_7F0, (u32) (s32) (temp_f2_3 - lbl_6_rodata_7F8), (u32) &lbl_6_rodata_7F4, ((s32)0), M2C_FIELD(arg0, f32 *, 0xB4), temp_f2_3, lbl_6_rodata_7F4, M2C_BITWISE(f32, (s32) lbl_6_rodata_7F0), ((s32)0), ((s32)0), ((s32)0)));
            var_r20_2 = 0;
            temp_f26_2 = lbl_6_rodata_7F4;
            var_r21 = 0;
            temp_r22_2 = (s32) lbl_6_rodata_7FC;
            do {
                fn_801F7320((u32) &sp8, (u32) &lbl_6_rodata_800, var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                var_f1 = M2C_BITWISE(f32, fn_6_C1B8(temp_r22_2, (s32) (temp_f26_2 + (f32) var_r21), 0xD8, &sp8));
                var_r20_2 += 1;
                var_r21 += 0x24;
            } while (var_r20_2 < 3);
            fn_801F7320((u32) &sp14, (u32) &lbl_6_rodata_864, var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            fn_6_C108(0x1B, 0x155, &sp14);
        }
        fn_80177604();
    }
}
