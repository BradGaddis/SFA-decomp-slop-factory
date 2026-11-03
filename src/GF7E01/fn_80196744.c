#include "types.h"

extern u32 lbl_80385A58;
extern u32 lbl_803869E0;
extern u32 lbl_80386A6C;
extern u32 lbl_80386A74;
extern u32 lbl_80386B78;
extern u32 lbl_80386B7C;

extern void fn_80177604(void);
extern u32 fn_8017B568(u32);
extern u32 fn_8017528C(void);
extern void fn_8018939C(u32, u8 *, u32, void *);
extern void fn_80188D88(s32, u32, u32, u16, u16, u16, u16, s32,
                        s32, u32, u32, u32);
extern void fn_8018989C(void);
extern void fn_801818A4(void);
extern void fn_80175404(u32, u32, u32);
extern void fn_8017BC00(void);

void fn_80196744(u8 arg0) {
    u8 *p;
    u32 c;
    u16 a;
    u16 b;
    u32 d;
    u32 e;
    s32 v;

    fn_80177604();
    lbl_80386A6C = 0;
    p = (u8 *)fn_8017B568(lbl_80385A58);
    a = *(u16 *)(p + 0xC);
    b = *(u16 *)(p + 0xE);
    c = *(u32 *)(p + 0x1C);
    d = fn_8017528C();
    fn_8018939C(0, 0, 0, 0);
    switch (lbl_80386A74) {
    case 0:
        v = *(s32 *)(p + 4);
        break;
    case 1:
        v = 0x28;
        break;
    case 2:
        v = 0x29;
        break;
    case 3:
        v = 0x2A;
        break;
    case 4:
        v = 0x27;
        break;
    case 5:
        v = 0x11;
        break;
    case 6:
        v = 0x13;
        break;
    case 7:
        v = 0x2B;
        break;
    }
    {
        u32 z = 0;
        fn_80188D88(c, lbl_80386B78, lbl_80386B7C, a, b, a, b, v, z, arg0, arg0, arg0);
    }
    fn_8018939C(((u8 *)lbl_803869E0)[0x19], (u8 *)lbl_803869E0 + 0x1A, 1,
                (u8 *)lbl_803869E0 + 0x32);
    fn_8018989C();
    fn_801818A4();
    e = fn_8017528C();
    fn_80175404(d, e, 0);
    fn_8017BC00();
}
