#include "types.h"

M2C_UNK fn_801775E4();                              /* extern */
M2C_UNK fn_80177604();                              /* extern */
extern void *lbl_80385DD0;

typedef struct {
    u8 pad0[6];
    s16 f6;
} Ent8;

typedef struct {
    u8 pad0[6];
    s16 f6;
    u8 pad1[0x18 - 8];
} Ent18;

typedef struct {
    u8 pad0[8];
    s16 f8;
    u8 pad1[0x30 - 10];
} Ent30;

typedef struct {
    u8 pad0[0x38];
    s16 f38;
    s16 f3a;
} Obj80072060;

void fn_80072060(Obj80072060 *arg0) {
    s16 temp_r0;
    s16 var_r0;
    Obj80072060 *temp_r3;
    Ent8 *base;
    Ent18 *base18;
    Ent30 *base30;

    if (((void *) lbl_80385DD0 != NULL) && (M2C_FIELD(arg0, u16 *, 8) != 0)) {
        temp_r3 = M2C_FIELD(arg0, Obj80072060 **, 0x18);
        temp_r0 = temp_r3->f38;
        switch (temp_r0) {
        case 1:
            base = (Ent8 *) M2C_FIELD(lbl_80385DD0, void **, 0);
            var_r0 = base[temp_r3->f3a].f6;
            break;
        case 2:
            base18 = (Ent18 *) M2C_FIELD(lbl_80385DD0, void **, 4);
            var_r0 = base18[temp_r3->f3a].f6;
            break;
        case 3:
            base30 = (Ent30 *) M2C_FIELD(lbl_80385DD0, void **, 8);
            var_r0 = base30[temp_r3->f3a].f8;
            break;
        default:
            var_r0 = 0;
            break;
        }
        if (!(var_r0 & 0x10)) {
            fn_80177604();
            fn_801775E4();
        }
    }
}
