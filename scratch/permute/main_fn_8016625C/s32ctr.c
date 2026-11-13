#include "types.h"
extern u32 fn_80169320(u32 arg0);
#define AREA(p, o, h) (((*(u16 *) ((p) + (o)) * *(u8 *) ((p) + (h)) * 4) + 0x1F) & ~0x1F)
u32 fn_8016625C(u32 arg0) {
    u8 *p; u32 obj; u32 total; s32 n; s32 r; u16 cnt;
    obj = fn_80169320(arg0);
    if (obj == 0) { return 0; }
    if (*(u32 *) (obj + 0xC) != 0) { obj = *(u32 *) (obj + 0xC); }
    cnt = *(u16 *) (obj + 0xA);
    total = 0;
    p = (u8 *) obj + 0x20;
    if (cnt != 0) {
        n = cnt >> 2; if (n != 0) do {
            total += AREA(p, 0x64, 0x67);
            total += AREA(p, 0x6C, 0x6F);
            total += AREA(p, 0xE4, 0xE7);
            total += AREA(p, 0xEC, 0xEF);
            total += AREA(p, 0x164, 0x167);
            total += AREA(p, 0x16C, 0x16F);
            total += AREA(p, 0x1E4, 0x1E7);
            total += AREA(p, 0x1EC, 0x1EF);
            p += 0x200;
        } while (--n);
        r = cnt & 3; if (r != 0) do {
            total += AREA(p, 0x64, 0x67);
            total += AREA(p, 0x6C, 0x6F);
            p += 0x80;
        } while (--r);
    }
    return total;
}
