#include "types.h"
void fn_801AF2B8(); void fn_801AE110();
__declspec(section ".data") extern s32 lbl_803657A0;
void fn_801ADC90(u8* p) {
    if (p != 0) {
        u32* a = *(u32**)(p + 0x28);
        u32* b = *(u32**)(p + 0x34);
        *(u32*)p = 0;
        fn_801AF2B8(a);
        fn_801AE110(b);
        lbl_803657A0--;
    }
}
