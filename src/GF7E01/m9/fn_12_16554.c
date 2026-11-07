#include "types.h"

extern u8 lbl_802B2900;
extern u8 lbl_80230734_80;
extern u8 lbl_80232E38_9FC;

extern u8 *fn_8003D1D4(void *, u32, s32, u32);
extern u8 *fn_8003CFD0(void *, void *);
extern void fn_8002010C(void *, s32, s32);
extern void fn_80020288(void *, s32);
extern void *fn_80094DE8(void *, void *);
extern void fn_12_16668(void *, void *);
extern void fn_12_169E4(void);
extern void fn_12_16A24(void);
extern void fn_12_16CC8(void);
extern void fn_12_16D5C(void);
extern void fn_801239BC(void);

u8 *fn_12_16554(u32 size, void *arg) {
    u8 *o;

    o = fn_8003D1D4(&lbl_802B2900, size, -1, 0x400);
    if (o != NULL) {
        fn_8002010C(o, 4, 0x23);
        *(u16 *) (o + 0xC8) = 0xC100;
        *(u32 *) (o + 0xC4) = (u32) fn_801239BC;
        *(u32 *) (o + 0x20) = (u32) fn_12_16D5C;
        *(u32 *) (o + 0x24) = (u32) fn_12_16CC8;
        *(u32 *) (o + 0x2C) = (u32) fn_12_16A24;
        *(u32 *) (o + 0x28) = (u32) fn_12_169E4;
        fn_80020288(o, 4);
        *(u32 *) (o + 0x150) = (u32) fn_80094DE8(&lbl_80230734_80, &lbl_80232E38_9FC);
        if (*(u32 *) (o + 0x150) == 0) {
            return fn_8003CFD0(&lbl_802B2900, o);
        }
        fn_12_16668(o, arg);
        fn_12_16668(o, arg);
        *(u16 *) (o + 0x06) &= ~2;
    }
    return o;
}
