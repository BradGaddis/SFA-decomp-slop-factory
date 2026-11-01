#include "types.h"

extern u8 lbl_21_bss_8500[];
extern void fn_21_9740(u32 a, u8* p);
extern void fn_8012F134(u8* p, u32 size);
extern void fn_80143700(u32 handle);
extern void fn_80143744(u8* p, u32 size);

void fn_21_9800(void) {
    u8* b;
    u8* p;

    b = lbl_21_bss_8500;
    if (*(s8*)(b + 0x1921) == 0) {
        *(u8*)(b + 0x1920) = 0;
        *(u8*)(b + 0x1921) = 1;
    }
    p = b + 0x20;
    fn_21_9740(0x320, p + *(u8*)(b + 0x1920) * 0xC80);
    p = b + 0x20;
    fn_8012F134(p + *(u8*)(b + 0x1920) * 0xC80, 0xC80);
    if (*(u32*)(b + 0) != 0) {
        *(u32*)(b + 0) = 0;
        fn_80143700(*(u32*)(b + 4));
    } else {
        p = b + 0x20;
        fn_80143744(p + *(u8*)(b + 0x1920) * 0xC80, 0xC80);
    }
    *(u8*)(b + 0x1920) = 1 - *(u8*)(b + 0x1920);
}
