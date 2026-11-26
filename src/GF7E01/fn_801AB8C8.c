#include "types.h"

typedef struct {
    u8 pad0[2];
    s8 f2;
    u8 pad3[5];
    u32 f8;
    u8 padC[0x18];
    s32 f24;
    u8 pad28[0x78];
    s16 fA0;
    s16 fA2;
    s32 fA4;
} Obj;

typedef struct {
    u16 w[7];
} PSP;

extern void fn_801AB718(void);
extern u32 fn_801AB6F8(void);
extern void fn_80148814(u8 *, s32);
extern void fn_80148B34(u8 *, PSP *);

void fn_801AB8C8(Obj *arg0, s32 arg1) {
    u32 *var_r31;
    s32 i;
    s32 a;
    s32 b;
    u16 c;
    PSP src;

    if (arg0 == NULL) {
        return;
    }
    arg0->f24 = arg1;
    b = arg1 / 32000;
    c = (u16)(arg1 / 1000);
    var_r31 = (u32 *) arg0;
    i = 0;
    while (i < arg0->f2) {
        fn_801AB718();
        if (var_r31[2] != 0U) {
            if (arg0->fA0 == 1) {
                a = (arg1 * 0x464 + 0x464) / 0x465;
                if (arg1 == 0x7D00 && arg0->fA2 == 0 && arg0 != NULL) {
                    arg0->fA4 = 0;
                    arg0->fA2 = 1;
                }
                { s32 t = a; src.w[1] = (u16)(((u32)t << 8) / 125); }
                { s32 t = a; src.w[0] = (u16)((u32)t / 32000); }
            } else {
                src.w[0] = (u16) b;
                src.w[1] = (u16) c;
            }
            src.w[2] = 0;
            src.w[3] = 0;
            src.w[4] = 0;
            src.w[5] = 0;
            src.w[6] = 0;
            fn_80148814((u8 *) var_r31[2], arg0->fA4);
            fn_80148B34((u8 *) var_r31[2], &src);
        }
        fn_801AB6F8();
        var_r31 += 1;
        i += 1;
    }
}
