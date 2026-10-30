#include "types.h"

typedef struct {
    u8 pad00[0x48];
    s32 f48;
    void (*fn4C)(s32, s32, s32);
    s32 f50;
    s32 f54;
    u8 pad58[0x04];
} Entry;

extern Entry lbl_803358E8[];
extern s32 fn_8013EC2C(u8*);
extern u32 fn_801978B8(void);
extern void fn_801978C0(void);

s32 fn_801954A4(void) {
    Entry *rec;
    s32 idx;
    s32 val;
    s32 code;

    for (idx = 0; idx < 0x10; idx++) {
        rec = &lbl_803358E8[idx];
        if (rec->f54 == 1) {
            code = fn_8013EC2C((u8*) rec);
            val = 0;
            switch (code) {
            case -1:
                val = -7;
                break;
            case 4:
                val = -2;
                break;
            case 5:
                val = -3;
                break;
            case 6:
                val = -4;
                break;
            case 10:
            case 11:
                break;
            }
            if (val != 0 && rec->fn4C != NULL) {
                rec->fn4C(idx, val, rec->f50);
            }
        }
    }

    if (fn_801978B8() != 0) {
        fn_801978C0();
    }
    return 0;
}
