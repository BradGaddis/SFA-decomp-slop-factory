#include "types.h"

extern void (*_dtors[])();

void _epilog(void) {
    void (**p)() = _dtors;

    while (*p != 0) {
        (*p)();
        p++;
    }
}
