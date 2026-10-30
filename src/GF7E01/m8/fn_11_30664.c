#include "types.h"

extern u8 lbl_802B2900[];
extern void* fn_8003D1D4(void* pool, void* name, s32 a, u32 size);
extern void fn_80020288(void* a, s32 b);
extern void fn_11_30704(void);
extern void fn_11_306D0(void);
extern void fn_11_33854(void* a);
void fn_11_30664(void* a) {
    u8* p = fn_8003D1D4(lbl_802B2900, a, -1, 0x3C);
    if (p != 0) {
        fn_80020288(p, 0);
        *(u32 *)(p + 0x20) = (u32)fn_11_30704;
        *(u32 *)(p + 0x28) = (u32)fn_11_306D0;
        fn_11_33854(p);
    }
}
