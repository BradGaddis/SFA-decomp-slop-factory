#include "types.h"

extern void fn_801B0718(void *);

s32 fn_801B2A6C(u8 *arg0) {
    u8 *p = arg0;
    u8 *head = arg0 + 0x78;
    u8 *q = arg0 + 0x44;
    u8 *base = arg0;
    u8 *dst = arg0 + 0x78;
    s32 v;
    s32 i;

    M2C_FIELD(p, u32 *, 0x68) = M2C_FIELD(p, u32 *, 0x2E8);
    M2C_FIELD(p, u32 *, 0x64) = (u32) (p + 0xCC0);
    M2C_FIELD(p, s32 *, 0x74) = 1;
    v = M2C_FIELD(p, s32 *, 0x348) * 4;
    M2C_FIELD(p, s32 *, 0xA0) = v;
    for (i = 0; i < 6; i++) {
        if (v < 0) {
            M2C_FIELD(q, u32 *, 0x1C) = (u32) (base + 0x680);
            *dst = ((u8 (*)(u8 *, u8 *)) M2C_FIELD(p, void **, 0x131C))(p, q);
        }
        v *= 2;
        base += 0x100;
        dst += 1;
    }
    fn_801B0718(head);
    return 0;
}
