#include "types.h"

void fn_8013C964(void *arg0, void *arg1) {
    void (**fpp)();

    fpp = (void (**)()) ((u8 *) arg1 + 0x38);
    if (*fpp != NULL) {
        (*fpp)();
    }
}
