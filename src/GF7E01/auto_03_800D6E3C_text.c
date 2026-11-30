#include "types.h"

__declspec(section ".data") extern u8 lbl_80213C68[];
extern const f32 lbl_8038946C;
extern const f32 lbl_80389474;

void fn_800D6E3C(u8 *arg0) {
    M2C_FIELD(arg0, f32 *, 4) = (f32) lbl_80389474;
}

void fn_800D6E48(u8 *arg0, u8 *arg1) {
    f32 src48 = M2C_FIELD(arg1, f32 *, 4);
    f32 c48 = lbl_8038946C;
    M2C_FIELD(arg0, f32 *, 0) = (f32) -src48;
    M2C_FIELD(arg0, f32 *, 4) = (f32) c48;
}

void fn_800D6E60(u8 *arg0) {
    f32 c60 = lbl_80389474;
    f32 d60 = lbl_8038946C;
    M2C_FIELD(arg0, f32 *, 0) = (f32) c60;
    M2C_FIELD(arg0, f32 *, 4) = (f32) d60;
}

typedef struct { u32 w[12]; } SFA_Copy48;

u32 fn_800D6E74(u8 *arg0, u32 arg1, u32 arg2) {
    u8 *header;
    u8 off4;
    u32 check;
    u8 *node;
    u8 *node_head;
    u8 off6;
    u32 *link;
    u8 *cur;
    u8 off5;
    u32 new_link;
    u8 off4b;
    u32 *clear4;
    u8 off5b;
    u32 *clear5;
    u8 off9;
    u8 *dst;
    u8 off7;
    u8 *src;
    u8 off8;
    u8 offa;
    u8 *srcf;
    u8 *dstf;
    s32 kind;

    header = (u8 *) M2C_FIELD(arg0, u32 *, 0);
    off4 = M2C_FIELD(header, u8 *, 4);
    check = off4 != 0 ? M2C_FIELD(arg0 + off4, u32 *, 0) : 0U;
    if (check == 0U) {
        return (u32) arg0;
    }
    node = (u8 *) (off4 != 0 ? M2C_FIELD(arg0 + off4, u32 *, 0) : 0U);
    node_head = (u8 *) M2C_FIELD(node, u32 *, 0);
    off6 = M2C_FIELD(node_head, u8 *, 6);
    link = off6 != 0 ? (u32 *) (node + off6) : NULL;
    while ((cur = (u8 *) M2C_FIELD(link, u32 *, 0)) != (u8 *) arg0) {
        u8 *cur_head = (u8 *) M2C_FIELD(cur, u32 *, 0);
        u8 off5cur = M2C_FIELD(cur_head, u8 *, 5);
        link = off5cur != 0 ? (u32 *) (cur + off5cur) : NULL;
    }
    off5 = M2C_FIELD(header, u8 *, 5);
    new_link = off5 != 0 ? M2C_FIELD(arg0 + off5, u32 *, 0) : 0U;
    *link = new_link;

    off4b = M2C_FIELD((u8 *) M2C_FIELD(arg0, u32 *, 0), u8 *, 4);
    clear4 = off4b != 0 ? (u32 *) (arg0 + off4b) : NULL;
    *clear4 = 0;

    off5b = M2C_FIELD((u8 *) M2C_FIELD(arg0, u32 *, 0), u8 *, 5);
    clear5 = NULL;
    if (off5b != 0) {
        clear5 = (u32 *) (arg0 + off5b);
    }
    *clear5 = 0;

    off9 = M2C_FIELD((u8 *) M2C_FIELD(arg0, u32 *, 0), u8 *, 9);
    dst = NULL;
    if (off9 != 0) {
        dst = arg0 + off9;
    }
    if (dst != NULL) {
        off7 = M2C_FIELD((u8 *) M2C_FIELD(arg0, u32 *, 0), u8 *, 7);
        src = NULL;
        if (off7 != 0) {
            src = arg0 + off7;
        }
        *(SFA_Copy48 *) dst = *(SFA_Copy48 *) src;
    } else {
        off8 = M2C_FIELD((u8 *) M2C_FIELD(arg0, u32 *, 0), u8 *, 8);
        offa = M2C_FIELD((u8 *) M2C_FIELD(arg0, u32 *, 0), u8 *, 0xA);
        srcf = arg0 + off8;
        dstf = arg0 + offa;
        M2C_FIELD(dstf, f32 *, 0) = M2C_FIELD(srcf, f32 *, 0);
        M2C_FIELD(dstf, f32 *, 4) = M2C_FIELD(srcf, f32 *, 4);
        M2C_FIELD(dstf, f32 *, 8) = M2C_FIELD(srcf, f32 *, 8);
    }

    kind = M2C_FIELD((u8 *) M2C_FIELD(arg0, u32 *, 0), s32 *, 0);
    if (kind == 2) {
        return (u32) arg0;
    }
    if (kind == 1) {
        M2C_FIELD(arg0, u32 *, 0) = (u32) ((u8 *) &lbl_80213C68 + 0x30);
        return (u32) arg0;
    }
    if (kind == 3) {
        M2C_FIELD(arg0, u32 *, 0) = (u32) ((u8 *) &lbl_80213C68 + 0x3C);
        return (u32) arg0;
    }
    return (u32) arg0;

    return (u32) arg0;
}

u32 fn_800D7080(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    s32 *var_r3;
    s32 *var_r3_2;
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
    u8 temp_r0;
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

    M2C_FIELD(arg0, M2C_UNK *, 0) = (int) ((void *) ((u8 *)&lbl_80213C68 + (arg1 * 0xC)));
    if ((s32) arg1 != 2) {
        if ((s32) arg1 < 2) {
            if ((s32) arg1 != 0) {
                if ((s32) arg1 < 0) {
                    return arg0;
                }
                temp_r0 = M2C_FIELD(M2C_FIELD(arg0, M2C_UNK *, 0), u8 *, 4);
                if (!(temp_r0 != 0)) {
            return arg0;
        }
            var_r4 = (unsigned int *) (arg0 + temp_r0);
            } else {
            var_r4 = NULL;
            }
            *var_r4 = arg2;
            if ((arg2 == 0)) {
            temp_r0_2 = M2C_FIELD(M2C_FIELD(arg0, M2C_UNK *, 0), u8 *, 5);
            if (temp_r0_2 != 0) {
            var_r3_3 = (int *) (arg0 + temp_r0_2);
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
            temp_r4 = M2C_FIELD(M2C_FIELD(arg0, M2C_UNK *, 0), u8 *, 5);
            if (temp_r4 != 0) {
            var_r4_2 = (int *) (arg0 + temp_r4);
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
            *var_r4_3 = arg0;
            return arg0;
            }
            /* Duplicate return node #52. Try simplifying control flow for better match */
            return arg0;
            }
            if ((s32) arg1 < 4) {
            temp_r0_5 = M2C_FIELD(M2C_FIELD(arg0, M2C_UNK *, 0), u8 *, 4);
            if (temp_r0_5 != 0) {
            var_r4_4 = (unsigned int *) (arg0 + temp_r0_5);
            } else {
            var_r4_4 = NULL;
            }
            *var_r4_4 = arg2;
            if (arg2 == 0) {
            temp_r0_6 = M2C_FIELD(M2C_FIELD(arg0, M2C_UNK *, 0), u8 *, 5);
            if (temp_r0_6 != 0) {
            var_r4_5 = (int *) (arg0 + temp_r0_6);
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
            temp_r4_2 = M2C_FIELD(M2C_FIELD(arg0, M2C_UNK *, 0), u8 *, 5);
            if (temp_r4_2 != 0) {
            var_r4_6 = (int *) (arg0 + temp_r4_2);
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
            *var_r4_7 = arg0;
            }
            temp_r0_9 = M2C_FIELD(M2C_FIELD(arg0, M2C_UNK *, 0), u8 *, 6);
            if (temp_r0_9 != 0) {
            var_r3_2 = (int *) (arg0 + temp_r0_9);
            } else {
            var_r3_2 = NULL;
            }
            *var_r3_2 = 0;
            return (u32) var_r3_2;
    }
    temp_r0_10 = M2C_FIELD(M2C_FIELD(arg0, M2C_UNK *, 0), u8 *, 6);
    if (temp_r0_10 != 0) {
        var_r3 = (int *) (arg0 + temp_r0_10);
    } else {
        var_r3 = NULL;
    }
    *var_r3 = 0;
    return (u32) var_r3;
}

u32 fn_800D7268(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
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
        temp_r8 = arg3 - 8;
        if ((s32) arg3 > 8) {
            var_ctr = (u32) (temp_r8 + 7) >> 3U;
            if (temp_r8 > 0) {
                do {
                    temp_r8_2 = (int *) (M2C_FIELD(arg2, M2C_UNK *, 0));
                    var_r7 += 8;
                    M2C_FIELD(arg2, M2C_UNK *, 0) = (int) ((M2C_UNK *) *temp_r8_2);
                    *temp_r8_2 = (int) (M2C_FIELD(arg0, M2C_UNK **, 4));
                    M2C_FIELD(arg0, M2C_UNK **, 4) = temp_r8_2;
                    temp_r8_3 = (int *) (M2C_FIELD(arg2, M2C_UNK *, 0));
                    M2C_FIELD(arg2, M2C_UNK *, 0) = (int) ((M2C_UNK *) *temp_r8_3);
                    *temp_r8_3 = (int) (M2C_FIELD(arg0, M2C_UNK **, 4));
                    M2C_FIELD(arg0, M2C_UNK **, 4) = temp_r8_3;
                    temp_r8_4 = (int *) (M2C_FIELD(arg2, M2C_UNK *, 0));
                    M2C_FIELD(arg2, M2C_UNK *, 0) = (int) ((M2C_UNK *) *temp_r8_4);
                    *temp_r8_4 = (int) (M2C_FIELD(arg0, M2C_UNK **, 4));
                    M2C_FIELD(arg0, M2C_UNK **, 4) = temp_r8_4;
                    temp_r8_5 = (int *) (M2C_FIELD(arg2, M2C_UNK *, 0));
                    M2C_FIELD(arg2, M2C_UNK *, 0) = (int) ((M2C_UNK *) *temp_r8_5);
                    *temp_r8_5 = (int) (M2C_FIELD(arg0, M2C_UNK **, 4));
                    M2C_FIELD(arg0, M2C_UNK **, 4) = temp_r8_5;
                    temp_r8_6 = (int *) (M2C_FIELD(arg2, M2C_UNK *, 0));
                    M2C_FIELD(arg2, M2C_UNK *, 0) = (int) ((M2C_UNK *) *temp_r8_6);
                    *temp_r8_6 = (int) (M2C_FIELD(arg0, M2C_UNK **, 4));
                    M2C_FIELD(arg0, M2C_UNK **, 4) = temp_r8_6;
                    temp_r8_7 = (int *) (M2C_FIELD(arg2, M2C_UNK *, 0));
                    M2C_FIELD(arg2, M2C_UNK *, 0) = (int) ((M2C_UNK *) *temp_r8_7);
                    *temp_r8_7 = (int) (M2C_FIELD(arg0, M2C_UNK **, 4));
                    M2C_FIELD(arg0, M2C_UNK **, 4) = temp_r8_7;
                    temp_r8_8 = (int *) (M2C_FIELD(arg2, M2C_UNK *, 0));
                    M2C_FIELD(arg2, M2C_UNK *, 0) = (int) ((M2C_UNK *) *temp_r8_8);
                    *temp_r8_8 = (int) (M2C_FIELD(arg0, M2C_UNK **, 4));
                    M2C_FIELD(arg0, M2C_UNK **, 4) = temp_r8_8;
                    temp_r8_9 = (int *) (M2C_FIELD(arg2, M2C_UNK *, 0));
                    M2C_FIELD(arg2, M2C_UNK *, 0) = (int) ((M2C_UNK *) *temp_r8_9);
                    *temp_r8_9 = (int) (M2C_FIELD(arg0, M2C_UNK **, 4));
                    M2C_FIELD(arg0, M2C_UNK **, 4) = temp_r8_9;
                    var_ctr -= 1;
                } while (var_ctr != 0);
            }
        }
        var_ctr_2 = arg3 - var_r7;
        if (var_r7 < (s32) arg3) {
            do {
                temp_r7 = (int *) (M2C_FIELD(arg2, M2C_UNK *, 0));
                M2C_FIELD(arg2, M2C_UNK *, 0) = (int) ((M2C_UNK *) *temp_r7);
                *temp_r7 = (int) (M2C_FIELD(arg0, M2C_UNK **, 4));
                M2C_FIELD(arg0, M2C_UNK **, 4) = temp_r7;
                var_ctr_2 -= 1;
            } while (var_ctr_2 != 0);
        }
    }
    M2C_FIELD(arg1, M2C_UNK *, 0) = (s32) (M2C_FIELD(arg1, M2C_UNK *, 0) - arg3);
    M2C_FIELD(arg0, s32 *, 0) = (s32) (M2C_FIELD(arg0, s32 *, 0) + arg3);
    return (u32) M2C_FIELD(arg0, M2C_UNK **, 4);
}

u32 fn_800D73A8(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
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
        temp_r6 = arg2 - 8;
        if ((s32) arg2 > 8) {
            var_ctr = (u32) (temp_r6 + 7) >> 3U;
            if (temp_r6 > 0) {
                do {
                    temp_r6_2 = M2C_FIELD(arg1, M2C_UNK **, 4);
                    var_r7 += 8;
                    M2C_FIELD(arg1, M2C_UNK **, 4) = (M2C_UNK *) *temp_r6_2;
                    *temp_r6_2 = (int) (M2C_FIELD(arg0, M2C_UNK **, 4));
                    M2C_FIELD(arg0, M2C_UNK **, 4) = temp_r6_2;
                    temp_r6_3 = M2C_FIELD(arg1, M2C_UNK **, 4);
                    M2C_FIELD(arg1, M2C_UNK **, 4) = (M2C_UNK *) *temp_r6_3;
                    *temp_r6_3 = (int) (M2C_FIELD(arg0, M2C_UNK **, 4));
                    M2C_FIELD(arg0, M2C_UNK **, 4) = temp_r6_3;
                    temp_r6_4 = M2C_FIELD(arg1, M2C_UNK **, 4);
                    M2C_FIELD(arg1, M2C_UNK **, 4) = (M2C_UNK *) *temp_r6_4;
                    *temp_r6_4 = (int) (M2C_FIELD(arg0, M2C_UNK **, 4));
                    M2C_FIELD(arg0, M2C_UNK **, 4) = temp_r6_4;
                    temp_r6_5 = M2C_FIELD(arg1, M2C_UNK **, 4);
                    M2C_FIELD(arg1, M2C_UNK **, 4) = (M2C_UNK *) *temp_r6_5;
                    *temp_r6_5 = (int) (M2C_FIELD(arg0, M2C_UNK **, 4));
                    M2C_FIELD(arg0, M2C_UNK **, 4) = temp_r6_5;
                    temp_r6_6 = M2C_FIELD(arg1, M2C_UNK **, 4);
                    M2C_FIELD(arg1, M2C_UNK **, 4) = (M2C_UNK *) *temp_r6_6;
                    *temp_r6_6 = (int) (M2C_FIELD(arg0, M2C_UNK **, 4));
                    M2C_FIELD(arg0, M2C_UNK **, 4) = temp_r6_6;
                    temp_r6_7 = M2C_FIELD(arg1, M2C_UNK **, 4);
                    M2C_FIELD(arg1, M2C_UNK **, 4) = (M2C_UNK *) *temp_r6_7;
                    *temp_r6_7 = (int) (M2C_FIELD(arg0, M2C_UNK **, 4));
                    M2C_FIELD(arg0, M2C_UNK **, 4) = temp_r6_7;
                    temp_r6_8 = M2C_FIELD(arg1, M2C_UNK **, 4);
                    M2C_FIELD(arg1, M2C_UNK **, 4) = (M2C_UNK *) *temp_r6_8;
                    *temp_r6_8 = (int) (M2C_FIELD(arg0, M2C_UNK **, 4));
                    M2C_FIELD(arg0, M2C_UNK **, 4) = temp_r6_8;
                    temp_r6_9 = M2C_FIELD(arg1, M2C_UNK **, 4);
                    M2C_FIELD(arg1, M2C_UNK **, 4) = (M2C_UNK *) *temp_r6_9;
                    *temp_r6_9 = (int) (M2C_FIELD(arg0, M2C_UNK **, 4));
                    M2C_FIELD(arg0, M2C_UNK **, 4) = temp_r6_9;
                    var_ctr -= 1;
                } while (var_ctr != 0);
            }
        }
        var_ctr_2 = arg2 - var_r7;
        if (var_r7 < (s32) arg2) {
            do {
                temp_r6_10 = M2C_FIELD(arg1, M2C_UNK **, 4);
                M2C_FIELD(arg1, M2C_UNK **, 4) = (M2C_UNK *) *temp_r6_10;
                *temp_r6_10 = (int) (M2C_FIELD(arg0, M2C_UNK **, 4));
                M2C_FIELD(arg0, M2C_UNK **, 4) = temp_r6_10;
                var_ctr_2 -= 1;
            } while (var_ctr_2 != 0);
        }
    }
    M2C_FIELD(arg1, s32 *, 0) = (s32) (M2C_FIELD(arg1, s32 *, 0) - arg2);
    M2C_FIELD(arg0, s32 *, 0) = (s32) (M2C_FIELD(arg0, s32 *, 0) + arg2);
    return (u32) M2C_FIELD(arg0, M2C_UNK **, 4);
}

u32 fn_800D74FC(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    s32 var_r7;
    u32 *var_r5;
    u32 var_r4;

    var_r4 = arg1;
    M2C_FIELD(arg0, M2C_UNK *, 0) = arg2;
    var_r5 = (unsigned int *) (arg0 + 4);
    var_r7 = 0;
    while (var_r7 < (s32) M2C_FIELD(arg0, M2C_UNK *, 0)) {
        *var_r5 = var_r4;
        var_r4 += arg3;
        var_r7 += 1;
        var_r5 = (u32 *) *var_r5;
    }
    *var_r5 = 0;
    return arg0;
}