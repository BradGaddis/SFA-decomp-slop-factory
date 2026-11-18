#include "types.h"
extern u32 spE8;

M2C_UNK fn_801818A4();                              /* extern */
extern f32 lbl_8038AC80;

u32 fn_80167BC0(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    f32 temp_f0;
    f32 temp_f10;
    f32 temp_f10_2;
    f32 temp_f10_3;
    f32 temp_f10_4;
    f32 temp_f10_5;
    f32 temp_f10_6;
    f32 temp_f12;
    f32 temp_f12_2;
    f32 temp_f12_3;
    f32 temp_f12_4;
    f32 temp_f13;
    f32 temp_f13_2;
    f32 temp_f13_3;
    f32 temp_f13_4;
    f32 temp_f13_5;
    f32 temp_f13_6;
    f32 temp_f13_7;
    f32 temp_f18;
    f32 temp_f19;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f21;
    f32 temp_f21_2;
    f32 temp_f21_3;
    f32 temp_f21_4;
    f32 temp_f21_5;
    f32 temp_f21_6;
    f32 temp_f21_7;
    f32 temp_f21_8;
    f32 temp_f22;
    f32 temp_f22_2;
    f32 temp_f22_3;
    f32 temp_f22_4;
    f32 temp_f22_5;
    f32 temp_f23;
    f32 temp_f23_2;
    f32 temp_f23_3;
    f32 temp_f24;
    f32 temp_f24_10;
    f32 temp_f24_2;
    f32 temp_f24_3;
    f32 temp_f24_4;
    f32 temp_f24_5;
    f32 temp_f24_6;
    f32 temp_f24_7;
    f32 temp_f24_8;
    f32 temp_f24_9;
    f32 temp_f25;
    f32 temp_f25_2;
    f32 temp_f25_3;
    f32 temp_f26;
    f32 temp_f26_2;
    f32 temp_f26_3;
    void *var_r24;
    f32 temp_f26_5;
    f32 temp_f26_6;
    f32 temp_f26_7;
    f32 temp_f27;
    f32 temp_f7;
    f32 temp_f8;
    u32 saved_reg_r27;
    f32 temp_f8_3;
    f32 temp_f8_4;
    f32 temp_f9;
    f32 temp_f9_2;
    f32 temp_f9_3;
    f32 temp_f9_4;
    s32 temp_r10;
    s32 temp_r10_2;
    s32 temp_r10_3;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 var_r9_3;
    s32 temp_r9_2;
    s32 var_ctr_2;
    s32 var_ctr_3;
    s32 var_ctr_4;
    s32 var_ctr_5;
    s32 var_ctr_6;
    s32 var_ctr_7;
    s32 var_ctr_8;
    s32 var_ctr_9;
    s32 var_r10;
    s32 var_r21;
    s32 var_r22;
    s32 var_r22_2;
    s32 var_r3;
    s32 var_r3_2;
    s32 var_r4;
    s32 var_r4_2;
    s32 var_r5;
    s32 var_r5_2;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r7;
    s32 var_r9;
    s32 var_r9_2;
    s32 temp_r3_3;
    u16 *var_r11;
    u16 temp_r8;
    u16 temp_r9;
    u16 temp_r9_10;
    u16 temp_r9_11;
    u16 temp_r9_3;
    u16 temp_r9_4;
    u16 temp_r9_5;
    u16 temp_r9_6;
    u16 temp_r9_7;
    u16 temp_r9_8;
    u16 temp_r9_9;
    u16 var_ctr;
    u16 var_r7_2;
    void *temp_r4;
    void *temp_r5;
    void *temp_r5_2;
    void *temp_r5_3;
    u8 *var_r11_2;
    u8 *var_r11_3;
    u8 *var_r11_4;
    u8 *var_r12;
    u8 *var_r12_2;
    u8 *var_r12_3;
    u8 *var_r12_4;
    f32 temp_f26_4;
    void *var_r25;
    void *var_r26;
    void *var_r27;
    u8 *var_r28;
    u8 *var_r29;
    u8 *var_r30;
    u8 *var_r31;

    u32 saved_reg_r24;
    u32 saved_reg_r25;
    u32 saved_reg_r26;
    f32 temp_f8_2;
    var_r24 = (void *) (saved_reg_r24);
    var_r25 = (void *) (saved_reg_r25);
    var_r26 = (void *) (saved_reg_r26);
    var_r27 = (void *) (saved_reg_r27);
    temp_r4 = M2C_FIELD(arg0, void **, 0x24);
    var_r31 = M2C_FIELD(arg0, void **, 0x60);
    var_r29 = M2C_FIELD(temp_r4, void **, 0x210);
    var_r28 = M2C_FIELD(temp_r4, void **, 0x218);
    if ((u16) M2C_FIELD(arg0, u16 *, 0x6C) == 0) {
        if ((s8) M2C_FIELD(temp_r4, u8 *, 9) == 0) {
            temp_r3 = fn_8017528C();
            var_r22 = temp_r3;
            M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s32 *, 0x220) = temp_r3;
            fn_80175298(var_r22 + (M2C_FIELD(arg0, u16 *, 0x64) * M2C_FIELD(arg0, u8 *, 0x67) * 4));
            fn_801818A4();
        } else {
            var_r22 = M2C_FIELD(temp_r4, s32 *, 0x220);
        }
        temp_r8 = M2C_FIELD(arg0, u16 *, 0x64);
        var_r3 = 0;
        var_r7 = -1;
        var_r6 = -1;
        var_r5 = -1;
        var_r4 = -1;
        *((s32 *) &var_ctr) = temp_r8;
        if ((s32) temp_r8) {
            do {
                temp_f13 = M2C_FIELD(var_r29, f32 *, 4);
                if (lbl_8038AC80 == temp_f13) {
                    if ((var_r3 == 0) || (var_r4 != (s32) M2C_FIELD(var_r28, u16 *, 0))) {
                        var_r4 = (s32) M2C_FIELD(var_r28, u16 *, 0);
                        var_r3 = 1;
                        var_r27 = M2C_FIELD(arg0, u8 **, 0x24) + ((var_r4 << 6) + 0x10);
                    }
                    M2C_FIELD(var_r22, f32 *, 0) = (f32) (M2C_FIELD(var_r27, f32 *, 0x30) + ((M2C_FIELD(var_r27, f32 *, 0x20) * M2C_FIELD(var_r31, f32 *, 8)) + ((M2C_FIELD(var_r27, f32 *, 0) * M2C_FIELD(var_r31, f32 *, 0)) + (M2C_FIELD(var_r27, f32 *, 0x10) * M2C_FIELD(var_r31, f32 *, 4)))));
                    M2C_FIELD(var_r22, f32 *, 4) = (f32) (M2C_FIELD(var_r27, f32 *, 0x34) + ((M2C_FIELD(var_r27, f32 *, 0x24) * M2C_FIELD(var_r31, f32 *, 8)) + ((M2C_FIELD(var_r27, f32 *, 4) * M2C_FIELD(var_r31, f32 *, 0)) + (M2C_FIELD(var_r27, f32 *, 0x14) * M2C_FIELD(var_r31, f32 *, 4)))));
                    M2C_FIELD(var_r22, f32 *, 8) = (f32) (M2C_FIELD(var_r27, f32 *, 0x38) + ((M2C_FIELD(var_r27, f32 *, 0x28) * M2C_FIELD(var_r31, f32 *, 8)) + ((M2C_FIELD(var_r27, f32 *, 8) * M2C_FIELD(var_r31, f32 *, 0)) + (M2C_FIELD(var_r27, f32 *, 0x18) * M2C_FIELD(var_r31, f32 *, 4)))));
                } else {
                    temp_f22 = M2C_FIELD(var_r29, f32 *, 8);
                    if (lbl_8038AC80 == temp_f22) {
                        if ((var_r3 == 0) || (var_r4 != (s32) M2C_FIELD(var_r28, u16 *, 0))) {
                            var_r4 = (s32) M2C_FIELD(var_r28, u16 *, 0);
                            var_r27 = M2C_FIELD(arg0, u8 **, 0x24) + ((var_r4 << 6) + 0x10);
                        }
                        if ((var_r3 <= 1) || (var_r5 != (s32) M2C_FIELD(var_r28, u16 *, 2))) {
                            var_r5 = (s32) M2C_FIELD(var_r28, u16 *, 2);
                            var_r3 = 2;
                            var_r26 = M2C_FIELD(arg0, u8 **, 0x24) + ((var_r5 << 6) + 0x10);
                        }
                        temp_f23 = M2C_FIELD(var_r31, f32 *, 4);
                        temp_f18 = M2C_FIELD(var_r31, f32 *, 0);
                        temp_f19 = M2C_FIELD(var_r31, f32 *, 8);
                        M2C_FIELD(var_r22, f32 *, 0) = (f32) ((M2C_FIELD(var_r29, f32 *, 0) * (M2C_FIELD(var_r27, f32 *, 0x30) + ((M2C_FIELD(var_r27, f32 *, 0x20) * temp_f19) + ((M2C_FIELD(var_r27, f32 *, 0) * temp_f18) + (M2C_FIELD(var_r27, f32 *, 0x10) * temp_f23))))) + (temp_f13 * (M2C_FIELD(var_r26, f32 *, 0x30) + ((M2C_FIELD(var_r26, f32 *, 0x20) * temp_f19) + ((M2C_FIELD(var_r26, f32 *, 0) * temp_f18) + (M2C_FIELD(var_r26, f32 *, 0x10) * temp_f23))))));
                        temp_f21 = M2C_FIELD(var_r31, f32 *, 4);
                        temp_f22_2 = M2C_FIELD(var_r31, f32 *, 0);
                        temp_f13_2 = M2C_FIELD(var_r31, f32 *, 8);
                        M2C_FIELD(var_r22, f32 *, 4) = (f32) ((M2C_FIELD(var_r29, f32 *, 0) * (M2C_FIELD(var_r27, f32 *, 0x34) + ((M2C_FIELD(var_r27, f32 *, 0x24) * temp_f13_2) + ((M2C_FIELD(var_r27, f32 *, 4) * temp_f22_2) + (M2C_FIELD(var_r27, f32 *, 0x14) * temp_f21))))) + (M2C_FIELD(var_r29, f32 *, 4) * (M2C_FIELD(var_r26, f32 *, 0x34) + ((M2C_FIELD(var_r26, f32 *, 0x24) * temp_f13_2) + ((M2C_FIELD(var_r26, f32 *, 4) * temp_f22_2) + (M2C_FIELD(var_r26, f32 *, 0x14) * temp_f21))))));
                        temp_f21_2 = M2C_FIELD(var_r31, f32 *, 4);
                        temp_f22_3 = M2C_FIELD(var_r31, f32 *, 0);
                        temp_f13_3 = M2C_FIELD(var_r31, f32 *, 8);
                        M2C_FIELD(var_r22, f32 *, 8) = (f32) ((M2C_FIELD(var_r29, f32 *, 0) * (M2C_FIELD(var_r27, f32 *, 0x38) + ((M2C_FIELD(var_r27, f32 *, 0x28) * temp_f13_3) + ((M2C_FIELD(var_r27, f32 *, 8) * temp_f22_3) + (M2C_FIELD(var_r27, f32 *, 0x18) * temp_f21_2))))) + (M2C_FIELD(var_r29, f32 *, 4) * (M2C_FIELD(var_r26, f32 *, 0x38) + ((M2C_FIELD(var_r26, f32 *, 0x28) * temp_f13_3) + ((M2C_FIELD(var_r26, f32 *, 8) * temp_f22_3) + (M2C_FIELD(var_r26, f32 *, 0x18) * temp_f21_2))))));
                    } else {
                        temp_f26 = M2C_FIELD(var_r29, f32 *, 0xC);
                        if (lbl_8038AC80 == temp_f26) {
                            if ((var_r3 == 0) || (var_r4 != (s32) M2C_FIELD(var_r28, u16 *, 0))) {
                                var_r4 = (s32) M2C_FIELD(var_r28, u16 *, 0);
                                var_r27 = M2C_FIELD(arg0, u8 **, 0x24) + ((var_r4 << 6) + 0x10);
                            }
                            if ((var_r3 <= 1) || (var_r5 != (s32) M2C_FIELD(var_r28, u16 *, 2))) {
                                var_r5 = (s32) M2C_FIELD(var_r28, u16 *, 2);
                                var_r26 = M2C_FIELD(arg0, u8 **, 0x24) + ((var_r5 << 6) + 0x10);
                            }
                            if ((var_r3 <= 2) || (var_r6 != (s32) M2C_FIELD(var_r28, u16 *, 4))) {
                                var_r6 = (s32) M2C_FIELD(var_r28, u16 *, 4);
                                var_r3 = 3;
                                var_r25 = M2C_FIELD(arg0, u8 **, 0x24) + ((var_r6 << 6) + 0x10);
                            }
                            temp_f25 = M2C_FIELD(var_r31, f32 *, 4);
                            temp_f26_2 = M2C_FIELD(var_r31, f32 *, 0);
                            temp_f27 = M2C_FIELD(var_r31, f32 *, 8);
                            M2C_FIELD(var_r22, f32 *, 0) = (f32) ((temp_f22 * (M2C_FIELD(var_r25, f32 *, 0x30) + ((M2C_FIELD(var_r25, f32 *, 0x20) * temp_f27) + ((M2C_FIELD(var_r25, f32 *, 0) * temp_f26_2) + (M2C_FIELD(var_r25, f32 *, 0x10) * temp_f25))))) + ((M2C_FIELD(var_r29, f32 *, 0) * (M2C_FIELD(var_r27, f32 *, 0x30) + ((M2C_FIELD(var_r27, f32 *, 0x20) * temp_f27) + ((M2C_FIELD(var_r27, f32 *, 0) * temp_f26_2) + (M2C_FIELD(var_r27, f32 *, 0x10) * temp_f25))))) + (temp_f13 * (M2C_FIELD(var_r26, f32 *, 0x30) + ((M2C_FIELD(var_r26, f32 *, 0x20) * temp_f27) + ((M2C_FIELD(var_r26, f32 *, 0) * temp_f26_2) + (M2C_FIELD(var_r26, f32 *, 0x10) * temp_f25)))))));
                            temp_f24 = M2C_FIELD(var_r31, f32 *, 4);
                            temp_f22_4 = M2C_FIELD(var_r31, f32 *, 0);
                            temp_f13_4 = M2C_FIELD(var_r31, f32 *, 8);
                            M2C_FIELD(var_r22, f32 *, 4) = (f32) ((M2C_FIELD(var_r29, f32 *, 8) * (M2C_FIELD(var_r25, f32 *, 0x34) + ((M2C_FIELD(var_r25, f32 *, 0x24) * temp_f13_4) + ((M2C_FIELD(var_r25, f32 *, 4) * temp_f22_4) + (M2C_FIELD(var_r25, f32 *, 0x14) * temp_f24))))) + ((M2C_FIELD(var_r29, f32 *, 0) * (M2C_FIELD(var_r27, f32 *, 0x34) + ((M2C_FIELD(var_r27, f32 *, 0x24) * temp_f13_4) + ((M2C_FIELD(var_r27, f32 *, 4) * temp_f22_4) + (M2C_FIELD(var_r27, f32 *, 0x14) * temp_f24))))) + (M2C_FIELD(var_r29, f32 *, 4) * (M2C_FIELD(var_r26, f32 *, 0x34) + ((M2C_FIELD(var_r26, f32 *, 0x24) * temp_f13_4) + ((M2C_FIELD(var_r26, f32 *, 4) * temp_f22_4) + (M2C_FIELD(var_r26, f32 *, 0x14) * temp_f24)))))));
                            temp_f24_2 = M2C_FIELD(var_r31, f32 *, 4);
                            temp_f22_5 = M2C_FIELD(var_r31, f32 *, 0);
                            temp_f13_5 = M2C_FIELD(var_r31, f32 *, 8);
                            M2C_FIELD(var_r22, f32 *, 8) = (f32) ((M2C_FIELD(var_r29, f32 *, 8) * (M2C_FIELD(var_r25, f32 *, 0x38) + ((M2C_FIELD(var_r25, f32 *, 0x28) * temp_f13_5) + ((M2C_FIELD(var_r25, f32 *, 8) * temp_f22_5) + (M2C_FIELD(var_r25, f32 *, 0x18) * temp_f24_2))))) + ((M2C_FIELD(var_r29, f32 *, 0) * (M2C_FIELD(var_r27, f32 *, 0x38) + ((M2C_FIELD(var_r27, f32 *, 0x28) * temp_f13_5) + ((M2C_FIELD(var_r27, f32 *, 8) * temp_f22_5) + (M2C_FIELD(var_r27, f32 *, 0x18) * temp_f24_2))))) + (M2C_FIELD(var_r29, f32 *, 4) * (M2C_FIELD(var_r26, f32 *, 0x38) + ((M2C_FIELD(var_r26, f32 *, 0x28) * temp_f13_5) + ((M2C_FIELD(var_r26, f32 *, 8) * temp_f22_5) + (M2C_FIELD(var_r26, f32 *, 0x18) * temp_f24_2)))))));
                        } else {
                            if ((var_r3 == 0) || (var_r4 != (s32) M2C_FIELD(var_r28, u16 *, 0))) {
                                var_r4 = (s32) M2C_FIELD(var_r28, u16 *, 0);
                                var_r27 = M2C_FIELD(arg0, u8 **, 0x24) + ((var_r4 << 6) + 0x10);
                            }
                            if ((var_r3 <= 1) || (var_r5 != (s32) M2C_FIELD(var_r28, u16 *, 2))) {
                                var_r5 = (s32) M2C_FIELD(var_r28, u16 *, 2);
                                var_r26 = M2C_FIELD(arg0, u8 **, 0x24) + ((var_r5 << 6) + 0x10);
                            }
                            if ((var_r3 <= 2) || (var_r6 != (s32) M2C_FIELD(var_r28, u16 *, 4))) {
                                var_r6 = (s32) M2C_FIELD(var_r28, u16 *, 4);
                                var_r25 = M2C_FIELD(arg0, u8 **, 0x24) + ((var_r6 << 6) + 0x10);
                            }
                            if ((var_r3 <= 3) || (var_r7 != (s32) M2C_FIELD(var_r28, u16 *, 6))) {
                                var_r7 = (s32) M2C_FIELD(var_r28, u16 *, 4);
                                var_r3 = 4;
                                var_r24 = M2C_FIELD(arg0, u8 **, 0x24) + ((var_r7 << 6) + 0x10);
                            }
                            temp_f23_2 = M2C_FIELD(var_r31, f32 *, 4);
                            temp_f24_3 = M2C_FIELD(var_r31, f32 *, 0);
                            temp_f25_2 = M2C_FIELD(var_r31, f32 *, 8);
                            M2C_FIELD(var_r22, f32 *, 0) = (f32) ((temp_f26 * (M2C_FIELD(var_r24, f32 *, 0x30) + ((M2C_FIELD(var_r24, f32 *, 0x20) * temp_f25_2) + ((M2C_FIELD(var_r24, f32 *, 0) * temp_f24_3) + (M2C_FIELD(var_r24, f32 *, 0x10) * temp_f23_2))))) + ((temp_f22 * (M2C_FIELD(var_r25, f32 *, 0x30) + ((M2C_FIELD(var_r25, f32 *, 0x20) * temp_f25_2) + ((M2C_FIELD(var_r25, f32 *, 0) * temp_f24_3) + (M2C_FIELD(var_r25, f32 *, 0x10) * temp_f23_2))))) + ((M2C_FIELD(var_r29, f32 *, 0) * (M2C_FIELD(var_r27, f32 *, 0x30) + ((M2C_FIELD(var_r27, f32 *, 0x20) * temp_f25_2) + ((M2C_FIELD(var_r27, f32 *, 0) * temp_f24_3) + (M2C_FIELD(var_r27, f32 *, 0x10) * temp_f23_2))))) + (temp_f13 * (M2C_FIELD(var_r26, f32 *, 0x30) + ((M2C_FIELD(var_r26, f32 *, 0x20) * temp_f25_2) + ((M2C_FIELD(var_r26, f32 *, 0) * temp_f24_3) + (M2C_FIELD(var_r26, f32 *, 0x10) * temp_f23_2))))))));
                            temp_f21_3 = M2C_FIELD(var_r31, f32 *, 4);
                            temp_f26_3 = M2C_FIELD(var_r31, f32 *, 0);
                            temp_f24_4 = M2C_FIELD(var_r31, f32 *, 8);
                            M2C_FIELD(var_r22, f32 *, 4) = (f32) ((M2C_FIELD(var_r29, f32 *, 0xC) * (M2C_FIELD(var_r24, f32 *, 0x34) + ((M2C_FIELD(var_r24, f32 *, 0x24) * temp_f24_4) + ((M2C_FIELD(var_r24, f32 *, 4) * temp_f26_3) + (M2C_FIELD(var_r24, f32 *, 0x14) * temp_f21_3))))) + ((M2C_FIELD(var_r29, f32 *, 8) * (M2C_FIELD(var_r25, f32 *, 0x34) + ((M2C_FIELD(var_r25, f32 *, 0x24) * temp_f24_4) + ((M2C_FIELD(var_r25, f32 *, 4) * temp_f26_3) + (M2C_FIELD(var_r25, f32 *, 0x14) * temp_f21_3))))) + ((M2C_FIELD(var_r29, f32 *, 0) * (M2C_FIELD(var_r27, f32 *, 0x34) + ((M2C_FIELD(var_r27, f32 *, 0x24) * temp_f24_4) + ((M2C_FIELD(var_r27, f32 *, 4) * temp_f26_3) + (M2C_FIELD(var_r27, f32 *, 0x14) * temp_f21_3))))) + (M2C_FIELD(var_r29, f32 *, 4) * (M2C_FIELD(var_r26, f32 *, 0x34) + ((M2C_FIELD(var_r26, f32 *, 0x24) * temp_f24_4) + ((M2C_FIELD(var_r26, f32 *, 4) * temp_f26_3) + (M2C_FIELD(var_r26, f32 *, 0x14) * temp_f21_3))))))));
                            temp_f21_4 = M2C_FIELD(var_r31, f32 *, 4);
                            temp_f26_4 = M2C_FIELD(var_r31, f32 *, 0);
                            temp_f24_5 = M2C_FIELD(var_r31, f32 *, 8);
                            M2C_FIELD(var_r22, f32 *, 8) = (f32) ((M2C_FIELD(var_r29, f32 *, 0xC) * (M2C_FIELD(var_r24, f32 *, 0x38) + ((M2C_FIELD(var_r24, f32 *, 0x28) * temp_f24_5) + ((M2C_FIELD(var_r24, f32 *, 8) * temp_f26_4) + (M2C_FIELD(var_r24, f32 *, 0x18) * temp_f21_4))))) + ((M2C_FIELD(var_r29, f32 *, 8) * (M2C_FIELD(var_r25, f32 *, 0x38) + ((M2C_FIELD(var_r25, f32 *, 0x28) * temp_f24_5) + ((M2C_FIELD(var_r25, f32 *, 8) * temp_f26_4) + (M2C_FIELD(var_r25, f32 *, 0x18) * temp_f21_4))))) + ((M2C_FIELD(var_r29, f32 *, 0) * (M2C_FIELD(var_r27, f32 *, 0x38) + ((M2C_FIELD(var_r27, f32 *, 0x28) * temp_f24_5) + ((M2C_FIELD(var_r27, f32 *, 8) * temp_f26_4) + (M2C_FIELD(var_r27, f32 *, 0x18) * temp_f21_4))))) + (M2C_FIELD(var_r29, f32 *, 4) * (M2C_FIELD(var_r26, f32 *, 0x38) + ((M2C_FIELD(var_r26, f32 *, 0x28) * temp_f24_5) + ((M2C_FIELD(var_r26, f32 *, 8) * temp_f26_4) + (M2C_FIELD(var_r26, f32 *, 0x18) * temp_f21_4))))))));
                        }
                    }
                }
                var_r31 += 0xC;
                var_r22 += 0xC;
                var_r28 += 8;
                var_r29 += 0x10;
                var_ctr -= 1;
            } while (var_ctr != 0);
        }
        temp_r5_2 = M2C_FIELD(arg0, void **, 0x24);
        return DCFlushRange((u32) M2C_FIELD(temp_r5_2, s32 *, 0x220), M2C_FIELD(arg0, u16 *, 0x64) * M2C_FIELD(arg0, u8 *, 0x67) * 4, (u32) temp_r5_2);
    }
    var_r30 = M2C_FIELD(arg0, void **, 0x68);
    if ((s8) M2C_FIELD(temp_r4, u8 *, 9) == 0) {
        /* add `extern f32 fn_8017528C(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_r3_2 = fn_8017528C();
        var_r22_2 = temp_r3_2;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s32 *, 0x220) = temp_r3_2;
        fn_80175298(var_r22_2 + (M2C_FIELD(arg0, u16 *, 0x64) * M2C_FIELD(arg0, u8 *, 0x67) * 4));
        fn_801818A4();
        temp_r3_3 = fn_8017528C();
        var_r21 = temp_r3_3;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s32 *, 0x228) = temp_r3_3;
        fn_80175298(var_r21 + (M2C_FIELD(arg0, u16 *, 0x6C) * M2C_FIELD(arg0, u8 *, 0x6F) * 4));
        fn_801818A4();
    } else {
        var_r22_2 = M2C_FIELD(temp_r4, s32 *, 0x220);
        var_r21 = M2C_FIELD(temp_r4, s32 *, 0x228);
    }
    var_r4_2 = -1;
    var_r7_2 = M2C_FIELD(arg0, u16 *, 0x64);
    var_r5_2 = -1;
    var_r6_2 = -1;
    var_r3_2 = -1;
loop_110:
    if ((s32) var_r7_2 != 0) {
        if (lbl_8038AC80 == M2C_FIELD(var_r29, f32 *, 4)) {
            temp_r9 = M2C_FIELD(var_r28, u16 *, 0);
            if (var_r6_2 != (s32) temp_r9) {
                var_r6_2 = (s32) temp_r9;
                var_r27 = M2C_FIELD(arg0, u8 **, 0x24) + ((temp_r9 << 6) + 0x10);
            }
            temp_r9_2 = var_r7_2 - 1;
            var_r11 = (unsigned short *) (var_r28 + 8);
            var_r12 = var_r29 + 0x10;
            var_r10 = 1;
            var_ctr_2 = temp_r9_2;
            if (temp_r9_2 != 0) {
loop_52:
                if ((lbl_8038AC80 == M2C_FIELD(var_r12, f32 *, 4)) && ((s32) *var_r11 == var_r6_2)) {
                    var_r10 += 1;
                    var_r11 += 8;
                    var_r12 += 0x10;
                    var_ctr_2 -= 1;
                    if (var_ctr_2 != 0) {
                        goto loop_52;
                    }
                }
            }
            var_ctr_3 = var_r10;
            if (var_r10 > 0) {
                do {
                    M2C_ERROR(/* unknown instruction: mtspr GQR0, $r0 */);
                    var_r7_2 -= 1;
                    M2C_ERROR(/* unknown instruction: ps_mul $f11, $f8, $f0 */);
                    temp_f10 = M2C_FIELD(var_r31, f32 *, 8);
                    M2C_ERROR(/* unknown instruction: ps_madd $f11, $f9, $f2, $f11 */);
                    temp_f12 = (M2C_FIELD(var_r31, f32 *, 4) * M2C_FIELD(var_r27, f32 *, 0x18)) + (M2C_FIELD(var_r31, f32 *, 0) * M2C_FIELD(var_r27, f32 *, 8));
                    var_r31 += 0xC;
                    M2C_ERROR(/* unknown instruction: ps_madd $f11, $f10, $f4, $f11 */);
                    M2C_ERROR(/* unknown instruction: ps_add $f11, $f0, $f11 */);
                    M2C_FIELD(var_r22_2, f32 *, 8) = (f32) (M2C_FIELD(var_r27, f32 *, 0x38) + ((temp_f10 * M2C_FIELD(var_r27, f32 *, 0x28)) + temp_f12));
                    var_r22_2 += 0xC;
                    M2C_ERROR(/* unknown instruction: ps_mul $f11, $f8, $f0 */);
                    temp_f10_2 = M2C_FIELD(var_r30, f32 *, 8);
                    M2C_ERROR(/* unknown instruction: ps_madd $f11, $f9, $f2, $f11 */);
                    temp_f12_2 = (M2C_FIELD(var_r30, f32 *, 4) * M2C_FIELD(var_r27, f32 *, 0x18)) + (M2C_FIELD(var_r30, f32 *, 0) * M2C_FIELD(var_r27, f32 *, 8));
                    var_r30 += 0xC;
                    M2C_ERROR(/* unknown instruction: ps_madd $f11, $f10, $f4, $f11 */);
                    M2C_FIELD(var_r21, f32 *, 8) = (f32) ((temp_f10_2 * M2C_FIELD(var_r27, f32 *, 0x28)) + temp_f12_2);
                    var_r21 += 0xC;
                    var_ctr_3 -= 1;
                } while (var_ctr_3 != 0);
            }
            var_r28 += var_r10 * 8;
            var_r29 += var_r10 * 0x10;
        } else if (lbl_8038AC80 == M2C_FIELD(var_r29, f32 *, 8)) {
            temp_r9_3 = M2C_FIELD(var_r28, u16 *, 0);
            if (var_r6_2 != (s32) temp_r9_3) {
                var_r6_2 = (s32) temp_r9_3;
                var_r27 = M2C_FIELD(arg0, u8 **, 0x24) + ((temp_r9_3 << 6) + 0x10);
            }
            temp_r9_4 = M2C_FIELD(var_r28, u16 *, 2);
            if (var_r5_2 != (s32) temp_r9_4) {
                var_r5_2 = (s32) temp_r9_4;
                var_r26 = M2C_FIELD(arg0, u8 **, 0x24) + ((temp_r9_4 << 6) + 0x10);
            }
            temp_r10 = var_r7_2 - 1;
            var_r11_2 = var_r28 + 8;
            var_r12_2 = var_r29 + 0x10;
            var_r9 = 1;
            var_ctr_4 = temp_r10;
            if (temp_r10 != 0) {
loop_64:
                if ((lbl_8038AC80 != M2C_FIELD(var_r12_2, f32 *, 4)) && (lbl_8038AC80 == M2C_FIELD(var_r12_2, f32 *, 8)) && ((s32) M2C_FIELD(var_r11_2, u16 *, 0) == var_r6_2) && ((s32) M2C_FIELD(var_r11_2, u16 *, 2) == var_r5_2)) {
                    var_r9 += 1;
                    var_r11_2 += 8;
                    var_r12_2 += 0x10;
                    var_ctr_4 -= 1;
                    if (var_ctr_4 != 0) {
                        goto loop_64;
                    }
                }
            }
            var_ctr_5 = var_r9;
            if (var_r9 > 0) {
                do {
                    M2C_ERROR(/* unknown instruction: mtspr GQR0, $r0 */);
                    temp_f8 = M2C_FIELD(var_r31, f32 *, 0);
                    var_r7_2 -= 1;
                    M2C_ERROR(/* unknown instruction: ps_mul $f11, $f8, $f0 */);
                    temp_f9 = M2C_FIELD(var_r31, f32 *, 4);
                    M2C_ERROR(/* unknown instruction: ps_madd $f11, $f9, $f2, $f11 */);
                    temp_f12_3 = (temp_f9 * M2C_FIELD(var_r27, f32 *, 0x18)) + (temp_f8 * M2C_FIELD(var_r27, f32 *, 8));
                    temp_f10_3 = M2C_FIELD(var_r31, f32 *, 8);
                    var_r31 += 0xC;
                    M2C_ERROR(/* unknown instruction: ps_madd $f11, $f10, $f4, $f11 */);
                    M2C_ERROR(/* unknown instruction: ps_add $f11, $f0, $f11 */);
                    M2C_ERROR(/* unknown instruction: ps_muls0 $f6, $f11, $f1 */);
                    M2C_ERROR(/* unknown instruction: ps_mul $f11, $f8, $f0 */);
                    M2C_ERROR(/* unknown instruction: ps_madd $f11, $f9, $f2, $f11 */);
                    M2C_ERROR(/* unknown instruction: ps_madd $f11, $f10, $f4, $f11 */);
                    M2C_ERROR(/* unknown instruction: ps_add $f11, $f0, $f11 */);
                    M2C_ERROR(/* unknown instruction: ps_madds0 $f11, $f11, $f1, $f6 */);
                    M2C_FIELD(var_r22_2, f32 *, 8) = (f32) (((M2C_FIELD(var_r26, f32 *, 0x38) + ((temp_f10_3 * M2C_FIELD(var_r26, f32 *, 0x28)) + ((temp_f9 * M2C_FIELD(var_r26, f32 *, 0x18)) + (temp_f8 * M2C_FIELD(var_r26, f32 *, 8))))) * M2C_FIELD(var_r29, f32 *, 4)) + ((M2C_FIELD(var_r27, f32 *, 0x38) + ((temp_f10_3 * M2C_FIELD(var_r27, f32 *, 0x28)) + temp_f12_3)) * M2C_FIELD(var_r29, f32 *, 0)));
                    var_r22_2 += 0xC;
                    temp_f8_2 = M2C_FIELD(var_r30, f32 *, 0);
                    M2C_ERROR(/* unknown instruction: ps_mul $f11, $f8, $f0 */);
                    temp_f9_2 = M2C_FIELD(var_r30, f32 *, 4);
                    M2C_ERROR(/* unknown instruction: ps_madd $f11, $f9, $f2, $f11 */);
                    temp_f12_4 = (temp_f9_2 * M2C_FIELD(var_r27, f32 *, 0x18)) + (temp_f8_2 * M2C_FIELD(var_r27, f32 *, 8));
                    temp_f10_4 = M2C_FIELD(var_r30, f32 *, 8);
                    var_r30 += 0xC;
                    M2C_ERROR(/* unknown instruction: ps_madd $f11, $f10, $f4, $f11 */);
                    M2C_ERROR(/* unknown instruction: ps_muls0 $f6, $f11, $f0 */);
                    temp_f7 = ((temp_f10_4 * M2C_FIELD(var_r27, f32 *, 0x28)) + temp_f12_4) * M2C_FIELD(var_r29, f32 *, 0);
                    M2C_ERROR(/* unknown instruction: ps_mul $f11, $f8, $f0 */);
                    temp_f0 = M2C_FIELD(var_r29, f32 *, 4);
                    var_r29 += 0x10;
                    M2C_ERROR(/* unknown instruction: ps_madd $f11, $f9, $f2, $f11 */);
                    M2C_ERROR(/* unknown instruction: ps_madd $f11, $f10, $f4, $f11 */);
                    M2C_ERROR(/* unknown instruction: ps_madds0 $f11, $f11, $f0, $f6 */);
                    M2C_FIELD(var_r21, f32 *, 8) = (f32) ((((temp_f10_4 * M2C_FIELD(var_r26, f32 *, 0x28)) + ((temp_f9_2 * M2C_FIELD(var_r26, f32 *, 0x18)) + (temp_f8_2 * M2C_FIELD(var_r26, f32 *, 8)))) * temp_f0) + temp_f7);
                    var_r21 += 0xC;
                    var_ctr_5 -= 1;
                } while (var_ctr_5 != 0);
            }
            var_r28 += var_r9 * 8;
        } else if (lbl_8038AC80 == M2C_FIELD(var_r29, f32 *, 0xC)) {
            temp_r9_5 = M2C_FIELD(var_r28, u16 *, 0);
            if (var_r6_2 != (s32) temp_r9_5) {
                var_r6_2 = (s32) temp_r9_5;
                var_r27 = M2C_FIELD(arg0, u8 **, 0x24) + ((temp_r9_5 << 6) + 0x10);
            }
            temp_r9_6 = M2C_FIELD(var_r28, u16 *, 2);
            if (var_r5_2 != (s32) temp_r9_6) {
                var_r5_2 = (s32) temp_r9_6;
                var_r26 = M2C_FIELD(arg0, u8 **, 0x24) + ((temp_r9_6 << 6) + 0x10);
            }
            temp_r9_7 = M2C_FIELD(var_r28, u16 *, 4);
            if (var_r4_2 != (s32) temp_r9_7) {
                var_r4_2 = (s32) temp_r9_7;
                var_r25 = M2C_FIELD(arg0, u8 **, 0x24) + ((temp_r9_7 << 6) + 0x10);
            }
            temp_r10_2 = var_r7_2 - 1;
            var_r11_3 = var_r28 + 8;
            var_r12_3 = var_r29 + 0x10;
            var_r9_2 = 1;
            var_ctr_6 = temp_r10_2;
            if (temp_r10_2 != 0) {
loop_80:
                if ((lbl_8038AC80 != M2C_FIELD(var_r12_3, f32 *, 4)) && (lbl_8038AC80 != M2C_FIELD(var_r12_3, f32 *, 8)) && (lbl_8038AC80 == M2C_FIELD(var_r12_3, f32 *, 0xC)) && ((s32) M2C_FIELD(var_r11_3, u16 *, 0) == var_r6_2) && ((s32) M2C_FIELD(var_r11_3, u16 *, 2) == var_r5_2) && ((s32) M2C_FIELD(var_r11_3, u16 *, 4) == var_r4_2)) {
                    var_r9_2 += 1;
                    var_r11_3 += 8;
                    var_r12_3 += 0x10;
                    var_ctr_6 -= 1;
                    if (var_ctr_6 != 0) {
                        goto loop_80;
                    }
                }
            }
            var_ctr_7 = var_r9_2;
            if (var_r9_2 > 0) {
                do {
                    M2C_ERROR(/* unknown instruction: mtspr GQR0, $r0 */);
                    temp_f8_3 = M2C_FIELD(var_r31, f32 *, 0);
                    M2C_ERROR(/* unknown instruction: ps_mul $f11, $f8, $f0 */);
                    temp_f9_3 = M2C_FIELD(var_r31, f32 *, 4);
                    M2C_ERROR(/* unknown instruction: ps_madd $f11, $f9, $f2, $f11 */);
                    temp_f10_5 = M2C_FIELD(var_r31, f32 *, 8);
                    M2C_ERROR(/* unknown instruction: ps_madd $f11, $f10, $f4, $f11 */);
                    M2C_ERROR(/* unknown instruction: ps_add $f11, $f0, $f11 */);
                    M2C_ERROR(/* unknown instruction: ps_muls0 $f6, $f11, $f0 */);
                    M2C_ERROR(/* unknown instruction: ps_mul $f11, $f8, $f0 */);
                    M2C_ERROR(/* unknown instruction: ps_madd $f11, $f9, $f2, $f11 */);
                    M2C_ERROR(/* unknown instruction: ps_madd $f11, $f10, $f4, $f11 */);
                    M2C_ERROR(/* unknown instruction: ps_add $f11, $f0, $f11 */);
                    M2C_ERROR(/* unknown instruction: ps_madds0 $f6, $f11, $f0, $f6 */);
                    M2C_ERROR(/* unknown instruction: ps_mul $f11, $f8, $f0 */);
                    M2C_ERROR(/* unknown instruction: ps_madd $f11, $f9, $f2, $f11 */);
                    M2C_ERROR(/* unknown instruction: ps_madd $f11, $f10, $f4, $f11 */);
                    M2C_ERROR(/* unknown instruction: ps_add $f11, $f0, $f11 */);
                    M2C_ERROR(/* unknown instruction: ps_madds0 $f11, $f11, $f0, $f6 */);
                    M2C_FIELD(var_r22_2, f32 *, 8) = (f32) (((M2C_FIELD(var_r25, f32 *, 0x38) + ((temp_f10_5 * M2C_FIELD(var_r25, f32 *, 0x28)) + ((temp_f9_3 * M2C_FIELD(var_r25, f32 *, 0x18)) + (temp_f8_3 * M2C_FIELD(var_r25, f32 *, 8))))) * M2C_FIELD(var_r29, f32 *, 8)) + (((M2C_FIELD(var_r26, f32 *, 0x38) + ((temp_f10_5 * M2C_FIELD(var_r26, f32 *, 0x28)) + ((temp_f9_3 * M2C_FIELD(var_r26, f32 *, 0x18)) + (temp_f8_3 * M2C_FIELD(var_r26, f32 *, 8))))) * M2C_FIELD(var_r29, f32 *, 4)) + ((M2C_FIELD(var_r27, f32 *, 0x38) + ((temp_f10_5 * M2C_FIELD(var_r27, f32 *, 0x28)) + ((temp_f9_3 * M2C_FIELD(var_r27, f32 *, 0x18)) + (temp_f8_3 * M2C_FIELD(var_r27, f32 *, 8))))) * M2C_FIELD(var_r29, f32 *, 0))));
                    temp_f8_4 = M2C_FIELD(var_r30, f32 *, 0);
                    M2C_ERROR(/* unknown instruction: ps_mul $f11, $f8, $f0 */);
                    temp_f9_4 = M2C_FIELD(var_r30, f32 *, 4);
                    M2C_ERROR(/* unknown instruction: ps_madd $f11, $f9, $f2, $f11 */);
                    temp_f10_6 = M2C_FIELD(var_r30, f32 *, 8);
                    M2C_ERROR(/* unknown instruction: ps_madd $f11, $f10, $f4, $f11 */);
                    M2C_ERROR(/* unknown instruction: ps_muls0 $f6, $f11, $f0 */);
                    M2C_ERROR(/* unknown instruction: ps_mul $f11, $f8, $f0 */);
                    M2C_ERROR(/* unknown instruction: ps_madd $f11, $f9, $f2, $f11 */);
                    M2C_ERROR(/* unknown instruction: ps_madd $f11, $f10, $f4, $f11 */);
                    M2C_ERROR(/* unknown instruction: ps_madds0 $f6, $f11, $f0, $f6 */);
                    M2C_ERROR(/* unknown instruction: ps_mul $f11, $f8, $f0 */);
                    M2C_ERROR(/* unknown instruction: ps_madd $f11, $f9, $f2, $f11 */);
                    M2C_ERROR(/* unknown instruction: ps_madd $f11, $f10, $f4, $f11 */);
                    M2C_ERROR(/* unknown instruction: ps_madds0 $f11, $f11, $f0, $f6 */);
                    M2C_FIELD(var_r21, f32 *, 8) = (f32) ((((temp_f10_6 * M2C_FIELD(var_r25, f32 *, 0x28)) + ((temp_f9_4 * M2C_FIELD(var_r25, f32 *, 0x18)) + (temp_f8_4 * M2C_FIELD(var_r25, f32 *, 8)))) * M2C_FIELD(var_r29, f32 *, 8)) + ((((temp_f10_6 * M2C_FIELD(var_r26, f32 *, 0x28)) + ((temp_f9_4 * M2C_FIELD(var_r26, f32 *, 0x18)) + (temp_f8_4 * M2C_FIELD(var_r26, f32 *, 8)))) * M2C_FIELD(var_r29, f32 *, 4)) + (((temp_f10_6 * M2C_FIELD(var_r27, f32 *, 0x28)) + ((temp_f9_4 * M2C_FIELD(var_r27, f32 *, 0x18)) + (temp_f8_4 * M2C_FIELD(var_r27, f32 *, 8)))) * M2C_FIELD(var_r29, f32 *, 0))));
                    var_r7_2 -= 1;
                    var_r31 += 0xC;
                    var_r22_2 += 0xC;
                    var_r30 += 0xC;
                    var_r21 += 0xC;
                    var_r29 += 0x10;
                    var_ctr_7 -= 1;
                } while (var_ctr_7 != 0);
            }
            var_r28 += var_r9_2 * 8;
        } else {
            temp_r9_8 = M2C_FIELD(var_r28, u16 *, 0);
            if (var_r6_2 != (s32) temp_r9_8) {
                var_r6_2 = (s32) temp_r9_8;
                var_r27 = M2C_FIELD(arg0, u8 **, 0x24) + ((temp_r9_8 << 6) + 0x10);
            }
            temp_r9_9 = M2C_FIELD(var_r28, u16 *, 2);
            if (var_r5_2 != (s32) temp_r9_9) {
                var_r5_2 = (s32) temp_r9_9;
                var_r26 = M2C_FIELD(arg0, u8 **, 0x24) + ((temp_r9_9 << 6) + 0x10);
            }
            temp_r9_10 = M2C_FIELD(var_r28, u16 *, 4);
            if (var_r4_2 != (s32) temp_r9_10) {
                var_r4_2 = (s32) temp_r9_10;
                var_r25 = M2C_FIELD(arg0, u8 **, 0x24) + ((temp_r9_10 << 6) + 0x10);
            }
            temp_r9_11 = M2C_FIELD(var_r28, u16 *, 6);
            if (var_r3_2 != (s32) temp_r9_11) {
                var_r3_2 = (s32) temp_r9_11;
                var_r24 = M2C_FIELD(arg0, u8 **, 0x24) + ((temp_r9_11 << 6) + 0x10);
            }
            temp_r10_3 = var_r7_2 - 1;
            var_r11_4 = var_r28 + 8;
            var_r12_4 = var_r29 + 0x10;
            var_r9_3 = 1;
            var_ctr_8 = temp_r10_3;
            if (temp_r10_3 != 0) {
loop_99:
                if ((lbl_8038AC80 != M2C_FIELD(var_r12_4, f32 *, 4)) && (lbl_8038AC80 != M2C_FIELD(var_r12_4, f32 *, 8)) && (lbl_8038AC80 != M2C_FIELD(var_r12_4, f32 *, 0xC)) && ((s32) M2C_FIELD(var_r11_4, u16 *, 0) == var_r6_2) && ((s32) M2C_FIELD(var_r11_4, u16 *, 2) == var_r5_2) && ((s32) M2C_FIELD(var_r11_4, u16 *, 4) == var_r4_2) && ((s32) M2C_FIELD(var_r11_4, u16 *, 6) == var_r3_2)) {
                    var_r9_3 += 1;
                    var_r11_4 += 8;
                    var_r12_4 += 0x10;
                    var_ctr_8 -= 1;
                    if (var_ctr_8 != 0) {
                        goto loop_99;
                    }
                }
            }
            var_ctr_9 = var_r9_3;
            if (var_r9_3 > 0) {
                do {
                    temp_f21_5 = M2C_FIELD(var_r31, f32 *, 4);
                    temp_f26_5 = M2C_FIELD(var_r31, f32 *, 0);
                    temp_f25_3 = M2C_FIELD(var_r31, f32 *, 8);
                    M2C_FIELD(var_r22_2, f32 *, 0) = (f32) ((M2C_FIELD(var_r29, f32 *, 0xC) * (M2C_FIELD(var_r24, f32 *, 0x30) + ((M2C_FIELD(var_r24, f32 *, 0x20) * temp_f25_3) + ((M2C_FIELD(var_r24, f32 *, 0) * temp_f26_5) + (M2C_FIELD(var_r24, f32 *, 0x10) * temp_f21_5))))) + ((M2C_FIELD(var_r29, f32 *, 8) * (M2C_FIELD(var_r25, f32 *, 0x30) + ((M2C_FIELD(var_r25, f32 *, 0x20) * temp_f25_3) + ((M2C_FIELD(var_r25, f32 *, 0) * temp_f26_5) + (M2C_FIELD(var_r25, f32 *, 0x10) * temp_f21_5))))) + ((M2C_FIELD(var_r29, f32 *, 0) * (M2C_FIELD(var_r27, f32 *, 0x30) + ((M2C_FIELD(var_r27, f32 *, 0x20) * temp_f25_3) + ((M2C_FIELD(var_r27, f32 *, 0) * temp_f26_5) + (M2C_FIELD(var_r27, f32 *, 0x10) * temp_f21_5))))) + (M2C_FIELD(var_r29, f32 *, 4) * (M2C_FIELD(var_r26, f32 *, 0x30) + ((M2C_FIELD(var_r26, f32 *, 0x20) * temp_f25_3) + ((M2C_FIELD(var_r26, f32 *, 0) * temp_f26_5) + (M2C_FIELD(var_r26, f32 *, 0x10) * temp_f21_5))))))));
                    temp_f20 = M2C_FIELD(var_r31, f32 *, 4);
                    temp_f26_6 = M2C_FIELD(var_r31, f32 *, 0);
                    temp_f24_6 = M2C_FIELD(var_r31, f32 *, 8);
                    M2C_FIELD(var_r22_2, f32 *, 4) = (f32) ((M2C_FIELD(var_r29, f32 *, 0xC) * (M2C_FIELD(var_r24, f32 *, 0x34) + ((M2C_FIELD(var_r24, f32 *, 0x24) * temp_f24_6) + ((M2C_FIELD(var_r24, f32 *, 4) * temp_f26_6) + (M2C_FIELD(var_r24, f32 *, 0x14) * temp_f20))))) + ((M2C_FIELD(var_r29, f32 *, 8) * (M2C_FIELD(var_r25, f32 *, 0x34) + ((M2C_FIELD(var_r25, f32 *, 0x24) * temp_f24_6) + ((M2C_FIELD(var_r25, f32 *, 4) * temp_f26_6) + (M2C_FIELD(var_r25, f32 *, 0x14) * temp_f20))))) + ((M2C_FIELD(var_r29, f32 *, 0) * (M2C_FIELD(var_r27, f32 *, 0x34) + ((M2C_FIELD(var_r27, f32 *, 0x24) * temp_f24_6) + ((M2C_FIELD(var_r27, f32 *, 4) * temp_f26_6) + (M2C_FIELD(var_r27, f32 *, 0x14) * temp_f20))))) + (M2C_FIELD(var_r29, f32 *, 4) * (M2C_FIELD(var_r26, f32 *, 0x34) + ((M2C_FIELD(var_r26, f32 *, 0x24) * temp_f24_6) + ((M2C_FIELD(var_r26, f32 *, 4) * temp_f26_6) + (M2C_FIELD(var_r26, f32 *, 0x14) * temp_f20))))))));
                    temp_f20_2 = M2C_FIELD(var_r31, f32 *, 4);
                    temp_f26_7 = M2C_FIELD(var_r31, f32 *, 0);
                    temp_f24_7 = M2C_FIELD(var_r31, f32 *, 8);
                    M2C_FIELD(var_r22_2, f32 *, 8) = (f32) ((M2C_FIELD(var_r29, f32 *, 0xC) * (M2C_FIELD(var_r24, f32 *, 0x38) + ((M2C_FIELD(var_r24, f32 *, 0x28) * temp_f24_7) + ((M2C_FIELD(var_r24, f32 *, 8) * temp_f26_7) + (M2C_FIELD(var_r24, f32 *, 0x18) * temp_f20_2))))) + ((M2C_FIELD(var_r29, f32 *, 8) * (M2C_FIELD(var_r25, f32 *, 0x38) + ((M2C_FIELD(var_r25, f32 *, 0x28) * temp_f24_7) + ((M2C_FIELD(var_r25, f32 *, 8) * temp_f26_7) + (M2C_FIELD(var_r25, f32 *, 0x18) * temp_f20_2))))) + ((M2C_FIELD(var_r29, f32 *, 0) * (M2C_FIELD(var_r27, f32 *, 0x38) + ((M2C_FIELD(var_r27, f32 *, 0x28) * temp_f24_7) + ((M2C_FIELD(var_r27, f32 *, 8) * temp_f26_7) + (M2C_FIELD(var_r27, f32 *, 0x18) * temp_f20_2))))) + (M2C_FIELD(var_r29, f32 *, 4) * (M2C_FIELD(var_r26, f32 *, 0x38) + ((M2C_FIELD(var_r26, f32 *, 0x28) * temp_f24_7) + ((M2C_FIELD(var_r26, f32 *, 8) * temp_f26_7) + (M2C_FIELD(var_r26, f32 *, 0x18) * temp_f20_2))))))));
                    temp_f21_6 = M2C_FIELD(var_r30, f32 *, 4);
                    temp_f23_3 = M2C_FIELD(var_r30, f32 *, 0);
                    temp_f24_8 = M2C_FIELD(var_r30, f32 *, 8);
                    M2C_FIELD(var_r21, f32 *, 0) = (f32) ((M2C_FIELD(var_r29, f32 *, 0xC) * ((M2C_FIELD(var_r24, f32 *, 0x20) * temp_f24_8) + ((M2C_FIELD(var_r24, f32 *, 0) * temp_f23_3) + (M2C_FIELD(var_r24, f32 *, 0x10) * temp_f21_6)))) + ((M2C_FIELD(var_r29, f32 *, 8) * ((M2C_FIELD(var_r25, f32 *, 0x20) * temp_f24_8) + ((M2C_FIELD(var_r25, f32 *, 0) * temp_f23_3) + (M2C_FIELD(var_r25, f32 *, 0x10) * temp_f21_6)))) + ((M2C_FIELD(var_r29, f32 *, 0) * ((M2C_FIELD(var_r27, f32 *, 0x20) * temp_f24_8) + ((M2C_FIELD(var_r27, f32 *, 0) * temp_f23_3) + (M2C_FIELD(var_r27, f32 *, 0x10) * temp_f21_6)))) + (M2C_FIELD(var_r29, f32 *, 4) * ((M2C_FIELD(var_r26, f32 *, 0x20) * temp_f24_8) + ((M2C_FIELD(var_r26, f32 *, 0) * temp_f23_3) + (M2C_FIELD(var_r26, f32 *, 0x10) * temp_f21_6)))))));
                    temp_f21_7 = M2C_FIELD(var_r30, f32 *, 4);
                    temp_f24_9 = M2C_FIELD(var_r30, f32 *, 0);
                    temp_f13_6 = M2C_FIELD(var_r30, f32 *, 8);
                    M2C_FIELD(var_r21, f32 *, 4) = (f32) ((M2C_FIELD(var_r29, f32 *, 0xC) * ((M2C_FIELD(var_r24, f32 *, 0x24) * temp_f13_6) + ((M2C_FIELD(var_r24, f32 *, 4) * temp_f24_9) + (M2C_FIELD(var_r24, f32 *, 0x14) * temp_f21_7)))) + ((M2C_FIELD(var_r29, f32 *, 8) * ((M2C_FIELD(var_r25, f32 *, 0x24) * temp_f13_6) + ((M2C_FIELD(var_r25, f32 *, 4) * temp_f24_9) + (M2C_FIELD(var_r25, f32 *, 0x14) * temp_f21_7)))) + ((M2C_FIELD(var_r29, f32 *, 0) * ((M2C_FIELD(var_r27, f32 *, 0x24) * temp_f13_6) + ((M2C_FIELD(var_r27, f32 *, 4) * temp_f24_9) + (M2C_FIELD(var_r27, f32 *, 0x14) * temp_f21_7)))) + (M2C_FIELD(var_r29, f32 *, 4) * ((M2C_FIELD(var_r26, f32 *, 0x24) * temp_f13_6) + ((M2C_FIELD(var_r26, f32 *, 4) * temp_f24_9) + (M2C_FIELD(var_r26, f32 *, 0x14) * temp_f21_7)))))));
                    temp_f21_8 = M2C_FIELD(var_r30, f32 *, 4);
                    temp_f24_10 = M2C_FIELD(var_r30, f32 *, 0);
                    temp_f13_7 = M2C_FIELD(var_r30, f32 *, 8);
                    M2C_FIELD(var_r21, f32 *, 8) = (f32) ((M2C_FIELD(var_r29, f32 *, 0xC) * ((M2C_FIELD(var_r24, f32 *, 0x28) * temp_f13_7) + ((M2C_FIELD(var_r24, f32 *, 8) * temp_f24_10) + (M2C_FIELD(var_r24, f32 *, 0x18) * temp_f21_8)))) + ((M2C_FIELD(var_r29, f32 *, 8) * ((M2C_FIELD(var_r25, f32 *, 0x28) * temp_f13_7) + ((M2C_FIELD(var_r25, f32 *, 8) * temp_f24_10) + (M2C_FIELD(var_r25, f32 *, 0x18) * temp_f21_8)))) + ((M2C_FIELD(var_r29, f32 *, 0) * ((M2C_FIELD(var_r27, f32 *, 0x28) * temp_f13_7) + ((M2C_FIELD(var_r27, f32 *, 8) * temp_f24_10) + (M2C_FIELD(var_r27, f32 *, 0x18) * temp_f21_8)))) + (M2C_FIELD(var_r29, f32 *, 4) * ((M2C_FIELD(var_r26, f32 *, 0x28) * temp_f13_7) + ((M2C_FIELD(var_r26, f32 *, 8) * temp_f24_10) + (M2C_FIELD(var_r26, f32 *, 0x18) * temp_f21_8)))))));
                    var_r7_2 -= 1;
                    var_r31 += 0xC;
                    var_r22_2 += 0xC;
                    var_r30 += 0xC;
                    var_r21 += 0xC;
                    var_r29 += 0x10;
                    var_ctr_9 -= 1;
                } while (var_ctr_9 != 0);
            }
            var_r28 += var_r9_3 * 8;
        }
        goto loop_110;
    }
    temp_r5_3 = M2C_FIELD(arg0, void **, 0x24);
    DCFlushRange((u32) M2C_FIELD(temp_r5_3, s32 *, 0x220), M2C_FIELD(arg0, u16 *, 0x64) * M2C_FIELD(arg0, u8 *, 0x67) * 4, (u32) temp_r5_3);
    temp_r5 = M2C_FIELD(arg0, void **, 0x24);
    return DCFlushRange((u32) M2C_FIELD(temp_r5, s32 *, 0x228), M2C_FIELD(arg0, u16 *, 0x6C) * M2C_FIELD(arg0, u8 *, 0x6F) * 4, (u32) temp_r5);
}
