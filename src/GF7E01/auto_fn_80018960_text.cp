#include "types.h"

extern "C" {
extern "C" s32 lbl_80385C08;
extern "C" s32 lbl_80385C10;
extern "C" s32 lbl_80385C14;
extern "C" s32 lbl_80385C1C;
extern "C" s32 lbl_80385C28;
extern "C" s16 lbl_8029BB30[];
extern "C" s32 lbl_8029BC68[];
void fn_8018D130(s32);

void fn_80018960(void) {
    s32 idx;
    s32 v;
    s32 rc;

    do {
        idx = lbl_80385C14;
        if (idx > 0) {
            lbl_80385C14 = idx - 1;
            fn_8018D130(idx);
            idx = lbl_80385C14;
            idx = lbl_8029BB30[idx];
            v = lbl_8029BC68[idx] - lbl_80385C08;
            lbl_8029BC68[idx] = rc = 0;
            lbl_80385C10 = v;
            lbl_80385C1C = v;
        } else {
            rc = -1;
        }
    } while (rc == 0);
    lbl_80385C28 = 0;
}
}
