#include "types.h"

u32 fn_801CC404(u32 arg0) {
    if (fn_801D946C((void *) arg0, 6) == 0) {
        return 0U;
    }
    if ((fn_801DB178((void *) arg0, 7) != 1) && (fn_801CCA08((void *) arg0, M2C_FIELD(arg0, s32 *, 0x2114)) == 1)) {
        fn_801DB188((void *) arg0, 7, 1);
    }
    if ((fn_801DB158((void *) arg0, 7) != 1) && (fn_801CC9E8((void *) arg0, M2C_FIELD(arg0, s32 *, 0x2114)) == 1)) {
        fn_801DB168((void *) arg0, 7, 1);
    }
    return 0U;
}
