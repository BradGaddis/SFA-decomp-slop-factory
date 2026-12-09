#define fn_800727F0__FPUc fn_800727F0
#include "types.h"

// A .cp body is compiled as C++; without C linkage this definition is mangled
// (fn_800727F0__FPUc) and every caller expecting `fn_800727F0` fails to link.
extern "C" {

extern void *lbl_80385DD0;
extern const f32 lbl_8038807C;
extern const f32 lbl_80388080;
extern const f64 lbl_80388068;
extern void fn_80016560(u32, u32, s32);

void fn_800727F0(u8 *arg0)
{
    u8 *rec;
    u8 *node;
    s32 idx;
    s32 n;
    s32 val;

    if (lbl_80385DD0 != 0) {
        switch (*(s16 *)(arg0 + 0x38)) {
        case 3:
            rec = (u8 *)(*(u32 *)((u8 *)lbl_80385DD0 + 8) + *(s16 *)(arg0 + 0x3A) * 0x30);
            if (*(s16 *)(rec + 8) & 0x1000) {
                node = *(u8 **)(arg0 + 0x18);
                for (n = 0; n < *(s16 *)(rec + 0x12); n++) {
                    arg0[n + 0x40] = 0;
                }
                for (n = 0; n < *(u16 *)(arg0 + 8); n++) {
                    idx = *(s16 *)(node + 0xE2);
                    if (idx >= 0 && idx < 0x80) {
                        if (*(s16 *)(node + 0xE6) > 0) {
                            val = 0x80;
                        } else {
                            val = lbl_8038807C *
                                  ((f32)*(s8 *)(node + 0xEB) / lbl_80388080);
                        }
                        if (val > 0 && *(s8 *)(node + 0xEA) != 0) {
                            val = 0x81;
                        }
                        arg0[idx + 0x40] = val;
                    }
                    node = *(u8 **)(node + 0x18);
                }
            }
            break;
        case 1:
        case 2:
            break;
        default:
            fn_80016560(3, 0, -0x1000);
            break;
        }
    }
}

}  // extern "C"
