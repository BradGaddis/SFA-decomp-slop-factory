#include "types.h"

typedef struct {
    s8 state;
    u8 pad[0x237];
} Ent;

__declspec(section ".data") extern Ent lbl_80359B1C[];

extern void fn_801A8198(void *);
extern void fn_801A8178(void *);
extern void fn_801A89C4(Ent *);

void fn_801A82E0(void) {
    u8 tmp[8];
    s32 i;

    fn_801A8198(tmp);
    for (i = 0; i < 0x20; i++) {
        if (lbl_80359B1C[i].state == 1) {
            fn_801A89C4(&lbl_80359B1C[i]);
        }
    }
    fn_801A8178(tmp);
}
