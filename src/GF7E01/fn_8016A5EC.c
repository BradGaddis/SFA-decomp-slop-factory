#include "types.h"

extern f32 lbl_8038ACD8;
extern void fn_80184810(s32, void *);

void fn_8016A5EC(u8 *arg0) {
    u8 *p;
    f32 s;
    u8 b[4];
    u32 v2;
    u32 v0;
    u32 v1;

    p = M2C_FIELD(arg0, u8 **, 0x8C);
    switch (M2C_FIELD(arg0, s32 *, 0x60)) {
    case 2:
        b[0] = 0;
        b[1] = 0;
        b[2] = 0;
        b[3] = M2C_FIELD(arg0, u8 *, 0x64);
        v2 = *(u32 *)b;
        fn_80184810(5, &v2);
        break;
    case 1:
        s = lbl_8038ACD8;
        b[0] = (u8)(s * M2C_FIELD(p, f32 *, 0x40));
        b[1] = (u8)(s * M2C_FIELD(p, f32 *, 0x44));
        b[2] = (u8)(s * M2C_FIELD(p, f32 *, 0x48));
        b[3] = M2C_FIELD(arg0, u8 *, 0x64);
        v1 = *(u32 *)b;
        fn_80184810(5, &v1);
        /* fallthrough */
    case 0:
        s = lbl_8038ACD8;
        b[0] = (u8)(s * M2C_FIELD(p, f32 *, 0x28));
        b[1] = (u8)(s * M2C_FIELD(p, f32 *, 0x2C));
        b[2] = (u8)(s * M2C_FIELD(p, f32 *, 0x30));
        b[3] = M2C_FIELD(arg0, u8 *, 0x64);
        v0 = *(u32 *)b;
        fn_80184810(4, &v0);
        break;
    case 3:
        break;
    }
}
