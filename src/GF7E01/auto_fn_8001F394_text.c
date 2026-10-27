#include "types.h"

typedef struct Unk8001F394_ent {
    char pad0[0x1A];
    s16 unk1A;
    char pad1[0x0C];
} Unk8001F394_ent;

void *memcpy(void *, u32, s32);
void fn_80160030(u32);
extern u8 lbl_802A3050[];
extern u32 lbl_80385CA0;
extern u8 lbl_80385CA8;
extern u8 lbl_80385CA9;

u32 fn_8001F394(void) {
    Unk8001F394_ent *var_r31;
    s32 var_r30;
    s32 var_r29;
    s32 i;

    if (lbl_80385CA8 == 1) {
        var_r30 = 0;
        var_r29 = 0x27;
    } else if (lbl_80385CA9 != 1) {
        var_r30 = 0;
        var_r29 = 0x27;
    } else {
        var_r30 = 0x10;
        var_r29 = 0x22;
    }
    var_r31 = (Unk8001F394_ent *) (lbl_802A3050 + var_r30 * 0x28);
    memcpy(var_r31, lbl_80385CA0, (var_r29 - var_r30) * 0x28);
    for (i = var_r30; i < var_r29; i++) {
        if (var_r31->unk1A != 0) {
            var_r31->unk1A = 0x80;
        }
        var_r31++;
    }
    if (lbl_80385CA0 != 0) {
        fn_80160030(lbl_80385CA0);
        lbl_80385CA0 = 0;
    }
    return 0U;
}
