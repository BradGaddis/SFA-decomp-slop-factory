#include "types.h"

void OSReport(const char *msg, ...);

extern void (*_dtors[])(void);

extern char lbl_11_section4_0[];

void _epilog(void) {
    void (**dtor)(void);

    for (dtor = _dtors; *dtor; dtor++) {
        (*dtor)();
    }
    OSReport(lbl_11_section4_0);
}
