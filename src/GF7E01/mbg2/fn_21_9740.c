#include "types.h"

extern s32 fn_21_8EA0(s16 *out);

typedef struct {
    s16 a;
    s16 b;
} Pair;

void fn_21_9740(u16 n, Pair *out) {
    s16 v;
    u32 i;
    u32 j;

    for (i = 0; i < n; i++) {
        if (fn_21_8EA0(&v) == 0) {
            break;
        }
        out[i].a = v;
        out[i].b = v;
    }
    for (j = i; j < n; j++) {
        out[j].a = 0;
        out[j].b = 0;
    }
}
