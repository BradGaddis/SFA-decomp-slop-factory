#include "types.h"

M2C_UNK fn_80160030();                              /* extern */
extern u32 lbl_8038645C;

void fn_80127380(void) {
    if ((u32) lbl_8038645C != 0U) {
        fn_80160030(lbl_8038645C);
    }
}
