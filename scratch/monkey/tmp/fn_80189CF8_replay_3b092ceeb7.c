#include "types.h"

typedef struct S_fn_80189CF8_0 {
    u8 pad_000[0x8];
    f32 f_008;
    s16 f_00C;
    s16 f_00E;
} S_fn_80189CF8_0;
extern void * fn_8018A220();
extern u8 lbl_802FCB48[];

void fn_80189CF8(S_fn_80189CF8_0 *arg0) {
    u8 *temp_r6;
    u8 *temp_r6_2;
    u8 *temp_r6_3;
    u8 *temp_r6_4;
    u8 *var_r23;
    u8 *var_r27;
    u8 *var_r28;
    u8 *var_r29;
    u8 var_r24;
    u8 var_r25;
    u8 var_r30;
    u8 var_r31;

    if ((u8) arg0 == 0xFF) {
        var_r25 = 0;
        var_r27 = lbl_802FCB48;
        do {
            if ((s8) M2C_FIELD(var_r27, u8 *, 0xC) != 0) {
                if (var_r25 == 0xFF) {
                    var_r31 = 0;
                    var_r28 = lbl_802FCB48;
                    do {
                        if ((s8) M2C_FIELD(var_r28, u8 *, 0xC) != 0) {
                            if (var_r31 == 0xFF) {
                                var_r30 = 0;
                                var_r29 = lbl_802FCB48;
                                do {
                                    if ((s8) M2C_FIELD(var_r29, u8 *, 0xC) != 0) {
                                        if (var_r30 == 0xFF) {
                                            var_r24 = 0;
                                            var_r23 = lbl_802FCB48;
                                            do {
                                                if ((s8) M2C_FIELD(var_r23, u8 *, 0xC) != 0) {
                                                    fn_80189CF8((S_fn_80189CF8_0 *) var_r24);
                                                }
                                                var_r24 += 1;
                                                var_r23 += 0x20;
                                            } while ((s32) var_r24 < 0x20);
                                        } else if (fn_8018A220((s32) var_r30) != NULL) {
                                            temp_r6 = &lbl_802FCB48[(var_r30 << 5) & 0x1FE0];
                                            M2C_FIELD(temp_r6, f32 *, 4) = (f32) M2C_FIELD(M2C_FIELD(temp_r6, void **, 0), f32 *, 8);
                                            M2C_FIELD(temp_r6, s16 *, 8) = (s16) M2C_FIELD(M2C_FIELD(temp_r6, void **, 0), s16 *, 0xC);
                                            M2C_FIELD(temp_r6, s8 *, 0xC) = 1;
                                            if ((s16) M2C_FIELD(temp_r6, s16 *, 0xA) != (s16) M2C_FIELD(M2C_FIELD(temp_r6, void **, 0), s16 *, 0xE)) {
                                                M2C_FIELD(temp_r6, s32 *, 0x1C) = 1;
                                                M2C_FIELD(temp_r6, s16 *, 0xA) = (s16) M2C_FIELD(M2C_FIELD(temp_r6, void **, 0), s16 *, 0xE);
                                            }
                                        }
                                    }
                                    var_r30 += 1;
                                    var_r29 += 0x20;
                                } while ((s32) var_r30 < 0x20);
                            } else if (fn_8018A220((s32) var_r31) != NULL) {
                                temp_r6_2 = &lbl_802FCB48[(var_r31 << 5) & 0x1FE0];
                                M2C_FIELD(temp_r6_2, f32 *, 4) = (f32) M2C_FIELD(M2C_FIELD(temp_r6_2, void **, 0), f32 *, 8);
                                M2C_FIELD(temp_r6_2, s16 *, 8) = (s16) M2C_FIELD(M2C_FIELD(temp_r6_2, void **, 0), s16 *, 0xC);
                                M2C_FIELD(temp_r6_2, s8 *, 0xC) = 1;
                                if ((s16) M2C_FIELD(temp_r6_2, s16 *, 0xA) != (s16) M2C_FIELD(M2C_FIELD(temp_r6_2, void **, 0), s16 *, 0xE)) {
                                    M2C_FIELD(temp_r6_2, s32 *, 0x1C) = 1;
                                    M2C_FIELD(temp_r6_2, s16 *, 0xA) = (s16) M2C_FIELD(M2C_FIELD(temp_r6_2, void **, 0), s16 *, 0xE);
                                }
                            }
                        }
                        var_r31 += 1;
                        var_r28 += 0x20;
                    } while ((s32) var_r31 < 0x20);
                } else if (fn_8018A220((s32) var_r25) != NULL) {
                    temp_r6_3 = &lbl_802FCB48[(var_r25 << 5) & 0x1FE0];
                    M2C_FIELD(temp_r6_3, f32 *, 4) = (f32) M2C_FIELD(M2C_FIELD(temp_r6_3, void **, 0), f32 *, 8);
                    M2C_FIELD(temp_r6_3, s16 *, 8) = (s16) M2C_FIELD(M2C_FIELD(temp_r6_3, void **, 0), s16 *, 0xC);
                    M2C_FIELD(temp_r6_3, s8 *, 0xC) = 1;
                    if ((s16) M2C_FIELD(temp_r6_3, s16 *, 0xA) != (s16) M2C_FIELD(M2C_FIELD(temp_r6_3, void **, 0), s16 *, 0xE)) {
                        M2C_FIELD(temp_r6_3, s32 *, 0x1C) = 1;
                        M2C_FIELD(temp_r6_3, s16 *, 0xA) = (s16) M2C_FIELD(M2C_FIELD(temp_r6_3, void **, 0), s16 *, 0xE);
                    }
                }
            }
            var_r25 += 1;
            var_r27 += 0x20;
        } while ((s32) var_r25 < 0x20);
        return;
    }
    if (fn_8018A220((s32) (u8) arg0) == NULL) {
        return;
    }
    temp_r6_4 = &lbl_802FCB48[((s32) arg0 << 5) & 0x1FE0];
    M2C_FIELD(temp_r6_4, f32 *, 4) = (f32) M2C_FIELD(M2C_FIELD(temp_r6_4, void **, 0), f32 *, 8);
    M2C_FIELD(temp_r6_4, s16 *, 8) = (s16) M2C_FIELD(M2C_FIELD(temp_r6_4, void **, 0), s16 *, 0xC);
    M2C_FIELD(temp_r6_4, s8 *, 0xC) = 1;
    if ((s16) M2C_FIELD(temp_r6_4, s16 *, 0xA) != (s16) M2C_FIELD(M2C_FIELD(temp_r6_4, void **, 0), s16 *, 0xE)) {
        M2C_FIELD(temp_r6_4, s32 *, 0x1C) = 1;
        M2C_FIELD(temp_r6_4, s16 *, 0xA) = (s16) M2C_FIELD(M2C_FIELD(temp_r6_4, void **, 0), s16 *, 0xE);
    }
}