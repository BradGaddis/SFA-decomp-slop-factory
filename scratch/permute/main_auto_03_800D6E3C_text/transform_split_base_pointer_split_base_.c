void fn_800D6E3C(u8 * __restrict arg0) {
    u8 *self = arg0;
    M2C_FIELD(self, f32 *, 4) = (f32) lbl_80389474;
}

void fn_800D6E48(u8 *self, u8 *arg1) {
    M2C_FIELD(self, f32 *, 0) = (f32) -M2C_FIELD(arg1, f32 *, 4);
    M2C_FIELD(self, f32 *, 4) = (f32) lbl_8038946C;
}

void fn_800D6E60(u8 *self) {
    M2C_FIELD(self, f32 *, 0) = (f32) lbl_8038946C;
    M2C_FIELD(self, f32 *, 4) = (f32) lbl_80389474;
}

u32 fn_800D6E74(u32 self, u32 arg1, u32 arg2) {
    s32 *var_r4_2;
    s32 *var_r5_2;
    s32 temp_r0_7;
    s32 var_r5_3;
    s32 var_r6;
    u32 var_r0;
    u32 var_r0_5;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 temp_r0_5;
    u8 temp_r0_6;
    u8 temp_r4;
    u8 temp_r4_2;
    void ***var_r0_2;
    void ***var_r0_3;
    void ***var_r4;
    void **temp_r5;
    void **var_r0_4;
    void **var_r5;
    void *temp_r4_3;
    void *temp_r5_2;
    void *temp_r5_3;
    u8 *temp_r6;

  temp_r4 = M2C_FIELD(temp_r6, u8 *, 4);
     temp_r6 = (unsigned char *) (M2C_FIELD(self, M2C_UNK *, 0));
    if (temp_r4 != 0) {
        var_r0 = M2C_FIELD(self + temp_r4, M2C_UNK *, 0);
    } else {
        var_r0 = 0U;
    }
    if (var_r0 != 0U) {
        u8 * self_b_____ = arg0;
        if (temp_r4 != 0) {
            var_r5 = (void **) (*((u8 *) (self_b_____) + temp_r4));
        } else {
            var_r5 = NULL;
        }
        temp_r0 = M2C_FIELD(*var_r5, u8 *, 6);
        if (temp_r0 != 0) {
            var_r0_2 = (void ***) (var_r5 + temp_r0);
        } else {
            var_r0_2 = NULL;
        }
        var_r4 = var_r0_2;
loop_15:
        temp_r5 = *var_r4;
        if ((u32) temp_r5 != self_b_____) {
            temp_r0_2 = M2C_FIELD(*temp_r5, u8 *, 5);
            if (temp_r0_2 != 0) {
                var_r0_3 = (void ***) (temp_r5 + temp_r0_2);
            } else {
                var_r0_3 = NULL;
            }
            var_r4 = var_r0_3;
            goto loop_15;
        }
        temp_r0_3 = M2C_FIELD(temp_r6, u8 *, 5);
        if (temp_r0_3 != 0) {
            var_r0_4 = (void **) (*((u8 *) (self_b_____) + temp_r0_3));
        } else {
            var_r0_4 = NULL;
        }
        *var_r4 = var_r0_4;
        temp_r0_4 = M2C_FIELD(M2C_FIELD(self_b_____, M2C_UNK *, 0), u8 *, 4);
        if (temp_r0_4 != 0) {
            var_r4_2 = (int *) (self_b_____ + temp_r0_4);
        } else {
            var_r4_2 = NULL;
        }
        var_r5_2 = NULL;
        *var_r4_2 = 0;
        temp_r0_5 = M2C_FIELD(M2C_FIELD(self_b_____, M2C_UNK *, 0), u8 *, 5);
        if (temp_r0_5 != 0) {
            var_r5_2 = (int *) (self_b_____ + temp_r0_5);
        }
        var_r0_5 = 0U;
        *var_r5_2 = 0;
  temp_r4_2 = M2C_FIELD(temp_r5_2, u8 *, 9);
         temp_r5_2 = (void *) (M2C_FIELD(self_b_____, M2C_UNK *, 0));
        if (temp_r4_2 != 0) {
            var_r0_5 = self_b_____ + temp_r4_2;
        }
        if (var_r0_5 != 0U) {
            temp_r0_6 = M2C_FIELD(temp_r5_2, u8 *, 7);
            if (temp_r0_6 != 0) {
                var_r5_3 = self_b_____ + temp_r0_6;
            } else {
                var_r5_3 = 0;
            }
            if (temp_r4_2 != 0) {
                var_r6 = self_b_____ + temp_r4_2;
            } else {
                var_r6 = 0;
            }
            M2C_STRUCT_COPY(var_r6, var_r5_3, 0x30);
        } else {
  temp_r4_3 = (void *) (self_b_____ + M2C_FIELD(temp_r5_2, u8 *, 8));
   temp_r5_3 = (void *) (self_b_____ + M2C_FIELD(temp_r5_2, u8 *, 0xA));
            M2C_FIELD(temp_r5_3, f32 *, 0) = (f32) M2C_FIELD(temp_r4_3, f32 *, 0);
            M2C_FIELD(temp_r5_3, f32 *, 4) = (f32) M2C_FIELD(temp_r4_3, f32 *, 4);
            M2C_FIELD(temp_r5_3, f32 *, 8) = (f32) M2C_FIELD(temp_r4_3, f32 *, 8);
        }
        temp_r0_7 = M2C_FIELD(M2C_FIELD(self_b_____, M2C_UNK *, 0), s32 *, 0);
        if (temp_r0_7 != 2) {
            if (temp_r0_7 < 2) {
                if (!(temp_r0_7 >= 1)) {
extern u8 self_b_____[];
                }
                M2C_FIELD(self_b_____, M2C_UNK *, 0) = (int) ((void *) ((u8 *)&lbl_80213C68 + 0x30));
                return self_b_____;
            }
            if (temp_r0_7 < 4) {
                M2C_FIELD(self_b_____, M2C_UNK *, 0) = (int) ((void *) ((u8 *)&lbl_80213C68 + 0x3C));
                return self_b_____;
            }
            /* Duplicate return node #44. Try simplifying control flow for better match */
            return self_b_____;
        }
        /* Duplicate return node #44. Try simplifying control flow for better match */
        return self_b_____;
    }
    return self;
}

u32 fn_800D7080(u32 self, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    s32 *var_r3;
    u8 temp_r0;
    s32 *var_r3_3;
    s32 *var_r4_2;
    s32 *var_r4_5;
    s32 *var_r4_6;
    s32 var_r0;
    s32 var_r0_2;
    u32 *var_r4;
    u32 *var_r4_3;
    u32 *var_r4_4;
    u32 *var_r4_7;
    s32 *var_r3_2;
    u8 temp_r0_10;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 temp_r0_5;
    u8 temp_r0_6;
    u8 temp_r0_7;
    u8 temp_r0_8;
    u8 temp_r0_9;
    u8 temp_r4;
    u8 temp_r4_2;

    M2C_FIELD(self, M2C_UNK *, 0) = (int) ((void *) ((u8 *)&lbl_80213C68 + (arg1 * 0xC)));
    if ((s32) arg1 != 2) {
        u8 * self_b____ = arg0;
        if ((s32) arg1 < 2) {
            if ((s32) arg1 != 0) {
                if ((s32) arg1 < 0) {
                    return self_b____;
                }
                temp_r0 = M2C_FIELD(M2C_FIELD(self_b____, M2C_UNK *, 0), u8 *, 4);
                if (!(temp_r0 != 0)) {
            return self_b____;
        }
            var_r4 = (unsigned int *) (self_b____ + temp_r0);
            } else {
            var_r4 = NULL;
            }
            *var_r4 = arg2;
            if (!arg2) {
            temp_r0_2 = M2C_FIELD(M2C_FIELD(self_b____, M2C_UNK *, 0), u8 *, 5);
            if (temp_r0_2 != 0) {
            var_r3_3 = (int *) (self_b____ + temp_r0_2);
            } else {
            var_r3_3 = NULL;
            }
            *var_r3_3 = 0;
            return (u32) var_r3_3;
            }
            temp_r0_3 = M2C_FIELD(M2C_FIELD(arg2, M2C_UNK *, 0), u8 *, 6);
            if (temp_r0_3 != 0) {
            var_r0 = *((u8 *) (arg2) + temp_r0_3);
            } else {
            var_r0 = 0;
            }
            temp_r4 = M2C_FIELD(M2C_FIELD(self_b____, M2C_UNK *, 0), u8 *, 5);
            if (temp_r4 != 0) {
            var_r4_2 = (int *) (self_b____ + temp_r4);
            } else {
            var_r4_2 = NULL;
            }
            *var_r4_2 = var_r0;
            temp_r0_4 = M2C_FIELD(M2C_FIELD(arg2, M2C_UNK *, 0), u8 *, 6);
            if (temp_r0_4 != 0) {
            var_r4_3 = (unsigned int *) (arg2 + temp_r0_4);
            } else {
            var_r4_3 = NULL;
            }
            *var_r4_3 = self_b____;
            return self_b____;
            }
            /* Duplicate return node #52. Try simplifying control flow for better match */
            return self_b____;
            }
            if ((s32) arg1 < 4) {
                u8 * self_b___ = arg0;
            temp_r0_5 = M2C_FIELD(M2C_FIELD(self_b___, M2C_UNK *, 0), u8 *, 4);
            if (temp_r0_5 != 0) {
            var_r4_4 = (unsigned int *) (self_b___ + temp_r0_5);
            } else {
            var_r4_4 = NULL;
            }
            *var_r4_4 = arg2;
            if (!arg2) {
            temp_r0_6 = M2C_FIELD(M2C_FIELD(self_b___, M2C_UNK *, 0), u8 *, 5);
            if (temp_r0_6 != 0) {
            var_r4_5 = (int *) (self_b___ + temp_r0_6);
            } else {
            var_r4_5 = NULL;
            }
            *var_r4_5 = 0;
            } else {
            temp_r0_7 = M2C_FIELD(M2C_FIELD(arg2, M2C_UNK *, 0), u8 *, 6);
            if (temp_r0_7 != 0) {
            var_r0_2 = *((u8 *) (arg2) + temp_r0_7);
            } else {
            var_r0_2 = 0;
            }
            temp_r4_2 = M2C_FIELD(M2C_FIELD(self_b___, M2C_UNK *, 0), u8 *, 5);
            if (temp_r4_2 != 0) {
            var_r4_6 = (int *) (self_b___ + temp_r4_2);
            } else {
            var_r4_6 = NULL;
            }
            *var_r4_6 = var_r0_2;
            temp_r0_8 = M2C_FIELD(M2C_FIELD(arg2, M2C_UNK *, 0), u8 *, 6);
            if (temp_r0_8 != 0) {
            var_r4_7 = (unsigned int *) (arg2 + temp_r0_8);
            } else {
            var_r4_7 = NULL;
            }
            *var_r4_7 = self_b___;
            }
            temp_r0_9 = M2C_FIELD(M2C_FIELD(self_b___, M2C_UNK *, 0), u8 *, 6);
            if (temp_r0_9 != 0) {
            var_r3_2 = (int *) (self_b___ + temp_r0_9);
            } else {
            var_r3_2 = NULL;
            }
            *var_r3_2 = 0;
            return (u32) var_r3_2;
    }
    temp_r0_10 = M2C_FIELD(M2C_FIELD(self, M2C_UNK *, 0), u8 *, 6);
    if (temp_r0_10 != 0) {
        u8 * self_b__ = arg0;
        var_r3 = (int *) (self_b__ + temp_r0_10);
    } else {
        var_r3 = NULL;
    }
    *var_r3 = 0;
    return (u32) var_r3;
}

u32 fn_800D7268(u32 self, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    M2C_UNK *temp_r7;
    M2C_UNK *temp_r8_2;
    M2C_UNK *temp_r8_3;
    M2C_UNK *temp_r8_4;
    M2C_UNK *temp_r8_5;
    M2C_UNK *temp_r8_6;
    M2C_UNK *temp_r8_7;
    M2C_UNK *temp_r8_8;
    M2C_UNK *temp_r8_9;
    s32 temp_r8;
    s32 var_ctr_2;
    s32 var_r7;
    u32 var_ctr;

    var_r7 = 0;
    if ((s32) arg3 > 0) {
        u8 * self_b_ = arg0;
        temp_r8 = arg3 - 8;
        if ((s32) arg3 > 8) {
            var_ctr = (u32) (temp_r8 + 7) >> 3U;
            if (temp_r8 > 0) {
                do {
                    temp_r8_2 = (int *) (M2C_FIELD(arg2, M2C_UNK *, 0));
                    var_r7 += 8;
                    M2C_FIELD(arg2, M2C_UNK *, 0) = (int) ((M2C_UNK *) *temp_r8_2);
                    *temp_r8_2 = (int) (M2C_FIELD(self_b_, M2C_UNK **, 4));
                    M2C_FIELD(self_b_, M2C_UNK **, 4) = temp_r8_2;
                    temp_r8_3 = (int *) (M2C_FIELD(arg2, M2C_UNK *, 0));
                    M2C_FIELD(arg2, M2C_UNK *, 0) = (int) ((M2C_UNK *) *temp_r8_3);
                    *temp_r8_3 = (int) (M2C_FIELD(self_b_, M2C_UNK **, 4));
                    M2C_FIELD(self_b_, M2C_UNK **, 4) = temp_r8_3;
                    temp_r8_4 = (int *) (M2C_FIELD(arg2, M2C_UNK *, 0));
                    M2C_FIELD(arg2, M2C_UNK *, 0) = (int) ((M2C_UNK *) *temp_r8_4);
                    *temp_r8_4 = (int) (M2C_FIELD(self_b_, M2C_UNK **, 4));
                    M2C_FIELD(self_b_, M2C_UNK **, 4) = temp_r8_4;
                    temp_r8_5 = (int *) (M2C_FIELD(arg2, M2C_UNK *, 0));
                    M2C_FIELD(arg2, M2C_UNK *, 0) = (int) ((M2C_UNK *) *temp_r8_5);
                    *temp_r8_5 = (int) (M2C_FIELD(self_b_, M2C_UNK **, 4));
                    M2C_FIELD(self_b_, M2C_UNK **, 4) = temp_r8_5;
                    temp_r8_6 = (int *) (M2C_FIELD(arg2, M2C_UNK *, 0));
                    M2C_FIELD(arg2, M2C_UNK *, 0) = (int) ((M2C_UNK *) *temp_r8_6);
                    *temp_r8_6 = (int) (M2C_FIELD(self_b_, M2C_UNK **, 4));
                    M2C_FIELD(self_b_, M2C_UNK **, 4) = temp_r8_6;
                    temp_r8_7 = (int *) (M2C_FIELD(arg2, M2C_UNK *, 0));
                    M2C_FIELD(arg2, M2C_UNK *, 0) = (int) ((M2C_UNK *) *temp_r8_7);
                    *temp_r8_7 = (int) (M2C_FIELD(self_b_, M2C_UNK **, 4));
                    M2C_FIELD(self_b_, M2C_UNK **, 4) = temp_r8_7;
                    temp_r8_8 = (int *) (M2C_FIELD(arg2, M2C_UNK *, 0));
                    M2C_FIELD(arg2, M2C_UNK *, 0) = (int) ((M2C_UNK *) *temp_r8_8);
                    *temp_r8_8 = (int) (M2C_FIELD(self_b_, M2C_UNK **, 4));
                    M2C_FIELD(self_b_, M2C_UNK **, 4) = temp_r8_8;
                    temp_r8_9 = (int *) (M2C_FIELD(arg2, M2C_UNK *, 0));
                    M2C_FIELD(arg2, M2C_UNK *, 0) = (int) ((M2C_UNK *) *temp_r8_9);
                    *temp_r8_9 = (int) (M2C_FIELD(self_b_, M2C_UNK **, 4));
                    M2C_FIELD(self_b_, M2C_UNK **, 4) = temp_r8_9;
                    var_ctr -= 1;
                } while (var_ctr != 0);
            }
        }
        var_ctr_2 = arg3 - var_r7;
        if (var_r7 < (s32) arg3) {
            do {
                temp_r7 = (int *) (M2C_FIELD(arg2, M2C_UNK *, 0));
                M2C_FIELD(arg2, M2C_UNK *, 0) = (int) ((M2C_UNK *) *temp_r7);
                *temp_r7 = (int) (M2C_FIELD(self_b_, M2C_UNK **, 4));
                M2C_FIELD(self_b_, M2C_UNK **, 4) = temp_r7;
                var_ctr_2 -= 1;
            } while (var_ctr_2 != 0);
        }
    }
    M2C_FIELD(arg1, M2C_UNK *, 0) = (s32) (M2C_FIELD(arg1, M2C_UNK *, 0) - arg3);
    M2C_FIELD(self, s32 *, 0) = (s32) (M2C_FIELD(self, s32 *, 0) + arg3);
    return (u32) M2C_FIELD(self, M2C_UNK **, 4);
}

u32 fn_800D73A8(u32 self, u32 arg1, u32 arg2, u32 arg3) {
    M2C_UNK *temp_r6_10;
    M2C_UNK *temp_r6_2;
    M2C_UNK *temp_r6_3;
    M2C_UNK *temp_r6_4;
    M2C_UNK *temp_r6_5;
    M2C_UNK *temp_r6_6;
    M2C_UNK *temp_r6_7;
    M2C_UNK *temp_r6_8;
    M2C_UNK *temp_r6_9;
    s32 temp_r6;
    s32 var_ctr_2;
    s32 var_r7;
    u32 var_ctr;

    if ((s32) arg2 > (s32) M2C_FIELD(arg1, s32 *, 0)) {
        return 0U;
    }
    var_r7 = 0;
    if ((s32) arg2 > 0) {
        u8 * self_b = arg0;
        temp_r6 = arg2 - 8;
        if ((s32) arg2 > 8) {
            var_ctr = (u32) (temp_r6 + 7) >> 3U;
            if (temp_r6 > 0) {
                do {
                    temp_r6_2 = M2C_FIELD(arg1, M2C_UNK **, 4);
                    var_r7 += 8;
                    M2C_FIELD(arg1, M2C_UNK **, 4) = (M2C_UNK *) *temp_r6_2;
                    *temp_r6_2 = (int) (M2C_FIELD(self_b, M2C_UNK **, 4));
                    M2C_FIELD(self_b, M2C_UNK **, 4) = temp_r6_2;
                    temp_r6_3 = M2C_FIELD(arg1, M2C_UNK **, 4);
                    M2C_FIELD(arg1, M2C_UNK **, 4) = (M2C_UNK *) *temp_r6_3;
                    *temp_r6_3 = (int) (M2C_FIELD(self_b, M2C_UNK **, 4));
                    M2C_FIELD(self_b, M2C_UNK **, 4) = temp_r6_3;
                    temp_r6_4 = M2C_FIELD(arg1, M2C_UNK **, 4);
                    M2C_FIELD(arg1, M2C_UNK **, 4) = (M2C_UNK *) *temp_r6_4;
                    *temp_r6_4 = (int) (M2C_FIELD(self_b, M2C_UNK **, 4));
                    M2C_FIELD(self_b, M2C_UNK **, 4) = temp_r6_4;
                    temp_r6_5 = M2C_FIELD(arg1, M2C_UNK **, 4);
                    M2C_FIELD(arg1, M2C_UNK **, 4) = (M2C_UNK *) *temp_r6_5;
                    *temp_r6_5 = (int) (M2C_FIELD(self_b, M2C_UNK **, 4));
                    M2C_FIELD(self_b, M2C_UNK **, 4) = temp_r6_5;
                    temp_r6_6 = M2C_FIELD(arg1, M2C_UNK **, 4);
                    M2C_FIELD(arg1, M2C_UNK **, 4) = (M2C_UNK *) *temp_r6_6;
                    *temp_r6_6 = (int) (M2C_FIELD(self_b, M2C_UNK **, 4));
                    M2C_FIELD(self_b, M2C_UNK **, 4) = temp_r6_6;
                    temp_r6_7 = M2C_FIELD(arg1, M2C_UNK **, 4);
                    M2C_FIELD(arg1, M2C_UNK **, 4) = (M2C_UNK *) *temp_r6_7;
                    *temp_r6_7 = (int) (M2C_FIELD(self_b, M2C_UNK **, 4));
                    M2C_FIELD(self_b, M2C_UNK **, 4) = temp_r6_7;
                    temp_r6_8 = M2C_FIELD(arg1, M2C_UNK **, 4);
                    M2C_FIELD(arg1, M2C_UNK **, 4) = (M2C_UNK *) *temp_r6_8;
                    *temp_r6_8 = (int) (M2C_FIELD(self_b, M2C_UNK **, 4));
                    M2C_FIELD(self_b, M2C_UNK **, 4) = temp_r6_8;
                    temp_r6_9 = M2C_FIELD(arg1, M2C_UNK **, 4);
                    M2C_FIELD(arg1, M2C_UNK **, 4) = (M2C_UNK *) *temp_r6_9;
                    *temp_r6_9 = (int) (M2C_FIELD(self_b, M2C_UNK **, 4));
                    M2C_FIELD(self_b, M2C_UNK **, 4) = temp_r6_9;
                    var_ctr -= 1;
                } while (var_ctr != 0);
            }
        }
        var_ctr_2 = arg2 - var_r7;
        if (var_r7 < (s32) arg2) {
            do {
                temp_r6_10 = M2C_FIELD(arg1, M2C_UNK **, 4);
                M2C_FIELD(arg1, M2C_UNK **, 4) = (M2C_UNK *) *temp_r6_10;
                *temp_r6_10 = (int) (M2C_FIELD(self_b, M2C_UNK **, 4));
                M2C_FIELD(self_b, M2C_UNK **, 4) = temp_r6_10;
                var_ctr_2 -= 1;
            } while (var_ctr_2 != 0);
        }
    }
    M2C_FIELD(arg1, s32 *, 0) = (s32) (M2C_FIELD(arg1, s32 *, 0) - arg2);
    M2C_FIELD(self, s32 *, 0) = (s32) (M2C_FIELD(self, s32 *, 0) + arg2);
    return (u32) M2C_FIELD(self, M2C_UNK **, 4);
}

u32 fn_800D74FC(u32 self, u32 arg1, u32 arg2, u32 arg3) {
    s32 var_r7;
    u32 *var_r5;
    u32 var_r4;

    var_r4 = arg1;
    M2C_FIELD(self, M2C_UNK *, 0) = arg2;
    var_r5 = (unsigned int *) (self + 4);
    var_r7 = 0;
loop_2:
    if (var_r7 < (s32) M2C_FIELD(self, M2C_UNK *, 0)) {
        *var_r5 = var_r4;
        var_r4 += arg3;
        var_r7 += 1;
        var_r5 = (u32 *) *var_r5;
        goto loop_2;
    }
    *var_r5 = 0;
    return self;
}
