#include "types.h"

__declspec(section ".data") extern u8 lbl_80218B44;
__declspec(section ".data") extern u8 lbl_80218B60;
__declspec(section ".data") extern u32 (*lbl_80359578)(s32, u8*, u32);
__declspec(section ".data") extern s32 lbl_8035957C;

u32 fn_801A7468(u8* arg0)
{
    u32 (*fn)(s32);
    u32 r;
    u8* o;

    if (arg0 == NULL) {
        if (lbl_80359578 != NULL) {
            lbl_80359578(lbl_8035957C, &lbl_80218B44, 0);
        }
        return 0;
    }
    o = *(u8**)arg0;
    fn = *(u32(**)(s32))(o + 0x20);
    if (fn != NULL) {
        r = fn(*(s32*)(arg0 + 4));
    } else {
        r = 0;
        if (lbl_80359578 != NULL) {
            lbl_80359578(lbl_8035957C, &lbl_80218B60, 0);
        }
    }
    return r;
}
