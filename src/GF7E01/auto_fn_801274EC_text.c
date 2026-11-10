#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80260458;
__declspec(section ".data") extern M2C_UNK lbl_80215B58;
extern u8 lbl_80386148;

void fn_80160030(u32);
u32 fn_800C54D8();
u32 fn_80057E34(void *);
u32 fn_8015FFD4(u32);
void fn_800C53EC(u32, u32);
void fn_8001A884(u32, void *, u32, u32);
void fn_801F7320(void *, u32, ...);
u32 fn_801275DC();

void fn_801274EC(u32 arg0) {
    u32 len;
    u32 size;
    u32 p;

    if ((u32) M2C_FIELD(&lbl_80260458, u32 *, 0) != 0) {
        fn_80160030(M2C_FIELD(&lbl_80260458, u32 *, 0));
        M2C_FIELD(&lbl_80260458, u32 *, 0) = 0U;
        M2C_FIELD(&lbl_80260458, s32 *, 0xC) = 0;
        M2C_FIELD(&lbl_80260458, s32 *, 0x10) = 0;
    }
    fn_801F7320((u8 *) &lbl_80260458 + 0x14, (u32) &lbl_80215B58, arg0);
    if ((s8) lbl_80386148 != 0) {
        len = fn_800C54D8();
    } else {
        len = fn_80057E34((u8 *) &lbl_80260458 + 0x14);
    }
    size = (len + 0x1F) & 0xFFFFFFE0;
    if (size != 0) {
        p = fn_8015FFD4(size);
        if (p != 0) {
            M2C_FIELD(&lbl_80260458, u32 *, 0) = p;
            if ((s8) lbl_80386148 != 0) {
                fn_800C53EC(p, (u32) fn_801275DC);
            } else {
                fn_8001A884(p, (u8 *) &lbl_80260458 + 0x14, size, (u32) fn_801275DC);
            }
        }
    }
}
