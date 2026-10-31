#include "types.h"

typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

__declspec(section ".data") extern u8 lbl_8021BAE0;
__declspec(section ".data") extern u8 lbl_8021BB08;

extern s32 fn_801E5250(u8* o);
extern void fn_801E0538(const char* fmt, ...);
extern void fn_801E5338(u8* o);
extern s32 fn_801D7034(u32 h);
extern s32 fn_801E3E14(s32 x);
extern void fn_801E6118(u8* p);
extern void fn_801E07D8(u32 h);
extern void fn_801A834C(u32* p);
extern void fn_801E0414(u8* o, u32 v);

void fn_801E44B0(u8* o)
{
    u32 h;
    u32 v;

    if (fn_801E5250(o) == 0) {
        fn_801E0538((char*)&lbl_8021BAE0);
        return;
    }
    h = *(u32*)(o + 0x40);
    if (h != 0) {
        fn_801E5338(o);
        *(s32*)(o + 8) = 0;
        if (fn_801D7034(h) != 0) {
            fn_801E3E14(-0x134);
            fn_801E0538((char*)&lbl_8021BB08);
        }
        fn_801E6118(o + 0x294);
        *(s32*)(o + 0x2B4) = 0;
        v = *(u32*)(o + 0x44);
        if (v != 0) {
            fn_801E07D8(v);
        }
        fn_801A834C(*(u32**)(o + 0x4C));
    }
    fn_801E0414(o, 0);
    *(s32*)(o + 0x78) = 0;
    fn_801A834C(*(u32**)(o + 0x4C));
}
