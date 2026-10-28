#include "types.h"

void fn_801E7320(void);
void fn_801E6D58(u32, u32, u32);

void fn_801E7828(u32 a, u32 b, u32 c) {
    if (c == 0) {
        fn_801E7320();
    } else {
        fn_801E6D58(a, b, c);
    }
}
