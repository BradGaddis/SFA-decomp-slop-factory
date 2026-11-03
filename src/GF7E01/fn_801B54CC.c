#include "types.h"

typedef struct {
    u32 x[32];
} Blob80;

extern s32 fn_801B73DC(u32);
extern u32 fn_801B4FC4(u32, u32);

u32 fn_801B54CC(u32 arg0, u32 arg1) {
    if (fn_801B73DC(arg0) != 0) {
        return fn_801B4FC4(0, 0xFF03020C);
    }
    *(Blob80 *)arg1 = *(Blob80 *)(arg0 + 0x1D0);
    return 0;
}
