#include "types.h"

void *fn_8005751C();                                /* extern */

typedef struct {
    u8 pad0[0x13C];
    u8 unk13C;
    u8 unk13D;
    u8 unk13E;
} Data802A2B60;

extern Data802A2B60 lbl_802A2B60;
extern const f32 lbl_80387AE8;
extern const f32 lbl_80387AEC;
extern f32 lbl_80387AF0;

void fn_8005927C(void) {
    void *temp_r3;
    void *temp_r3_2;
    u8 v;

    if ((lbl_802A2B60.unk13D == 0) && ((v = lbl_802A2B60.unk13E, v == 5) || (lbl_802A2B60.unk13E == 1))) {
        temp_r3 = fn_8005751C();
        if (temp_r3 != NULL) {
            *(f32 *)((u8 *)temp_r3 + 8) = lbl_80387AE8;
        }
    }
    if ((lbl_802A2B60.unk13D == 0) && (lbl_802A2B60.unk13E == 5) && (temp_r3_2 = fn_8005751C(), (temp_r3_2 != NULL))) {
        switch (lbl_802A2B60.unk13C) {
        default:
            *(f32 *)((u8 *)temp_r3_2 + 8) = lbl_80387AE8;
            break;
        case 25:
            *(f32 *)((u8 *)temp_r3_2 + 8) = lbl_80387AEC;
            break;
        case 26:
            *(f32 *)((u8 *)temp_r3_2 + 8) = lbl_80387AF0;
            break;
        }
    }
}
