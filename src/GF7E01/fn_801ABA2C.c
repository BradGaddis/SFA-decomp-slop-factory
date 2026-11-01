#include "types.h"

typedef struct Ent801ABA2C {
    u8 pad[0xe8];
} Ent801ABA2C;

extern Ent801ABA2C lbl_80364774[16];

extern void fn_801ABA88(void *);

void fn_801ABA2C(void) {
    u32 i;

    for (i = 0; i < 16; i++) {
        if (*(s8 *)((u8 *)&lbl_80364774[i]) == 1) {
            fn_801ABA88(&lbl_80364774[i]);
        }
    }
}
