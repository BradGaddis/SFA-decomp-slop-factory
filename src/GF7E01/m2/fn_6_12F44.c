#include "types.h"

M2C_UNK fn_6_C108(s32, s32, M2C_UNK *);             /* extern */
u64 fn_6_C1B8(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK *); /* extern */
M2C_UNK fn_6_C3CC(s32, s32, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK *); /* extern */
__declspec(section ".data") extern f32 lbl_6_rodata_A00;
__declspec(section ".data") extern f32 lbl_6_rodata_AD0;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_BA0;
__declspec(section ".data") extern f32 lbl_6_rodata_BA8;
__declspec(section ".data") extern f32 lbl_6_rodata_BB0;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_BB4;
__declspec(section ".data") extern f32 lbl_6_rodata_BB8;
__declspec(section ".data") extern f32 lbl_6_rodata_BBC;
__declspec(section ".data") extern f32 lbl_6_rodata_BC0;
__declspec(section ".data") extern f32 lbl_6_rodata_BC4;
__declspec(section ".data") extern f32 lbl_6_rodata_BC8;
__declspec(section ".data") extern f32 lbl_6_rodata_BCC;
__declspec(section ".data") extern f32 lbl_6_rodata_BD4;
__declspec(section ".data") extern f32 lbl_6_rodata_BD8;
__declspec(section ".data") extern f32 lbl_6_rodata_BE0;
__declspec(section ".data") extern f32 lbl_6_rodata_BE4;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_BE8;
__declspec(section ".data") extern f32 lbl_6_rodata_BF0;
__declspec(section ".data") extern f32 lbl_6_rodata_BF4;
__declspec(section ".data") extern f32 lbl_6_rodata_BFC;
__declspec(section ".data") extern f32 lbl_6_rodata_C00;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_C04;
__declspec(section ".data") extern f32 lbl_6_rodata_C10;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_C14;
__declspec(section ".data") extern f32 lbl_6_rodata_C1C;
extern M2C_UNK lbl_802A2D0C;

void fn_6_12F44(void *arg0, s32 arg2, s32 arg3) {
    M2C_UNK __attribute__((aligned(16))) sp8;
    s32 temp_r27;
    s32 temp_r27_2;
    s32 temp_r27_3;
    s32 temp_r29;
    s32 temp_r29_2;
    s32 temp_r30;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r4;
    s32 var_r27;
    s32 var_r28;
    s32 var_r28_2;
    s32 var_r28_3;
    u32 temp_r4_2;
    u8 temp_r0;
    u8 temp_r0_2;

    fn_800A8E04((s32) arg0, (s32) &lbl_6_rodata_A00, arg2, arg3);
    fn_800A8E04((s32) &lbl_6_rodata_A00, (s32) (u32) fn_6_C1B8(0, 9, 0x280, &lbl_6_rodata_BA0));
    temp_r0 = M2C_FIELD(arg0, u8 *, 0x50);
    if ((s32) temp_r0 < 0x7A) {
        if ((s32) temp_r0 < 0x78) {

        } else {
            fn_800A70F4((s32) &lbl_6_rodata_AD0, (s32) &lbl_6_rodata_BA8);
            var_r28 = 0;
loop_5:
            if ((var_r28 < 5) && ((s32) (var_r28 + (s8) M2C_FIELD(arg0, u8 *, 0x159)) < fn_8001CC7C())) {
                fn_800A719C(((var_r28 + 1) * 0x65) + 0x14, 0x39);
                fn_800A6CF4(0x60U, M2C_BITWISE(f32, fn_8001C924(var_r28 + (s8) M2C_FIELD(arg0, u8 *, 0x159))));
                var_r28 += 1;
                goto loop_5;
            }
            var_r28_2 = 0;
loop_9:
            if ((var_r28_2 < 9) && ((s32) (var_r28_2 + (s8) M2C_FIELD(arg0, u8 *, 0x15A)) < fn_8001CC7C())) {
                fn_800A719C(0x14, ((var_r28_2 + 1) * 0x24) + 0x39);
                fn_800A6CF4(0x60U, M2C_BITWISE(f32, fn_8001C924(var_r28_2 + (s8) M2C_FIELD(arg0, u8 *, 0x15A))));
                var_r28_2 += 1;
                goto loop_9;
            }
            fn_800A70F4((s32) &lbl_6_rodata_A00);
            var_r27 = 0;
loop_12:
            if ((s32) (var_r27 + (s8) M2C_FIELD(arg0, u8 *, 0x15A)) < fn_8001CC7C()) {
                var_r28_3 = 0;
                temp_r3 = (var_r27 + 1) * 0x24;
loop_14:
                temp_r4 = var_r28_3 + (s8) M2C_FIELD(arg0, u8 *, 0x159);
                if (temp_r4 < fn_8001CC7C()) {
                    temp_r3_2 = var_r27 + (s8) M2C_FIELD(arg0, u8 *, 0x15A);
                    if (temp_r4 == temp_r3_2) {
                        fn_800A1160(0x10020093U, ((var_r28_3 + 1) * 0x65) + 0x14, temp_r3 + 0x34, 0x10020000U, lbl_6_rodata_BB0);
                    } else {
                        fn_801F7320((u32) &sp8, (u32) &lbl_6_rodata_BB4, M2C_BITWISE(f32, fn_8001CAB4(temp_r3_2)));
                        fn_800A719C((s32) (((f32) (((var_r28_3 + 2) * 0x65) + 0x14) - (f32) fn_800A6FE8(&sp8)) - lbl_6_rodata_BB8), temp_r3 + 0x39);
                        fn_800A6738();
                    }
                    var_r28_3 += 1;
                    if (var_r28_3 < 5) {
                        goto loop_14;
                    }
                }
                var_r27 += 1;
                if (var_r27 < 9) {
                    goto loop_12;
                }
            }
            if (fn_8001CC7C() != 0) {
                fn_800A1160(0x10020093U, 0x14U, 0x34U, lbl_6_rodata_A00);
                temp_r0_2 = M2C_FIELD(arg0, u8 *, 0x159);
                fn_800A1160(0x10003A17U, ((((s8) M2C_FIELD(arg0, u8 *, 0x157) - (s8) temp_r0_2) + 1) * 0x65) + 0x10, ((((s8) M2C_FIELD(arg0, u8 *, 0x158) - (s8) M2C_FIELD(arg0, u8 *, 0x15A)) + 1) * 0x24) + 0x33, (u32) (s8) temp_r0_2, M2C_FIELD(arg0, f32 *, 0xB4));
            }
        }
    }
    if ((s32) M2C_FIELD(arg0, u8 *, 0x50) != 0x79) {
        return;
    }
    temp_r4_2 = (u32) (u64) fn_800A1160(0x1002008EU, (u32) (s32) lbl_6_rodata_BBC, (u32) (s32) lbl_6_rodata_BC0, lbl_6_rodata_A00, M2C_BITWISE(f32, (s32) lbl_6_rodata_BBC));
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) != 2) {
        if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) < 2) {
            if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) < 1) {
                return;
            }
            fn_800A8DF0((s32) &lbl_6_rodata_A00, (s32) temp_r4_2);
            temp_r27 = (s32) lbl_6_rodata_BC8;
            fn_800A719C((s32) lbl_6_rodata_BC4, temp_r27);
            fn_800A6CF4(0x94U, M2C_BITWISE(f32, fn_8001C924((u32) (s8) M2C_FIELD(arg0, u8 *, 0x158))));
            fn_800A719C((s32) lbl_6_rodata_BCC, temp_r27);
            fn_800A6738();
            fn_800A719C((s32) lbl_6_rodata_BD4, temp_r27);
            fn_800A6CF4(0x94U, M2C_BITWISE(f32, fn_8001C924((u32) (s8) M2C_FIELD(arg0, u8 *, 0x157))));
            fn_800A719C((s32) lbl_6_rodata_BD8, temp_r27);
            fn_800A6738();
            temp_r29 = (s32) lbl_6_rodata_BE4;
            fn_6_C108((s32) lbl_6_rodata_BE0, temp_r29, &lbl_6_rodata_BE8);
            fn_801F7320((u32) &sp8, (u32) &lbl_6_rodata_BB4, M2C_BITWISE(f32, fn_8001CAB4((s32) (s8) M2C_FIELD(arg0, u8 *, 0x158))));
            fn_800A719C((s32) (lbl_6_rodata_BF0 - (f32) fn_800A6FE8(&sp8)), temp_r29);
            fn_800A6738();
            temp_r30 = (s32) lbl_6_rodata_BF4;
            fn_800A719C(temp_r30, temp_r29);
            fn_800A6738();
            temp_r29_2 = (s32) lbl_6_rodata_C00;
            fn_6_C108((s32) lbl_6_rodata_BFC, temp_r29_2, &lbl_6_rodata_C04);
            fn_801F7320((u32) &sp8, (u32) &lbl_6_rodata_BB4, M2C_BITWISE(f32, fn_8001CAB4((s32) (s8) M2C_FIELD(arg0, u8 *, 0x157))));
            fn_800A719C((s32) (lbl_6_rodata_BF0 - (f32) fn_800A6FE8(&sp8)), temp_r29_2);
            fn_800A6738();
            fn_800A719C(temp_r30, temp_r29_2);
            fn_800A6738();
        }
    } else {
        fn_800A70F4((s32) &lbl_6_rodata_A00, (s32) temp_r4_2);
        fn_800A8DF0((s32) &lbl_6_rodata_A00);
        temp_r27_2 = (s32) lbl_6_rodata_BC8;
        fn_800A719C((s32) lbl_6_rodata_BC4, temp_r27_2);
        fn_800A6CF4(0x94U, M2C_BITWISE(f32, fn_8001C924((u32) (s8) M2C_FIELD(arg0, u8 *, 0x158))));
        fn_800A719C((s32) lbl_6_rodata_BCC, temp_r27_2);
        fn_800A6738();
        fn_800A719C((s32) lbl_6_rodata_BD4, temp_r27_2);
        fn_800A6CF4(0x94U, M2C_BITWISE(f32, fn_8001C924((u32) (s8) M2C_FIELD(arg0, u8 *, 0x157))));
        temp_r27_3 = (s32) lbl_6_rodata_BE4;
        fn_6_C3CC((s32) lbl_6_rodata_C10, temp_r27_3, 0, 0xC, 0, &lbl_6_rodata_C14);
        fn_801F7320((u32) &sp8, (u32) &lbl_6_rodata_BB4, M2C_BITWISE(f32, fn_8001CAB4((s32) (s8) M2C_FIELD(arg0, u8 *, 0x158))));
        fn_800A719C((s32) (lbl_6_rodata_C1C - (f32) fn_800A6FE8(&sp8)), temp_r27_3);
        fn_800A6738();
        fn_801F7320((u32) &sp8, (u32) &lbl_6_rodata_BB4, M2C_BITWISE(f32, fn_8001CAB4((s32) (s8) M2C_FIELD(arg0, u8 *, 0x157))));
        fn_800A719C((s32) (lbl_6_rodata_C1C - (f32) fn_800A6FE8(&sp8)), (s32) lbl_6_rodata_C00);
        fn_800A6738();
    }
}