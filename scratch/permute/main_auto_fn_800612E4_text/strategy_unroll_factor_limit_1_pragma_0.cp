#pragma ppc_unroll_factor_limit 1
#include "types.h"

typedef struct {
    u32 f00;               /* 0x00 */
    u32 f04;               /* 0x04 */
    u32 f08;               /* 0x08 */
    u32 f0C;               /* 0x0C */
    u8 pad10[8];           /* 0x10 */
    s16 f18;               /* 0x18 */
    s16 f1A;               /* 0x1A */
    u8 pad1C[4];           /* 0x1C */
    s16 f20;               /* 0x20 */
    u8 pad22[2];           /* 0x22 */
} E24;                     /* 0x24 */

__declspec(section ".data") extern E24 lbl_802B3A70[];
__declspec(section ".data") extern s16 lbl_802B8270[];

extern "C" s16 lbl_80385D80;
extern "C" s32 lbl_80385D84;
extern "C" s32 lbl_80385D88;
extern "C" s32 lbl_80385D8C;

extern "C" void fn_80016560(s32, s32, s32);
extern "C" void fn_80016388(s32, s32);
extern "C" s32 fn_80061478(s32, u32, u32, void *, void *, s32, f32, f32);

extern "C" s32 fn_800612E4(void *arg0, void *arg1, u8 *arg2, u32 arg3, s32 arg4,
                           f32 f1, f32 f2) {
    s16 *p;
    s32 i;
    s32 found = 0;
    s32 r;
    s32 id;
    s32 v;
    E24 *e;

    fn_80016560(3, 1, -0xF78);
    p = &lbl_802B8270[0];
    for (i = 0; i < lbl_80385D80; i++, p++) {
        id = *p;
        lbl_80385D84 = -1;
        lbl_80385D88 = -1;
        lbl_80385D8C = -1;
        r = 0;
        if (id >= 0 && id < 0x200) {
            e = &lbl_802B3A70[id];
            if (arg3 == 0 || e->f0C != arg3) {
                v = e->f1A & arg4;
                if (!(v & 0x3000) && (v & 0xFFF)) {
                    r = fn_80061478(e->f18, e->f04, e->f08, arg0, arg1, 0, f1, f2);
                }
            }
        }
        if (r != 0) {
            lbl_80385D84 = id;
        }
        if (r != 0) {
            found = 1;
            break;
        }
    }
    if (arg2 != 0) {
        *(s16 *)(arg2 + 0) = (s16)lbl_80385D84;
        *(s16 *)(arg2 + 4) = (s16)lbl_80385D88;
        v = lbl_80385D84;
        if (v < 0 || v >= 0x200 || lbl_802B3A70[v].f00 == 0) {
            r = -1;
        } else {
            r = lbl_802B3A70[v].f20;
        }
        *(s16 *)(arg2 + 2) = (s16)r;
    }
    fn_80016388(3, 1);
    return found;
}
