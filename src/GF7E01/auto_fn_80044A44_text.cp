#include "types.h"

extern "C" {

typedef struct {
    u8 pad[0x168];
    u32 arr[1];
} Q;

extern u32 lbl_80227508[4];
extern void fn_8015D214(u32);
extern void fn_8015D25C(void*);
extern void fn_80025C58(void*);

void fn_80044A44(u8* p) {
    Q* q = *(Q**)(p + 0x10);
    u32 a = *(u32*)(p + 0xE0);
    u32 b = ((u8*)q)[0x155];
    u32 idx = (a != 0) + (b != 0) * 2;
    fn_8015D214(q->arr[lbl_80227508[idx]]);
    fn_8015D25C(p + 0x40);
    if ((*(u16*)(p + 6) & 2) != 0) {
        fn_80025C58(p);
    }
}

}
