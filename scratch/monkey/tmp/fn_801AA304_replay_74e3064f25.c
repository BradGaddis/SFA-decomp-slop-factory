#include "types.h"
extern u32 fn_801AA554();

__declspec(section ".data") extern M2C_UNK lbl_802192E8;
__declspec(section ".data") extern M2C_UNK lbl_80297210;
__declspec(section ".data") extern M2C_UNK lbl_8035E6B4;

u32 fn_801AA304(u32 arg0, u32 arg1, u32 arg2) {
    M2C_UNK *var_r4;
    s32 var_ctr;
    s32 var_r3;
    u8 *temp_r4;
    u8 *temp_r4_2;
    u8 *temp_r4_3;
    u8 *temp_r4_4;
    u8 *temp_r4_5;
    u8 *temp_r4_6;
    void *var_r27;

    fn_801A8D30();
    var_r4 = &lbl_8035E6B4;
    var_r3 = 0;
    var_ctr = 0x20;
loop_1:
    if ((s32) M2C_FIELD(var_r4, s32 *, 4) != 0) {
        var_r3 += 1;
        temp_r4 = (unsigned char *)(var_r4 + 0x40);
        if ((s32) M2C_FIELD(var_r4, s32 *, 0x44) != 0) {
            var_r3 += 1;
            temp_r4_2 = temp_r4 + 0x40;
            if ((s32) M2C_FIELD(temp_r4, s32 *, 0x44) != 0) {
                var_r3 += 1;
                temp_r4_3 = temp_r4_2 + 0x40;
                if ((s32) M2C_FIELD(temp_r4_2, s32 *, 0x44) != 0) {
                    var_r3 += 1;
                    temp_r4_4 = temp_r4_3 + 0x40;
                    if ((s32) M2C_FIELD(temp_r4_3, s32 *, 0x44) != 0) {
                        var_r3 += 1;
                        temp_r4_5 = temp_r4_4 + 0x40;
                        if ((s32) M2C_FIELD(temp_r4_4, s32 *, 0x44) != 0) {
                            var_r3 += 1;
                            temp_r4_6 = temp_r4_5 + 0x40;
                            if ((s32) M2C_FIELD(temp_r4_5, s32 *, 0x44) != 0) {
                                var_r3 += 1;
                                if ((s32) M2C_FIELD(temp_r4_6, s32 *, 0x44) != 0) {
                                    var_r4 = (int *)(temp_r4_6 + 0x40 + 0x40);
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
    if (var_r3 == 0x100) {
        var_r27 = NULL;
    } else {
        var_r27 = (u8 *)&lbl_8035E6B4 + (var_r3 << 6);
        M2C_FIELD(var_r27, s32 *, 4) = 1;
        M2C_FIELD(var_r27, M2C_UNK **, 0) = &lbl_80297210;
        M2C_FIELD(var_r27, u32 *, 0x1C) = arg0;
        M2C_FIELD(var_r27, u32 *, 0x20) = arg1;
        M2C_FIELD(var_r27, u32 *, 0x24) = arg2;
        M2C_FIELD(var_r27, void **, 8) = (void *) ((u8 *)&lbl_802192E8 + 0x2C);
        M2C_FIELD(var_r27, void (**)(), 0x38) = (void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))(fn_801AA554)))))))))))))))))))));
        M2C_FIELD(var_r27, void **, 0x3C) = var_r27;
        if (var_r27 == NULL) {
            fn_801AA8A0((s32) ((u8 *)&lbl_802192E8 + 0x3F4));
        } else if ((s32) M2C_FIELD(var_r27, s32 *, 4) == 0) {
            fn_801AA8A0((s32) ((u8 *)&lbl_802192E8 + 0x420));
        } else {
            M2C_FIELD(var_r27, s32 *, 0xC) = 0;
            M2C_FIELD(var_r27, u32 *, 0x10) = (u32) M2C_FIELD(var_r27, u32 *, 0x20);
            M2C_FIELD(var_r27, s32 *, 0x14) = 0;
            M2C_FIELD(var_r27, s32 *, 0x18) = 0;
            M2C_FIELD(var_r27, s32 *, 0x28) = 0;
            M2C_FIELD(var_r27, s32 *, 0x2C) = 0;
            M2C_FIELD(var_r27, s32 *, 0x30) = 0;
            M2C_FIELD(var_r27, s32 *, 0x34) = 0;
        }
    }
    fn_801A8CE4();
    return (u32) var_r27;
}
