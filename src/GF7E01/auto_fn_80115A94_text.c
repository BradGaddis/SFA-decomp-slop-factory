#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern s32 lbl_80385724;
extern const f32 lbl_80385B08;
extern u32 lbl_80386430;

typedef struct {
    u32 f0;
    s16 f4;
    s16 f6;
    s32 f8;
} T;

void fn_80115A94(s32 arg0, u32 arg1, f32 farg0) {
    T *p = (T *) ((u8 *) &lbl_802A2B60 + (arg0 & 3) * 0x48 + 0x34);

    if (arg0 < 4 && (lbl_80386430 == 0 || p->f4 <= 0)) {
        p->f0 = arg1;
        p->f4 = (s16) (farg0 / lbl_80385B08);
        p->f6 = (s16) ((u8) arg1 / (u32) p->f4);
        p->f8 = lbl_80385724;
        if (p->f6 <= 0) {
            p->f6 = 1;
        }
    }
}
