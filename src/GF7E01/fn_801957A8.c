#include "types.h"

void fn_80195A6C();
void *fn_801E167C(void *);
void fn_801FA8E4(void *, u32);
u32 fn_80159928(u32, u32, u32, u32, u32);
u32 fn_801759A0();
__declspec(section ".data") extern M2C_UNK lbl_80335F60;
extern u32 lbl_80386B60;

u32 fn_801957A8(u32 arg0) {
    u32 var_r3;
    void *obj;

    var_r3 = arg0;
    if (M2C_FIELD(&lbl_80335F60, u32 *, 0x50) == 0) {
        obj = fn_801E167C((u8 *) &lbl_80335F60 + 0x20);
        M2C_FIELD(&lbl_80335F60, void **, 0x50) = obj;
        (*(void (**)(void *, u32))(*(u8 **) obj + 0x18))(obj, arg0);
        M2C_FIELD(&lbl_80335F60, s32 *, 0x17C) = 1;
        fn_801FA8E4((u8 *) &lbl_80335F60 + 0xF8, arg0);
        M2C_FIELD(&lbl_80335F60, u32 *, 0xF4) =
            fn_80159928((u32)(u16) M2C_FIELD(&lbl_80335F60, s32 *, 0x28),
                        (u32)(u16) M2C_FIELD(&lbl_80335F60, s32 *, 0x2C), 6, 0, 0);
        var_r3 = fn_801759A0(fn_80195A6C);
        lbl_80386B60 = var_r3;
    }
    return var_r3;
}
