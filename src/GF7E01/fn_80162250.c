#include "types.h"

extern void *fn_80169320(void *);
extern void fn_80163878(void *, void *, f32, f32, s32);

void fn_80162250(void *arg0, void *arg1, f32 x, f32 y) {
    void *a = fn_80169320(arg0);

    if (a == NULL) {
        return;
    }
    {
        void *b = fn_80169320(arg1);

        if (b == NULL) {
            return;
        }
        fn_80163878(a, b, x, y, 0);
    }
}
