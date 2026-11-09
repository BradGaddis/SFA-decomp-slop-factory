#include "types.h"
extern u8 lbl_8_rodata_A00[];
extern M2C_UNK lbl_8_data_1334;
extern M2C_UNK lbl_8_data_128C;
extern M2C_UNK lbl_8_data_1900;
extern u8 *fn_8_4AB4(u32);
extern s32 fn_801F9500(void);
extern M2C_UNK fn_8_7634(void *, void *);
void fn_8_364D4(void *a0) {
    u8 *p = fn_8_4AB4(0x10);
    if (p != 0) {
        f64 d = (f64)fn_801F9500() / *(f64*)lbl_8_rodata_A00;
        *(void**)p = &lbl_8_data_1334;
        *(void**)p = &lbl_8_data_128C;
        *(u32*)(p+4) = 0;
        *(void**)p = &lbl_8_data_1900;
        *(f64*)(p+8) = d;
    }
    fn_8_7634(a0, p);
}
