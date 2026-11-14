#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern u8 lbl_8021987C;
__declspec(section ".data") extern u8 lbl_802199BC;
__declspec(section ".data") extern u8 lbl_803632C0;

void fn_801FA8A0(u8 *buf, u8 *str, u32 n);
extern "C" void fn_801AB4BC(u8 *a, s32 b, s32 c);

typedef void (*code_t)(u32);
typedef void (*code2_t)(u32, u8 *);

#define F(p, o) (*(u32 *)((u8 *)(p) + (o)))

s32 fn_801AB2E8(s32 arg0, u32 arg1, u32 arg2) {
    u16 s0;
    u32 fn;
    u8 *g = &lbl_803632C0;
    s32 n;
    s32 i;
    u32 *p;

    fn = F(g, 0xD0);
    if (fn != 0) {
        ((void (*)(u32))fn)(F((u8 *)&lbl_803632C0 + 0xD0, 4));
        if (*(s32 *)(g + 4) == 0) {
            *(s32 *)(g + 8) = 1;
        }
        *(s32 *)(g + 4) = *(s32 *)(g + 4) + 1;
    }
    p = (u32 *)(g + 0x118 + arg0 * 0x30);
    n = 0;
    i = 6;
    do {
        if (*p == 0) { p[0] = arg1; p[1] = arg2; break; }
        p += 2;
        n++;
    } while (--i != 0);
    if (n == 6) {
        fn_801FA8A0(g + 0x40, &lbl_802199BC, 0x7F);
        fn = F(g, 0xC0);
        if (fn != 0) {
            ((void (*)(u32, u8 *))fn)(F((u8 *)&lbl_803632C0 + 0xC0, 4), g + 0x40);
        }
    }
    fn = F(g, 0xC8);
    if (fn != 0) {
        *(s32 *)(g + 4) -= 1;
        if (*(s32 *)(g + 4) == 0) {
            if (*(s32 *)(g + 8) != 1) {
                fn_801AB4BC(&lbl_8021987C, *(s32 *)(g + 8), 1);
            }
            *(s32 *)(g + 8) = 0;
        }
        ((void (*)(u32))fn)(F((u8 *)&lbl_803632C0 + 0xC8, 4));
    }
    if (n == 6) {
        return -1;
    }
    return n;
}
