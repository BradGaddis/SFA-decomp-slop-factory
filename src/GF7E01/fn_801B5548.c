#include "types.h"

extern M2C_UNK fn_801B3C60();                       /* extern */
extern M2C_UNK fn_801B3C4C();                       /* extern */
extern M2C_UNK fn_801AA83C();                       /* extern */

u32 fn_801B5548(u32 arg0, u32 arg1) {
    u32 sp8;
    u32 base;
    u32 word;
    u32 next;
    u32 value;
    u32 t;
    u32 count;
    s32 bit;
    void *temp_r6;

    M2C_FIELD(M2C_FIELD(arg1, M2C_UNK *, 0), M2C_UNK (**)(u32, s32, s32, u32), 0x18)(arg1, 1, 0x7FFFFFFF, arg0 + 0x1308);

    base = M2C_FIELD(arg0, u32 *, 0x1308) & 0xFFFFFFFC;
    bit = (M2C_FIELD(arg0, u32 *, 0x1308) - base) * 8;
    word = M2C_FIELD(base, u32 *, 0);
    next = M2C_FIELD(base, u32 *, 4);
    t = word << bit;
    if (bit != 0) {
        value = t | (next >> (0x20 - bit));
        word = next << bit;
    } else {
        value = t;
        word = next;
    }
    count = (value & 0xFF) - 1;
    next = M2C_FIELD(base, u32 *, 8);
    M2C_FIELD(arg0, s32 *, 0x334) = (count * M2C_FIELD(arg0, s32 *, 0x1D8)) - 1;
    M2C_FIELD(arg0, s32 *, 0x338) = count;
    M2C_FIELD(arg0, s32 *, 0x33C) = -1;
    base += 0xC;

    if (bit >= 0x1B) {
        bit -= 0x1B;
        if (bit != 0) {
            word = word | (next >> (5 - bit));
            M2C_FIELD(arg0, u32 *, 0x2E8) = word >> 0x1B;
            word = next << bit;
        } else {
            M2C_FIELD(arg0, u32 *, 0x2E8) = word >> 0x1B;
            word = next;
        }
        next = M2C_FIELD(base, u32 *, 0);
        base += 4;
    } else {
        M2C_FIELD(arg0, u32 *, 0x2E8) = word >> 0x1B;
        word = word << 5;
        bit += 5;
    }

    fn_801B3C60(arg0 + 0x2EC);
    fn_801B3C60(arg0 + 0x310);
    fn_801B3C4C((void *) arg0);

    for (;;) {
        if ((word >> 0x1F) == 0) {
            bit += 1;
            if (bit >= 0x20) {
                bit -= 0x20;
                base += 4;
            }
            break;
        }
        bit += 9;
        if (bit >= 0x20) {
            bit -= 0x20;
            word = next << bit;
            next = M2C_FIELD(base, u32 *, 0);
            base += 4;
        } else {
            word = word << 9;
        }
        if (M2C_FIELD(arg0, s32 *, 0x130C) > (s32) (((base + ((bit + 7) >> 3)) - 8) - M2C_FIELD(arg0, u32 *, 0x1308))) {
            continue;
        }
        return base + ((bit + 7) >> 3);
    }

    M2C_FIELD(arg0, s32 *, 0x1310) = bit & 7;
    fn_801AA83C(arg0 + 0x1308, (((base + (((bit - M2C_FIELD(arg0, s32 *, 0x1310)) + 7) >> 3)) - 8)) - M2C_FIELD(arg0, u32 *, 0x1308), arg0 + 0x1308, &sp8);
    temp_r6 = M2C_FIELD(arg1, void **, 0);
    M2C_FIELD(temp_r6, M2C_UNK (**)(u32, s32, u32, void *), 0x20)(arg1, 0, arg0 + 0x1308, temp_r6);
    temp_r6 = M2C_FIELD(arg1, void **, 0);
    M2C_FIELD(temp_r6, M2C_UNK (**)(u32, s32, u32 *, void *), 0x1C)(arg1, 1, &sp8, temp_r6);
    return M2C_FIELD(arg0, u32 (**)(u32, u32), 0x2C0)(arg0, arg1);
}
