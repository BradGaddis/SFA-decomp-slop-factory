void fn_8_4F650(u8 * __restrict arg0, void * __restrict arg1, void * __restrict arg2) {
    u8 *self = arg0;
    s32 sp44;
    s32 sp40;
    s32 sp3C;
    s32 sp38;
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f10;
    f32 temp_f11;
    f32 temp_f12;
    f32 temp_f13;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f7_3;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f9;
    f32 temp_f9_2;
    s32 *var_r14;
    s32 temp_r14;
    s32 temp_r14_2;
    s32 temp_r14_3;
    s32 temp_r3_7;
    s32 temp_r4;
    s32 var_r16;
    s32 var_r28;
    void **temp_r3_10;
    void **temp_r3_11;
    void **temp_r3_12;
    void **temp_r3_3;
    void **temp_r3_4;
    void **temp_r3_5;
    void **temp_r3_6;
    void **temp_r3_8;
    void **temp_r3_9;
    void *temp_r21;
    void *temp_r22;
    void *temp_r29;
    void *temp_r3;
    void *temp_r3_2;
    void *var_r14_2;
    void *temp_r5;

    if (((u8) M2C_FIELD(self, u8 *, 0x99) != 0) && ((u8) M2C_FIELD(self, u8 *, 0x9A) == 0)) {
        M2C_FIELD(self, s32 *, 0x9C) = (s32) (M2C_FIELD(self, s32 *, 0x9C) + 1);
    }
    var_r14 = M2C_FIELD(self, s32 **, 4);
    if (var_r14 == NULL) {
        u8 * self_b______ = arg0;
        var_r14 = M2C_FIELD(self_b______, s32 **, 0);
    }
    if (var_r14 != NULL) {
        u8 * self_b_____ = arg0;
        if ((s8) M2C_FIELD(&lbl_8_bss_4B8, u8 *, 2) == 0) {
            temp_r22 = (u8 *)&lbl_8_data_2638 + 0x1EC;
            M2C_FIELD(&lbl_8_data_2638, s32 *, 0x1EC) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x1A4);
            M2C_FIELD(&lbl_8_data_2638, s32 *, 0x1F0) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x1A8);
            M2C_FIELD(&lbl_8_data_2638, s32 *, 0x1F4) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x1AC);
            M2C_FIELD(temp_r22, s32 *, 0xC) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x1B0);
            M2C_FIELD(temp_r22, s32 *, 0x10) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x1B4);
            M2C_FIELD(temp_r22, s32 *, 0x14) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x1B8);
            M2C_FIELD(temp_r22, s32 *, 0x18) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x1BC);
            M2C_FIELD(temp_r22, s32 *, 0x1C) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x1C0);
            M2C_FIELD(temp_r22, s32 *, 0x20) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x1C4);
            M2C_FIELD(temp_r22, s32 *, 0x24) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x1C8);
            M2C_FIELD(temp_r22, s32 *, 0x28) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x1CC);
            M2C_FIELD(temp_r22, s32 *, 0x2C) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x1D0);
            M2C_FIELD(temp_r22, s32 *, 0x30) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x1D4);
            M2C_FIELD(temp_r22, s32 *, 0x34) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x1D8);
            M2C_FIELD(temp_r22, s32 *, 0x38) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x1DC);
            M2C_FIELD(temp_r22, s32 *, 0x3C) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x1E0);
            M2C_FIELD(temp_r22, s32 *, 0x40) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x1E4);
            M2C_FIELD(temp_r22, s32 *, 0x44) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x1E8);
            M2C_FIELD(&lbl_8_bss_4B8, u8 *, 2) = 1U;
        }
  temp_f6 = M2C_FIELD(arg1, f32 *, 4);
         temp_r3 = __ptmf_scall(self_b_____, var_r14);
        temp_f7 = M2C_FIELD(arg1, f32 *, 0);
        temp_f3 = M2C_FIELD(arg1, f32 *, 0xC);
        temp_f4 = M2C_FIELD(arg1, f32 *, 8);
        M2C_FIELD(self_b_____, f32 *, 0xBC) = (f32) ((temp_f7 * M2C_FIELD(temp_r3, f32 *, 0)) + (temp_f6 * M2C_FIELD(temp_r3, f32 *, 8)));
        M2C_FIELD(self_b_____, f32 *, 0xC0) = (f32) ((temp_f7 * M2C_FIELD(temp_r3, f32 *, 4)) + (temp_f6 * M2C_FIELD(temp_r3, f32 *, 0xC)));
        M2C_FIELD(self_b_____, f32 *, 0xCC) = (f32) (M2C_FIELD(arg1, f32 *, 0x10) + ((temp_f7 * M2C_FIELD(temp_r3, f32 *, 0x10)) + (temp_f6 * M2C_FIELD(temp_r3, f32 *, 0x14))));
        M2C_FIELD(self_b_____, f32 *, 0xC4) = (f32) ((temp_f4 * M2C_FIELD(temp_r3, f32 *, 0)) + (temp_f3 * M2C_FIELD(temp_r3, f32 *, 8)));
        M2C_FIELD(self_b_____, f32 *, 0xC8) = (f32) ((temp_f4 * M2C_FIELD(temp_r3, f32 *, 4)) + (temp_f3 * M2C_FIELD(temp_r3, f32 *, 0xC)));
        M2C_FIELD(self_b_____, f32 *, 0xD0) = (f32) (M2C_FIELD(arg1, f32 *, 0x14) + ((temp_f4 * M2C_FIELD(temp_r3, f32 *, 0x10)) + (temp_f3 * M2C_FIELD(temp_r3, f32 *, 0x14))));
        if ((s8) M2C_FIELD(&lbl_8_bss_4B8, u8 *, 3) == 0) {
            temp_r21 = (u8 *)&lbl_8_data_2638 + 0x2AC;
            M2C_FIELD(&lbl_8_data_2638, s32 *, 0x2AC) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x264);
            M2C_FIELD(&lbl_8_data_2638, s32 *, 0x2B0) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x268);
            M2C_FIELD(&lbl_8_data_2638, s32 *, 0x2B4) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x26C);
            M2C_FIELD(temp_r21, s32 *, 0xC) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x270);
            M2C_FIELD(temp_r21, s32 *, 0x10) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x274);
            M2C_FIELD(temp_r21, s32 *, 0x14) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x278);
            M2C_FIELD(temp_r21, s32 *, 0x18) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x27C);
            M2C_FIELD(temp_r21, s32 *, 0x1C) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x280);
            M2C_FIELD(temp_r21, s32 *, 0x20) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x284);
            M2C_FIELD(temp_r21, s32 *, 0x24) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x288);
            M2C_FIELD(temp_r21, s32 *, 0x28) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x28C);
            M2C_FIELD(temp_r21, s32 *, 0x2C) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x290);
            M2C_FIELD(temp_r21, s32 *, 0x30) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x294);
            M2C_FIELD(temp_r21, s32 *, 0x34) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x298);
            M2C_FIELD(temp_r21, s32 *, 0x38) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x29C);
            M2C_FIELD(temp_r21, s32 *, 0x3C) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x2A0);
            M2C_FIELD(temp_r21, s32 *, 0x40) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x2A4);
            M2C_FIELD(temp_r21, s32 *, 0x44) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x2A8);
            M2C_FIELD(&lbl_8_bss_4B8, u8 *, 3) = 1U;
        }
        temp_r3_2 = __ptmf_scall(self_b_____, var_r14);
        M2C_FIELD(self_b_____, f32 *, 0xD4) = (f32) (M2C_FIELD(arg2, f32 *, 0) * M2C_FIELD(temp_r3_2, f32 *, 0));
        M2C_FIELD(self_b_____, f32 *, 0xE4) = (f32) ((M2C_FIELD(arg2, f32 *, 0x10) * M2C_FIELD(temp_r3_2, f32 *, 0)) + M2C_FIELD(temp_r3_2, f32 *, 0x10));
        M2C_FIELD(self_b_____, f32 *, 0xD8) = (f32) (M2C_FIELD(arg2, f32 *, 4) * M2C_FIELD(temp_r3_2, f32 *, 4));
        M2C_FIELD(self_b_____, f32 *, 0xE8) = (f32) ((M2C_FIELD(arg2, f32 *, 0x14) * M2C_FIELD(temp_r3_2, f32 *, 4)) + M2C_FIELD(temp_r3_2, f32 *, 0x14));
        M2C_FIELD(self_b_____, f32 *, 0xDC) = (f32) (M2C_FIELD(arg2, f32 *, 8) * M2C_FIELD(temp_r3_2, f32 *, 8));
        M2C_FIELD(self_b_____, f32 *, 0xEC) = (f32) ((M2C_FIELD(arg2, f32 *, 0x18) * M2C_FIELD(temp_r3_2, f32 *, 8)) + M2C_FIELD(temp_r3_2, f32 *, 0x18));
        M2C_FIELD(self_b_____, f32 *, 0xE0) = (f32) (M2C_FIELD(arg2, f32 *, 0xC) * M2C_FIELD(temp_r3_2, f32 *, 0xC));
        M2C_FIELD(self_b_____, f32 *, 0xF0) = (f32) ((M2C_FIELD(arg2, f32 *, 0x1C) * M2C_FIELD(temp_r3_2, f32 *, 0xC)) + M2C_FIELD(temp_r3_2, f32 *, 0x1C));
    } else {
        u8 * self_b____ = arg0;
        M2C_FIELD(self_b____, f32 *, 0xBC) = (f32) M2C_FIELD(arg1, f32 *, 0);
        M2C_FIELD(self_b____, f32 *, 0xC0) = (f32) M2C_FIELD(arg1, f32 *, 4);
        M2C_FIELD(self_b____, f32 *, 0xC4) = (f32) M2C_FIELD(arg1, f32 *, 8);
        M2C_FIELD(self_b____, f32 *, 0xC8) = (f32) M2C_FIELD(arg1, f32 *, 0xC);
        M2C_FIELD(self_b____, f32 *, 0xCC) = (f32) M2C_FIELD(arg1, f32 *, 0x10);
        M2C_FIELD(self_b____, f32 *, 0xD0) = (f32) M2C_FIELD(arg1, f32 *, 0x14);
        M2C_FIELD(self_b____, f32 *, 0xD4) = (f32) M2C_FIELD(arg2, f32 *, 0);
        M2C_FIELD(self_b____, f32 *, 0xD8) = (f32) M2C_FIELD(arg2, f32 *, 4);
        M2C_FIELD(self_b____, f32 *, 0xDC) = (f32) M2C_FIELD(arg2, f32 *, 8);
        M2C_FIELD(self_b____, f32 *, 0xE0) = (f32) M2C_FIELD(arg2, f32 *, 0xC);
        M2C_FIELD(self_b____, f32 *, 0xE4) = (f32) M2C_FIELD(arg2, f32 *, 0x10);
        M2C_FIELD(self_b____, f32 *, 0xE8) = (f32) M2C_FIELD(arg2, f32 *, 0x14);
        M2C_FIELD(self_b____, f32 *, 0xEC) = (f32) M2C_FIELD(arg2, f32 *, 0x18);
        M2C_FIELD(self_b____, f32 *, 0xF0) = (f32) M2C_FIELD(arg2, f32 *, 0x1C);
    }
    temp_r29 = (u8 *)&lbl_8_data_2638 + 0xB0;
    do {
        u8 * self_b___ = arg0;
        temp_r4 = M2C_FIELD(self_b___, s32 *, 0x9C);
        if ((temp_r4 < 0) || (temp_r4 >= (s32) ((s32) (M2C_FIELD(self_b___, s32 *, 0x2C) - M2C_FIELD(self_b___, s32 *, 0x28)) / 8))) {
            M2C_FIELD(self_b___, s32 *, 0x9C) = 0;
        }
        temp_r3_3 = M2C_FIELD(self_b___, void ***, 0x10);
        M2C_FIELD(temp_r3_3[0], M2C_UNK (**)(void **), 0xC)(temp_r3_3);
        M2C_FIELD(self_b___, void **, 0xA8) = NULL;
        M2C_FIELD(self_b___, s32 *, 0xB0) = 0;
        M2C_FIELD(self_b___, s32 *, 0xAC) = 0;
        M2C_FIELD(self_b___, s32 *, 0xB4) = 0;
        if ((u8) M2C_FIELD(self_b___, u8 *, 0x98) != 0) {
            M2C_FIELD(self_b___, s32 *, 0xA0) = (s32) M2C_FIELD(self_b___, s32 *, 0x9C);
        } else {
            M2C_FIELD(self_b___, s32 *, 0xA0) = 0;
        }
        var_r28 = 0;
        temp_r5 = (void *) (M2C_FIELD(self_b___, s32 *, 0x28) + (M2C_FIELD(self_b___, s32 *, 0xA0) * 8));
        sp28 = M2C_FIELD(temp_r5, s32 *, 4);
        M2C_FIELD(self_b___, s32 **, 0xB8) = (s32 *) (*M2C_FIELD(self_b___, s32 **, 0x20) + M2C_FIELD(temp_r5, s32 *, 0));
loop_23:
        if (var_r28 < sp28) {
            if ((s8) M2C_FIELD(&lbl_8_bss_4B8, u8 *, 0) == 0) {
                sp44 = M2C_FIELD(&lbl_8_data_2638, s32 *, 0x94);
                M2C_FIELD(temp_r29, s32 *, 0x54) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x8C);
                sp2C = M2C_FIELD(&lbl_8_data_2638, s32 *, 0x98);
                M2C_FIELD(temp_r29, s32 *, 0x5C) = sp44;
                sp30 = M2C_FIELD(&lbl_8_data_2638, s32 *, 0x9C);
                M2C_FIELD(temp_r29, s32 *, 0x60) = sp2C;
                sp34 = M2C_FIELD(&lbl_8_data_2638, s32 *, 0xA0);
                M2C_FIELD(temp_r29, s32 *, 0x64) = sp30;
                sp38 = M2C_FIELD(&lbl_8_data_2638, s32 *, 0xA4);
                M2C_FIELD(temp_r29, s32 *, 0x68) = sp34;
                sp3C = M2C_FIELD(&lbl_8_data_2638, s32 *, 0xA8);
                M2C_FIELD(temp_r29, s32 *, 0x6C) = sp38;
                M2C_FIELD(temp_r29, s32 *, 0x70) = sp3C;
                M2C_FIELD(temp_r29, s32 *, 0x74) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0xAC);
                sp40 = M2C_FIELD(&lbl_8_data_2638, s32 *, 0xAC);
                M2C_FIELD(&lbl_8_data_2638, s32 *, 0xB0) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x38);
                M2C_FIELD(&lbl_8_data_2638, s32 *, 0xB4) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x3C);
                M2C_FIELD(&lbl_8_data_2638, s32 *, 0xB8) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x40);
                M2C_FIELD(temp_r29, s32 *, 0xC) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x44);
                M2C_FIELD(temp_r29, s32 *, 0x10) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x48);
                M2C_FIELD(temp_r29, s32 *, 0x14) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x4C);
                M2C_FIELD(temp_r29, s32 *, 0x18) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x50);
                M2C_FIELD(temp_r29, s32 *, 0x1C) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x54);
                M2C_FIELD(temp_r29, s32 *, 0x20) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x58);
                M2C_FIELD(temp_r29, s32 *, 0x24) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x5C);
                M2C_FIELD(temp_r29, s32 *, 0x28) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x60);
                M2C_FIELD(temp_r29, s32 *, 0x2C) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x64);
                M2C_FIELD(temp_r29, s32 *, 0x30) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x68);
                M2C_FIELD(temp_r29, s32 *, 0x34) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x6C);
                M2C_FIELD(temp_r29, s32 *, 0x38) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x70);
                M2C_FIELD(temp_r29, s32 *, 0x3C) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x74);
                M2C_FIELD(temp_r29, s32 *, 0x40) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x78);
                M2C_FIELD(temp_r29, s32 *, 0x44) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x7C);
                M2C_FIELD(temp_r29, s32 *, 0x48) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x80);
                M2C_FIELD(temp_r29, s32 *, 0x4C) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x84);
                M2C_FIELD(temp_r29, s32 *, 0x50) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x88);
                M2C_FIELD(temp_r29, s32 *, 0x58) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x90);
                M2C_FIELD(&lbl_8_bss_4B8, u8 *, 0) = 1U;
            }
            __ptmf_scall(self_b___, M2C_FIELD(self_b___, s32 **, 0xB8));
            var_r28 += 1;
            goto loop_23;
        }
        temp_r3_4 = M2C_FIELD(self_b___, void ***, 0x10);
        M2C_FIELD(*temp_r3_4, M2C_UNK (**)(void **), 0x18)(temp_r3_4);
        if ((u8) M2C_FIELD(self_b___, u8 *, 0x98) == 0) {
            temp_r14 = M2C_FIELD(self_b___, s32 *, 0xFC);
            if (temp_r14 != -1) {
                temp_r3_5 = M2C_FIELD(self_b___, void ***, 0x10);
                M2C_FIELD(*temp_r3_5, M2C_UNK (**)(void **), 0x28)(temp_r3_5);
                fn_8_261C(temp_r14, self_b___);
            }
            M2C_FIELD(self_b___, u8 *, 0x98) = 1U;
        }
        temp_r3_6 = M2C_FIELD(self_b___, void ***, 0x10);
        temp_r3_7 = M2C_FIELD(*temp_r3_6, s32 (**)(void **), 0x30)(temp_r3_6);
        if ((0 < temp_r3_7) != 0) {
            if (((s32) M2C_FIELD(self_b___, s32 *, 0xA4) != (s32) M2C_FIELD(self_b___, s32 *, 0xA0)) || ((u8) M2C_FIELD(self_b___, u8 *, 0x9A) != 0)) {
                var_r16 = 0;
loop_33:
                if ((var_r16 < temp_r3_7) != 0) {
                    temp_r3_8 = M2C_FIELD(self_b___, void ***, 0x10);
                    temp_r14_2 = M2C_FIELD(*temp_r3_8, s32 (**)(void **, s32), 0x34)(temp_r3_8, var_r16);
                    temp_r3_9 = M2C_FIELD(self_b___, void ***, 0x10);
                    M2C_FIELD(*temp_r3_9, M2C_UNK (**)(void **), 0x28)(temp_r3_9);
                    fn_8_261C(temp_r14_2, self_b___);
                    var_r16 += 1;
                    goto loop_33;
                }
                M2C_FIELD(self_b___, s32 *, 0xA4) = (s32) M2C_FIELD(self_b___, s32 *, 0xA0);
            }
            temp_r3_10 = M2C_FIELD(self_b___, void ***, 0x10);
            M2C_FIELD(*temp_r3_10, M2C_UNK (**)(void **), 0x38)(temp_r3_10);
        } else {
            M2C_FIELD(self_b___, s32 *, 0xA4) = -1;
        }
    } while ((s32) M2C_FIELD(self, s32 *, 0xA0) != (s32) M2C_FIELD(self, s32 *, 0x9C));
    temp_f3_2 = M2C_FIELD(self, f32 *, 0xC0);
    temp_f2 = M2C_FIELD(self, f32 *, 0x4C);
    temp_f4_2 = M2C_FIELD(self, f32 *, 0x48);
    temp_f9 = M2C_FIELD(self, f32 *, 0xBC);
    temp_f12 = M2C_FIELD(self, f32 *, 0x44);
    temp_f11 = M2C_FIELD(self, f32 *, 0xC8);
    temp_f10 = M2C_FIELD(self, f32 *, 0x40);
    temp_f8 = (temp_f9 * temp_f12) + (temp_f3_2 * temp_f2);
    temp_f7_2 = (temp_f9 * temp_f10) + (temp_f3_2 * temp_f4_2);
    temp_f31 = M2C_FIELD(self, f32 *, 0x54);
    temp_f13 = M2C_FIELD(self, f32 *, 0xC4);
    temp_f30 = M2C_FIELD(self, f32 *, 0x50);
    M2C_FIELD(self, f32 *, 0xBC) = (f32) ((temp_f7_2 * M2C_FIELD(self, f32 *, 0x58)) + (temp_f8 * M2C_FIELD(self, f32 *, 0x60)));
    temp_f9_2 = (temp_f13 * temp_f12) + (temp_f11 * temp_f2);
    temp_f4_3 = (temp_f13 * temp_f10) + (temp_f11 * temp_f4_2);
    M2C_FIELD(self, f32 *, 0xC0) = (f32) ((temp_f7_2 * M2C_FIELD(self, f32 *, 0x5C)) + (temp_f8 * M2C_FIELD(self, f32 *, 0x64)));
    M2C_FIELD(self, f32 *, 0xCC) = (f32) (M2C_FIELD(self, f32 *, 0xCC) + ((temp_f9 * temp_f30) + (temp_f3_2 * temp_f31)) + ((temp_f7_2 * M2C_FIELD(self, f32 *, 0x68)) + (temp_f8 * M2C_FIELD(self, f32 *, 0x6C))));
    M2C_FIELD(self, f32 *, 0xC4) = (f32) ((temp_f4_3 * M2C_FIELD(self, f32 *, 0x58)) + (temp_f9_2 * M2C_FIELD(self, f32 *, 0x60)));
    M2C_FIELD(self, f32 *, 0xC8) = (f32) ((temp_f4_3 * M2C_FIELD(self, f32 *, 0x5C)) + (temp_f9_2 * M2C_FIELD(self, f32 *, 0x64)));
    M2C_FIELD(self, f32 *, 0xD0) = (f32) (M2C_FIELD(self, f32 *, 0xD0) + ((temp_f13 * temp_f30) + (temp_f11 * temp_f31)) + ((temp_f4_3 * M2C_FIELD(self, f32 *, 0x68)) + (temp_f9_2 * M2C_FIELD(self, f32 *, 0x6C))));
    temp_f4_4 = M2C_FIELD(self, f32 *, 0x70);
    temp_f6_2 = M2C_FIELD(self, f32 *, 0x74);
    temp_f7_3 = M2C_FIELD(self, f32 *, 0x78);
    sp8 = M2C_FIELD(self, f32 *, 0xD4) * temp_f4_4;
    temp_f8_2 = M2C_FIELD(self, f32 *, 0x7C);
    spC = M2C_FIELD(self, f32 *, 0xD8) * temp_f6_2;
    sp10 = M2C_FIELD(self, f32 *, 0xDC) * temp_f7_3;
    sp14 = M2C_FIELD(self, f32 *, 0xE0) * temp_f8_2;
    M2C_FIELD(self, f32 *, 0xD4) = sp8;
    M2C_FIELD(self, f32 *, 0xD8) = spC;
    M2C_FIELD(self, f32 *, 0xDC) = sp10;
    sp18 = (M2C_FIELD(self, f32 *, 0xE4) * temp_f4_4) + M2C_FIELD(self, f32 *, 0x80);
    sp1C = (M2C_FIELD(self, f32 *, 0xE8) * temp_f6_2) + M2C_FIELD(self, f32 *, 0x84);
    sp20 = (M2C_FIELD(self, f32 *, 0xEC) * temp_f7_3) + M2C_FIELD(self, f32 *, 0x88);
    sp24 = (M2C_FIELD(self, f32 *, 0xF0) * temp_f8_2) + M2C_FIELD(self, f32 *, 0x8C);
    M2C_FIELD(self, f32 *, 0xE0) = sp14;
    M2C_FIELD(self, f32 *, 0xE4) = sp18;
    M2C_FIELD(self, f32 *, 0xE8) = sp1C;
    M2C_FIELD(self, f32 *, 0xEC) = sp20;
    M2C_FIELD(self, f32 *, 0xF0) = sp24;
    var_r14_2 = M2C_FIELD(self, void **, 0xA8);
loop_40:
    if (var_r14_2 != NULL) {
        u8 * self_b__ = arg0;
        fn_8_4F650(var_r14_2, self_b__ + 0xBC, self_b__ + 0xD4);
        var_r14_2 = M2C_FIELD(var_r14_2, void **, 0x18);
        goto loop_40;
    }
    temp_r3_11 = M2C_FIELD(self, void ***, 0x110);
    if (temp_r3_11 != NULL) {
        M2C_FIELD(temp_r3_11[0], M2C_UNK (**)(), 0xC)();
    }
    temp_r14_3 = M2C_FIELD(self, s32 *, 0x104);
    if (temp_r14_3 != -1) {
        u8 * self_b_ = arg0;
        temp_r3_12 = M2C_FIELD(self_b_, void ***, 0x10);
        M2C_FIELD(*temp_r3_12, M2C_UNK (**)(void **), 0x28)(temp_r3_12);
        fn_8_261C(temp_r14_3, self_b_);
    }
    if ((s32) M2C_FIELD(self, s32 *, 0xA0) == (s32) M2C_FIELD(self, s32 *, 0x9C)) {
        u8 * self_b = arg0;
        M2C_FIELD(self_b, u8 *, 0x9A) = 0U;
    }
}
