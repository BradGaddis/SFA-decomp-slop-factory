#include "types.h"

__declspec(section ".data") extern u8 lbl_80295568[];
extern const f32 lbl_8038AD40;
extern void fn_8015D840(f32, f32, f32);

s32 fn_80171594(u8 *arg0) {
    u32 temp_r0;
    u8 *temp_r4;

    temp_r0 = M2C_FIELD(arg0, u32 *, 0x2C);
    if (temp_r0 > 8U) {
        return -1;
    }
    temp_r4 = lbl_80295568 + temp_r0 * 8;
    fn_8015D840(M2C_FIELD(temp_r4, f32 *, 0) * M2C_FIELD(arg0, f32 *, 0x18),
                M2C_FIELD(temp_r4, f32 *, 4) * M2C_FIELD(arg0, f32 *, 0x1C),
                lbl_8038AD40);
    return 0;
}
