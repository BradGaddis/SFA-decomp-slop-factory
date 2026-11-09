#include "types.h"

typedef struct S_fn_801E0B94_0 {
    u8 pad_000[0xAC];
    void *f_0AC;
    u8 pad_0B0[0xE0];
    u32 f_190;
    u8 pad_194[0x18];
    u32 f_1AC;
    u32 f_1B0;
} S_fn_801E0B94_0;

extern void fn_801E0A08(s32);
extern void *fn_801AA628(u32 *, u8 *, u8 *, u32 *);
extern void fn_801AD590(void *, u32, u32);
extern u8 lbl_8021AD38[];
extern u8 lbl_8021AD40[];

void fn_801E0B94(S_fn_801E0B94_0 *arg0) {
    u32 out[2];
    u32 in[2];
    void *p;

    if (arg0->f_190 != 0U) {
        fn_801E0A08((s32) arg0);
        p = arg0->f_0AC;
        if (arg0->f_1AC == 0U) {
            fn_801AD590(p, 0U, 0U);
        } else {
            in[0] = arg0->f_1AC;
            in[1] = arg0->f_1B0;
            if (fn_801AA628(in, lbl_8021AD38, lbl_8021AD40, out) == NULL) {
                fn_801AD590(p, 0U, 0U);
            } else {
                fn_801AD590(p, out[0], out[1]);
            }
        }
    }
}
