#include "types.h"

__declspec(section ".rodata") extern const u8 lbl_8_rodata_A50;
extern void fn_801F7320(char*, const u8*, ...);
extern void fn_8_3B644(void*, char*, s32*);

void fn_8_37E5C(void* a, u8* b) {
    char buf[0x28];
    s32 out;
    f64 v;

    v = *(f64*)(b + 8);
    fn_801F7320(buf, &lbl_8_rodata_A50, v);
    fn_8_3B644(a, buf, &out);
}
