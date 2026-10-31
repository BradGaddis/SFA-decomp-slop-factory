#include "types.h"

__declspec(section ".data") extern u8 lbl_80216038;
__declspec(section ".data") extern u16 lbl_80326960[];
extern u32 lbl_80385A54;
extern u32 lbl_80386B18;

extern u32 fn_8018D354(u8* o, u32 a, u16* b);
extern void fn_8018CE8C(char* fmt, ...);

u32 fn_8018D050(u8* arg0, u32* arg1, u16* arg2)
{
    u32 r;
    u32 t;

    if (lbl_80385A54 + *(s32*)(arg0 + 0xC) > lbl_80386B18) {
        return 0x8000001F;
    }
    if (arg2 == 0) {
        return 0x80000000;
    }
    r = fn_8018D354(arg0, lbl_80385A54, arg2) >> 31;
    if (r != 0) {
        return r;
    }
    lbl_80326960[*arg2] = 2;
    *arg1 = lbl_80385A54;
    t = lbl_80385A54 + *(s32*)(arg0 + 0xC);
    lbl_80385A54 = t;
    fn_8018CE8C((char*)&lbl_80216038, t);
    return 0;
}
