#include "types.h"

M2C_UNK fn_8008ABB4();                              /* extern */
M2C_UNK fn_80162610(M2C_UNK);                       /* extern */
extern const f32 lbl_80386EFC;

void fn_8001FCF0(void *__restrict arg0) {
    if (M2C_FIELD(arg0, f32 *, 0xE8) > lbl_80386EFC) {
        fn_8008ABB4();
        fn_80162610(0);
    }
}
