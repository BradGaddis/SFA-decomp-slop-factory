#include "types.h"
typedef struct Obj {
    u8 pad0[6]; u16 flags; u8 pad1[0x18];
    void (*f20)(void); u8 pad2[4];
    void (*f28)(void); void (*f2c)(void);
    u8 pad3[8]; s32 f38; s32 f3c;
} Obj;
extern s32 fn_8003D1D4(void *, void *, s32, s32);
extern void *fn_800C3A04(void *);
extern void fn_800C3E38(s32);
extern void fn_800A9A2C(void);
extern void fn_800A9A38(void);
extern void fn_800A9B4C(void);
extern u8 lbl_802B2900[];
extern Obj *lbl_80386068;

void fn_800A9984(Obj *arg0, s32 arg1) {
    arg0 = (Obj *)fn_8003D1D4(lbl_802B2900, arg0, 1, 0x58);
    if (arg0 != 0) {
        if (arg1 != 0) {
            arg0->f20 = fn_800A9B4C;
            arg0->f2c = fn_800A9A38;
        }
        arg0->f28 = fn_800A9A2C;
        arg0->flags |= 1;
        arg0->f38 = arg1;
        lbl_80386068 = arg0;
        arg0->f3c = (s32)fn_800C3A04(arg0);
        fn_800C3E38(arg0->f3c);
    }
}
