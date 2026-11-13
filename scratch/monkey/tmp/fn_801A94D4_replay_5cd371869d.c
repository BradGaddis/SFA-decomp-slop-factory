#include "types.h"
extern u32 fn_801A971C();

__declspec(section ".data") extern M2C_UNK lbl_80218F00;
__declspec(section ".data") extern M2C_UNK lbl_802971E0;
__declspec(section ".data") extern M2C_UNK lbl_8035E22C;

u32 fn_801A94D4(u32 arg0, u32 arg1) {
    M2C_UNK *var_r4;
    s32 var_ctr;
    s32 var_r3;
    u8 *temp_r4;
    u8 *temp_r4_2;
    u8 *temp_r4_3;
    u8 *temp_r4_4;
    u8 *temp_r4_5;
    u8 *temp_r4_6;
    void *var_r28;

    fn_801A8D30();
    var_r4 = &lbl_8035E22C;
    var_r3 = 0;
    var_ctr = 4;
loop_1:
    if ((s32) M2C_FIELD(var_r4, s32 *, 4) != 0) {
        var_r3 += 1;
        temp_r4 = (unsigned char *)(var_r4 + 0x24);
        if ((s32) M2C_FIELD(var_r4, s32 *, 0x28) != 0) {
            var_r3 += 1;
            temp_r4_2 = temp_r4 + 0x24;
            if ((s32) M2C_FIELD(temp_r4, s32 *, 0x28) != 0) {
                var_r3 += 1;
                temp_r4_3 = temp_r4_2 + 0x24;
                if ((s32) M2C_FIELD(temp_r4_2, s32 *, 0x28) != 0) {
                    var_r3 += 1;
                    temp_r4_4 = temp_r4_3 + 0x24;
                    if ((s32) M2C_FIELD(temp_r4_3, s32 *, 0x28) != 0) {
                        var_r3 += 1;
                        temp_r4_5 = temp_r4_4 + 0x24;
                        if ((s32) M2C_FIELD(temp_r4_4, s32 *, 0x28) != 0) {
                            var_r3 += 1;
                            temp_r4_6 = temp_r4_5 + 0x24;
                            if ((s32) M2C_FIELD(temp_r4_5, s32 *, 0x28) != 0) {
                                var_r3 += 1;
                                if ((s32) M2C_FIELD(temp_r4_6, s32 *, 0x28) != 0) {
                                    var_r4 = (int *)(temp_r4_6 + 0x24 + 0x24);
                                    var_r3 += 1;
                                    var_ctr -= 1;
                                    if (var_ctr != 0) {
                                        goto loop_1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (var_r3 == 0x20) {
        var_r28 = NULL;
    } else {
        var_r28 = (u8 *)&lbl_8035E22C + (var_r3 * 0x24);
        M2C_FIELD(var_r28, s32 *, 4) = 1;
        M2C_FIELD(var_r28, M2C_UNK **, 0) = &lbl_802971E0;
        M2C_FIELD(var_r28, u32 *, 0x14) = arg0;
        M2C_FIELD(var_r28, u32 *, 0x18) = arg1;
        M2C_FIELD(var_r28, M2C_UNK **, 8) = &lbl_80218F00;
        M2C_FIELD(var_r28, void (**)(), 0x1C) = (void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))(fn_801A971C)))))))))))))))))))));
        M2C_FIELD(var_r28, void **, 0x20) = var_r28;
        if (var_r28 == NULL) {
            fn_801AA8A0((s32) ((u8 *)&lbl_80218F00 + 0x278));
        } else if ((s32) M2C_FIELD(var_r28, s32 *, 4) == 0) {
            fn_801AA8A0((s32) ((u8 *)&lbl_80218F00 + 0x2A4));
        } else {
            M2C_FIELD(var_r28, u32 *, 0xC) = (u32) M2C_FIELD(var_r28, u32 *, 0x18);
            M2C_FIELD(var_r28, s32 *, 0x10) = 0;
        }
    }
    fn_801A8CE4();
    return (u32) var_r28;
}
