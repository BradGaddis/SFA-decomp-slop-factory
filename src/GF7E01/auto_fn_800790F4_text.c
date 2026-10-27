#include "types.h"

typedef struct Obj Obj;
typedef struct Tab Tab;

struct Tab {
    u8 pad00[0x16];
    u8 b16;
    u8 pad17[0x48 - 0x17];
};

struct Obj {
    u32 i0;
    u8 pad04[0x100 - 0x04];
    u32 i100;
    u32 p104;
    u8 pad108[0x1FA - 0x108];
    s8 b1FA;
    u8 pad1FB[0x1FE - 0x1FB];
    u8 b1FE;
    u8 b1FF;
    u8 b200;
    u8 b201;
    u8 pad202[0x268 - 0x202];
    f32 f268;
    f32 f26C;
};

extern void fn_8003A23C(u32);
extern void fn_8008D4FC(Obj *, u32);
__declspec(section ".data") extern Tab lbl_802A2B60;
extern const f32 lbl_80388178;

s32 fn_800790F4(Obj *arg0, u32 arg1) {
    u32 p;
    Tab *tab;

    if ((u32)(arg0->i0 + 0x10000) == 0xFFFF) {
        return -1;
    }
    arg0->i100 = arg1;
    arg0->b1FE = 0;
    arg0->b1FF = 0;
    p = arg0->p104;
    if (p != 0) {
        fn_8003A23C(p + 0x98);
    }
    arg0->f268 = lbl_80388178;
    arg0->f26C = lbl_80388178;
    tab = &lbl_802A2B60;
    tab[arg0->b1FA].b16 = 0;
    arg0->b200 = arg0->b201;
    fn_8008D4FC(arg0, 0);
    return 0;
}
