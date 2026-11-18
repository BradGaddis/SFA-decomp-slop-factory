#include "types.h"

typedef struct {
    u8 __attribute__((aligned(16))) pad0[0x34];
    s32 state;      /* 0x34 */
    u8 __attribute__((aligned(16))) pad1[0x30];
    f32 unk68;      /* 0x68 */
    f32 unk70;      /* 0x70 */
} Obj;

extern u8 lbl_802A2D0C[];
extern f32 lbl_80386C50;
extern void fn_800A12A8(void *name, s32 a4, s32 a5, s32 r, s32 g, s32 b,
                        s32 z1, s32 z2, f32 fa, f32 fb, f32 fc);
extern void fn_800A1160(void *name, s32 a4, s32 a5, f32 fa);

void fn_80010F88(Obj *o)
{
    u8 *name = 0;
    s32 a4, a5;
    u8 r, g, b;

    switch (o->state) {
    case 2:
    case 3:
    case 4:
    case 5:
        name = (u8 *)0x10003A53;
        a4 = 0x10;
        a5 = 0;
        r = 0xff;
        g = 0xff;
        b = 0xff;
        break;
    case 6:
    case 7:
    case 8:
        name = lbl_802A2D0C;
        a4 = 0x85;
        a5 = 0x9a;
        switch (name[6]) {
        case 1:
            r = 0;
            g = 0x46;
            b = 0xff;
            break;
        case 2:
            r = 0xdc;
            g = 0;
            b = 0;
            break;
        }
        break;
    case 9:
    case 10:
    case 11:
        name = (u8 *)0x10003319;
        a4 = 0x9d;
        a5 = 0xb7;
        r = 0xff;
        g = 0xff;
        b = 0xff;
        break;
    case 12:
    case 13:
    case 14:
        name = (u8 *)0x10003318;
        a4 = 0xe1;
        a5 = 0x7d;
        r = 0xff;
        g = 0xff;
        b = 0xff;
        break;
    }
    if (name != 0) {
        f32 c = lbl_80386C50;
        fn_800A12A8(name, a4, a5, r, g, b, 0, 0, o->unk68, c, c);
    }
    if (o->state >= 4 && o->state < 6) {
        fn_800A1160((void *)0x10003A54, 0x10, 0x167, o->unk70 * o->unk68);
    }
}
