#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern u8 lbl_8038604C;

extern u32 fn_8003CB48(u32, u32);
extern void fn_8015CD34(void);
extern void fn_8015D1C4(void);
extern void fn_8015CD98(void);
extern void fn_800ACDE8(u32, f32, f32);
extern u32 fn_800B3FEC(u32, s32, u32);

u32 fn_800AB3F4(u8 *arg0) {
    u32 ret;
    u32 *q;

    ret = fn_8003CB48(M2C_FIELD(arg0, u32 *, 0x4C), M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1);
    if ((s8) lbl_8038604C != 0) {
        if ((s8) M2C_FIELD(arg0, u8 *, 0x77) != 0) {
            return ret;
        }
        fn_8015CD34();
        fn_8015D1C4();
        q = (u32 *) (arg0 + 0x130) + M2C_FIELD(arg0, s32 *, 0x120);
        fn_800ACDE8(q[0], M2C_FIELD(arg0, f32 *, 0xA8), M2C_FIELD(arg0, f32 *, 0xB0));
        fn_8015CD98();
        fn_8003CB48(M2C_FIELD(arg0, u32 *, 0x3C), M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1);
        fn_8003CB48(M2C_FIELD(arg0, u32 *, 0x40), M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1);
        ret = fn_8003CB48(M2C_FIELD(arg0, u32 *, 0x48), M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1);
        if ((s32) M2C_FIELD(arg0, s32 *, 0xE4) != 0) {
            ret = fn_800B3FEC(M2C_FIELD(arg0, u32 *, 0x50), M2C_FIELD(arg0, s8 *, 0x8C), 0);
        }
        return ret;
    }
    return ret;
}
