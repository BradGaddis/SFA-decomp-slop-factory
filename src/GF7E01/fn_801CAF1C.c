#include "types.h"

typedef struct { u32 w[7]; } Blk;

extern Blk lbl_8036C1B0;
extern u8 lbl_8036C3E8[];
extern s32 fn_801D7024(void);
extern void fn_801A3310(u32);
extern void fn_801A2E68(u32);
extern void fn_801DF868(void);

u32 fn_801CAF1C(u8 *arg0) {
    u8 *p;
    s32 ret;
    u32 a;
    u32 *b;

    p = *(u8 **) (arg0 + 0x1FFC);
    a = *(u32 *) p;
    b = *(u32 **) (p + 4);
    if (a == 0) {
        return 0;
    }
    lbl_8036C1B0 = *(Blk *) (p + 8);
    if (fn_801D7024() != 1) {
        fn_801A3310(a);
        ret = 0;
    } else {
        fn_801A2E68(**(u32 **) (arg0 + 0x1FFC));
        *(u32 *) (lbl_8036C3E8 + 0x200) = a;
        ret = 0;
    }
    ((void (*)(u32 *)) *(u32 *) ((u8 *) *(u32 **) b + 0xC))(b);
    fn_801DF868();
    return ret;
}
