#include "types.h"

typedef struct {
    u8 pad0[0x13C];
    u8 unk13C;
    u8 unk13D;
    u8 unk13E;
} Data802A2B60;

extern void* fn_8005751C(void);
extern Data802A2B60 lbl_802A2B60;
extern f32 lbl_80387AE8;
extern f32 lbl_80387AEC;
extern f32 lbl_80387AF0;

/* extern */

void fn_800591F4(void) {
    void *temp_r3;

    if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) && ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) == 5) && (temp_r3 = fn_8005751C(), ((temp_r3 == NULL) == 0))) {
        switch ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C)) { /* irregular */
        default:
            M2C_FIELD(temp_r3, f32 *, 8) = (f32) lbl_80387AE8;
            return;
        case 25:
            M2C_FIELD(temp_r3, f32 *, 8) = (f32) lbl_80387AEC;
            return;
        case 26:
            M2C_FIELD(temp_r3, f32 *, 8) = (f32) lbl_80387AF0;
            break;
        }
    }
}

/* extern */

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
