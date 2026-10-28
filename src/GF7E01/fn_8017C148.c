#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80295B6C;
__declspec(section ".data") extern M2C_UNK lbl_80295BA8;
__declspec(section ".data") extern M2C_UNK lbl_80295C34;

extern void fn_8017C3F0(u32);
extern void fn_8017C24C();
extern void fn_801EF160(u32, u32);
extern void fn_801778A0(void *);

u32 fn_8017C148(u32 arg0, u32 arg1) {
    u32 var_r0;
    u32 var_r5;

    if (arg0 != 0) {
        M2C_FIELD(arg0, M2C_UNK **, 0x8C) = &lbl_80295BA8;
        if (((arg0 + 0x90) != 0) && (M2C_FIELD(arg0, u32 *, 0x90) != 0)) {
            fn_8017C3F0(arg0 + 0x90);
        }
        if (arg0 != 0) {
            if (M2C_FIELD(arg0, u32 *, 0) != 0) {
                if (M2C_FIELD(arg0, u32 *, 0) != 0) {
                    fn_801EF160(M2C_FIELD(arg0, u32 *, 0), (u32) fn_8017C24C);
                }
                M2C_FIELD(arg0, u32 *, 0) = 0;
                M2C_FIELD(arg0, u32 *, 0x84) = 0;
            }
            if ((arg0 + 0x44) != 0) {
                var_r0 = arg0 + 0x4C;
                if (var_r0 != 0) {
                    M2C_FIELD(arg0, M2C_UNK **, 0x4C) = &lbl_80295C34;
                    if (var_r0 != 0) {
                        M2C_FIELD(arg0, M2C_UNK **, 0x4C) = &lbl_80295B6C;
                    }
                }
            }
            if ((arg0 + 4) != 0) {
                var_r5 = arg0 + 0xC;
                if (var_r5 != 0) {
                    M2C_FIELD(arg0, M2C_UNK **, 0xC) = &lbl_80295C34;
                    if (var_r5 != 0) {
                        M2C_FIELD(arg0, M2C_UNK **, 0xC) = &lbl_80295B6C;
                    }
                }
            }
        }
        if ((s16) arg1 > 0) {
            fn_801778A0((void *) arg0);
        }
    }
    return arg0;
}
