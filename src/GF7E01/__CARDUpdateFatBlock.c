#include "types.h"

extern u8 lbl_802F9820[];
extern void __CARDCheckSum(u8 *, u32, u8 *, u8 *);
extern void fn_8012F134(u8 *, u32);
extern void fn_8014F764(s32, u32, void *);
extern void fn_801512CC(void);

void __CARDUpdateFatBlock(s32 idx, u8 *b, u32 c) {
    u8 *t = lbl_802F9820 + idx * 0x110;
    u16 n = *(u16 *)(b + 4);

    *(u16 *)(b + 4) = n + 1;
    __CARDCheckSum(b + 4, 0x1FFC, b, b + 2);
    fn_8012F134(b, 0x2000);
    *(u32 *)(t + 0xD8) = c;
    fn_8014F764(idx, *(u32 *)(t + 0xC) * ((u32)(b - *(u32 *)(t + 0x80)) >> 13), (void *)fn_801512CC);
}
