#include "types.h"

extern void (*_dtors[])(void);

void _epilog(void) {
    void (**dtor)(void);

    for (dtor = _dtors; *dtor; dtor++) {
        (*dtor)();
    }
}
