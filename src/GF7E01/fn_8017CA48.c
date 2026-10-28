#include "types.h"

void fn_8017CA9C(void* node, void** out);

void fn_8017CA48(void* node) {
    void* p = 0;

    for (;;) {
        p = *(void**) node;
        if (*(void**) p == node) {
            break;
        }
        fn_8017CA9C(node, &p);
    }
}
