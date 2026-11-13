#include "types.h"

typedef struct S_fn_801CDD58_0 {
    u8 pad_000[0x1FC];
    s32 f_1FC;
} S_fn_801CDD58_0;
extern void fn_801CEA04(void);
extern void fn_801CEA24(void);

void fn_801CDD58(S_fn_801CDD58_0 * __restrict arg0, s32 arg1, s32 arg2) {
    S_fn_801CDD58_0 *self = arg0;
    M2C_UNK sp8;
    u32 temp_r0;
    u32 temp_r3;
    u32 temp_r3_2;
    u8 *temp_r31;

    temp_r31 = (unsigned char *) (self + 0xD28);
    fn_801CEA24();
    if ((s32) (M2C_FIELD(temp_r31, u32 *, 0x1F4) - M2C_FIELD(temp_r31, s32 *, 0x1F8)) >= 0x20) {

    } else {
        M2C_FIELD(temp_r31, s32 *, 0x1EC) = arg2;
        temp_r3 = M2C_FIELD(temp_r31, u32 *, 0x1F4);
        temp_r3_2 = temp_r3 >> 0x1FU;
        temp_r0 = (temp_r3 << 0x1B) - temp_r3_2;
        M2C_FIELD((temp_r31 + ((((temp_r0 << 5) | (temp_r0 >> 0x1BU)) + temp_r3_2) * 4)), s32 *, 0x1FC) = arg1;
        M2C_FIELD(temp_r31, u32 *, 0x1F4) = (u32) (M2C_FIELD(temp_r31, u32 *, 0x1F4) + 1);
    }
    fn_801CEA04();
}
