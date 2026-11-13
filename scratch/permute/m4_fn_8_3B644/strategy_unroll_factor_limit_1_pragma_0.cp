#pragma ppc_unroll_factor_limit 1
#include "types.h"




#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" char __files[];
extern "C" char lbl_8_rodata_B2C[];
extern "C" s32 lbl_8_bss_1C;
extern "C" s32 **lbl_8_bss_24;
extern "C" s32 lbl_8_bss_30;
extern "C" s32 lbl_8_bss_34;
extern "C" void fn_801F7510(void *, ...);
extern "C" void abort(void);
extern "C" void fn_8_4AFDC(void *, char *, char *, s32, u8 *);
extern "C" u32 strlen(const char *);

extern "C" void *fn_8_3B644(void *arg0, char *arg1, s32 arg2)
{
    u32 spC;
    volatile u8 sp8;
    u32 i;
    u32 count;
    u32 len;
    s32 n;
    s32 *p;
    s32 **pp;
    s32 total;
    s32 base;

    *(s32 *) ((u8 *) arg0 + 4) = 0;
    len = strlen(arg1);
    pp = lbl_8_bss_24;
    total = 0;
    base = lbl_8_bss_30;
    count = (u32) lbl_8_bss_34;
    for (i = count; i > 0; i--) {
        p = *pp++;
        n = 0;
        while (p != 0) {
            p = (s32 *) *p;
            n++;
        }
        total += ((1 << (base + 1)) + 16) * n;
        base++;
    }
    if (len > (u32) (total + (lbl_8_bss_1C - 1))) {
        fn_801F7510(__files + 0xa0, lbl_8_rodata_B2C);
        abort();
    }
    *(volatile u8 *) &spC = sp8;
    fn_8_4AFDC(arg0,arg1,arg1 + len,arg2,(u8 *)((u8 *)((u8 *)((u8 *) &spC))));
    return arg0;
}
