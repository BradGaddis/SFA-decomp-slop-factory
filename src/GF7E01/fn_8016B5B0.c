#include "types.h"

extern s32 lbl_8038ACC0;
extern s32 lbl_8038ACC4;

extern void fn_80185830(u32, void *);
extern void fn_80185EA8(u32, u32, u32, u32, u32);
extern void fn_80185370(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32);
extern void fn_801855BC(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32);

#define CNT(a) M2C_FIELD(a, u32 *, 0x70)

void fn_8016B5B0(u32 arg0, void (*arg1)(u32)) {
    s32 c0;
    s32 c1;
    s32 t;
    s32 *p;

    M2C_FIELD(arg0, s32 *, 8) = 0;
    c0 = lbl_8038ACC0;
    fn_80185830(1, &c0);
    c1 = lbl_8038ACC4;
    fn_80185830(2, &c1);
    M2C_FIELD(arg0, s32 *, 0x28) = 2;
    fn_80185EA8(1, 0, 3, 2, 3);
    *(s32 *) ((u8 *) arg0 + CNT(arg0) * 4 + 0xB4) = M2C_FIELD(arg0, s32 *, 0);
    t = M2C_FIELD(arg0, s32 *, 4);
    M2C_FIELD(arg0, s32 *, 4) = t + 1;
    p = (s32 *) (arg0 + CNT(arg0) * 4);
    p[0x104 / 4] = t;
    *(s32 *) ((u8 *) arg0 + CNT(arg0) * 4 + 0x154) = 0xFF;
    fn_80185370(CNT(arg0), 0xF, 8, 2, 0xF, 0, 0, 0, 1, 3);
    fn_801855BC(CNT(arg0), 7, 7, 7, 7, 0, 0, 0, 1, 3, 0, 1);
    arg1(arg0);
    M2C_FIELD(arg0, u32 *, 0x70) = CNT(arg0) + 1;
    *(s32 *) ((u8 *) arg0 + CNT(arg0) * 4 + 0xB4) = M2C_FIELD(arg0, s32 *, 0);
    t = M2C_FIELD(arg0, s32 *, 4);
    M2C_FIELD(arg0, s32 *, 4) = t + 1;
    p = (s32 *) (arg0 + CNT(arg0) * 4);
    p[0x104 / 4] = t;
    *(s32 *) ((u8 *) arg0 + CNT(arg0) * 4 + 0x154) = 0xFF;
    M2C_FIELD(arg0, s32 *, 0) = M2C_FIELD(arg0, s32 *, 0) + 1;
    if (CNT(arg0) == 1) {
        fn_80185370(CNT(arg0), 0xF, 8, 4, 6, 0, 0, 0, 1, 0);
        fn_801855BC(CNT(arg0), 7, 7, 7, 4, 0, 0, 0, 1, 0, 0, 0);
        M2C_FIELD(arg0, u32 *, 0x70) = CNT(arg0) + 1;
    } else {
        fn_80185370(CNT(arg0), 0xF, 8, 4, 6, 0, 0, 0, 1, 3);
        fn_801855BC(CNT(arg0), 7, 7, 7, 4, 0, 0, 0, 1, 3, 0, 0);
        M2C_FIELD(arg0, u32 *, 0x70) = CNT(arg0) + 1;
        p = (s32 *) (arg0 + CNT(arg0) * 4);
        p[0xB4 / 4] = 0xFF;
        p = (s32 *) (arg0 + CNT(arg0) * 4);
        p[0x104 / 4] = 0xFF;
        p = (s32 *) (arg0 + CNT(arg0) * 4);
        p[0x154 / 4] = 0xFF;
        fn_80185370(CNT(arg0), 0, 6, 7, 0xF, 0, 0, 0, 1, 0);
        fn_801855BC(CNT(arg0), 7, 7, 7, 0, 0, 0, 0, 1, 0, 0, 0);
        M2C_FIELD(arg0, u32 *, 0x70) = CNT(arg0) + 1;
    }
}
