#include "types.h"

typedef struct {
    void *obj;                    /* 0x0 */
    u32 unk4;                     /* 0x4 */
    u32 unk8;                     /* 0x8 */
    void (*cb)(void *);           /* 0xC */
} S;

void fn_8_81A0(S *s) {
    if (s->cb != 0) {
        s->cb(s->obj);
    }
}
