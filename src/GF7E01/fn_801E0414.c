#include "types.h"

__declspec(section ".data") extern u8 lbl_8021ABB8;
__declspec(section ".data") extern u8 lbl_8021ABE4;

extern s32 fn_801E5250(u8* o);
extern void fn_801E0538(char* fmt, ...);
extern s32 fn_801CDF60(u32 h);

void fn_801E0414(u8* o, s32 a)
{
    u32 h;

    if (fn_801E5250(o) == 0) {
        fn_801E0538((char*)&lbl_8021ABB8);
        return;
    }
    h = *(u32*)(o + 0x40);
    if (*(s8*)(o + 0x74) == 1 && a == 0) {
        *(u8*)(o + 0x75) = 1;
    }
    if (*(s8*)(o + 0x74) == 0 && a == 1) {
        if (fn_801CDF60(h) != 0) {
            fn_801E0538((char*)&lbl_8021ABE4);
        }
    }
    *(u8*)(o + 0x74) = a;
}
