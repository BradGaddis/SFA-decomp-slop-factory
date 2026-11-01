#include "types.h"

typedef struct Unk19 {
    u8 pad0[4];
    s32 f04;
    s32 f08;
    u8 pad0C[0x0E - 0x0C];
    s8 f0E;
    u8 pad0F[0x48 - 0x0F];
    u8 *f48;
    s32 f4C;
    u8 pad50[0x5C - 0x50];
    u32 f5C;
    s32 f60;
    s32 f64;
    s32 f68;
    s32 f6C;
    s32 f70;
    u8 pad74[0x78 - 0x74];
    void (*f78)();
    u32 f7C;
    void (*f80)();
    u32 f84;
    u8 pad88[0x90 - 0x88];
    s32 f90;
    s32 f94;
} Unk19;

s32 fn_801A4ADC();

void fn_8019A1E0(Unk19 *arg0) {
    u8 *src;
    u16 *dst1;
    u16 *dst2;
    s32 i;
    s32 n;
    s32 a;
    s32 b;
    s32 c;
    u32 b0;

    src = arg0->f48;
    if (arg0->f04 == 1) {
        if (fn_801A4ADC(arg0->f08) == 0) {
            ((void (*)(u32, u32 *, u32 *, u32 *))arg0->f78)(arg0->f7C, (u32 *)&arg0->f68,
                                                            (u32 *)&arg0->f6C, (u32 *)&arg0->f70);
            a = arg0->f68;
            b = arg0->f60;
            c = arg0->f6C;
            n = b - a;
            if (n > c) {
                n = c;
            }
            if (n > arg0->f4C) {
                n = arg0->f4C;
            }
            b0 = arg0->f5C;
            dst1 = (u16 *)(b0 + (a << 1));
            if (arg0->f0E == 2) {
                dst2 = (u16 *)(b0 + ((arg0->f64 + a) << 1));
                for (i = 0; i < n; i++) {
                    dst1[i] = (u16)(src[i * 2] << 8);
                    dst2[i] = (u16)(src[i * 2 + 1] << 8);
                }
            } else {
                for (i = 0; i < n; i++) {
                    dst1[i] = (u16)(src[i] << 8);
                }
            }
            arg0->f90 = n;
            arg0->f94 = n * arg0->f0E;
            arg0->f04 = 2;
        }
    }
    if (arg0->f04 == 2) {
        ((void (*)(u32, u32, u32))arg0->f80)(arg0->f84, arg0->f94, arg0->f90);
        arg0->f04 = 3;
    }
}
