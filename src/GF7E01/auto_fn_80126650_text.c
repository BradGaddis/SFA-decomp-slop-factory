#include "types.h"

void fn_8001FF58();                                 /* extern */

typedef struct {
    u16 unk0;
    u32 unk4;
} Entry;

extern Entry lbl_80215B38[2];

void fn_80126650(void) {
    u32 i;

    for (i = 0; i < 2; i++) {
        fn_8001FF58(lbl_80215B38[i].unk0, lbl_80215B38[i].unk4);
    }
}
