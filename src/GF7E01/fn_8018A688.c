#include "types.h"
M2C_UNK fn_80191B2C(M2C_UNK);
u32 fn_8018A688(u32 arg0) {
    switch ((s16) arg0) {
    case 0:
        fn_801356C8(0U); fn_80191B2C(0); break;
    case 1:
        fn_801356C8(1U); fn_80146F60(0U); fn_80191B2C(1); break;
    case 2:
    case 3:
    case 6:
        fn_801356C8(1U); fn_80146F60(1U); fn_80191B2C(2); break;
    case 4:
    case 5:
        fn_801356C8(1U); fn_80146F60(2U); fn_80191B2C(3); break;
    }
    return 0U;
}
