#include "types.h"

typedef struct { f32 x, y, z; } Vec;

extern const f32 lbl_16_rodata_23C;
extern const f32 lbl_16_rodata_2C0;
extern const f32 lbl_16_rodata_2C4;
extern u8 lbl_16_data_360[];
extern u8 lbl_16_data_370[];
extern void fn_8015D1C4(void *);
extern void fn_8015E874(Vec *, void *, void *);
extern void fn_8002045C(Vec *, Vec *);

#define IN_RANGE(v) ((v)->x >= lbl_16_rodata_23C && (v)->x < lbl_16_rodata_2C0 && \
                     (v)->y >= lbl_16_rodata_23C && (v)->y < lbl_16_rodata_2C4 && \
                     (v)->z >= lbl_16_rodata_23C)

void fn_16_24C8(u8 *self) {
    Vec v __attribute__((aligned(16)));

    fn_8015D1C4(self);
    fn_8015E874(&v, lbl_16_data_360, self + 0x80);
    fn_8002045C(&v, &v);
    *(u8 *)(self + 0x33D) = IN_RANGE(&v);
    fn_8015E874(&v, lbl_16_data_370, self + 0x80);
    fn_8002045C(&v, &v);
    *(u8 *)(self + 0x33E) = IN_RANGE(&v);
}
