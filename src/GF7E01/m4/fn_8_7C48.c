#include "types.h"

typedef struct { u32 f0; u32 f4; u32 f8; } S;
typedef struct { u32 a; } It;

extern void fn_8_89BC(It *, S *, u32 *, u32 **);
extern void fn_801778A0(S *);

S *fn_8_7C48(S *self, s16 flag) {
    if (self) {
        if (self) {
            if (self) {
                u32 *z = &self->f4;
                u32 y = self->f8;
                It it;
                fn_8_89BC(&it, self, &y, &z);
            }
        }
        if (flag > 0) fn_801778A0(self);
    }
    return self;
}
