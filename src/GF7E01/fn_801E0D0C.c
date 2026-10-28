#include "types.h"

typedef void (*Fn)(void *);

void fn_801E0D0C(void *arg0) {
    void **temp_r3 = M2C_FIELD(arg0, void ***, 0x190);

    if (temp_r3 != NULL) {
        Fn *vt = (Fn *) *temp_r3;

        vt[3]((void *) temp_r3);
    }
}
