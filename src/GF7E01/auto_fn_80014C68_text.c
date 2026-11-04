#include "types.h"

typedef struct {
    f32 a0;
    f32 a4;
    f32 a8;
    f32 aC;
    f32 a10;
    f32 a14;
    f32 a18;
    f32 a1C;
    f32 a20;
    f32 a24;
    f32 a28;
    f32 a2C;
    f32 a30;
    f32 a34;
    f32 a38;
} S;

typedef struct {
    f32 v0;
    f32 v4;
    f32 v8;
    f32 v10;
    f32 v14;
    f32 v18;
    f32 v20;
    f32 v24;
    f32 v28;
} M;

typedef struct {
    f32 b0;
    f32 b4;
    f32 b8;
} O;

void fn_8001234C(f32 *, u32);

u32 fn_80014C68(S *__restrict arg0, u32 arg1, O *arg2) {
    f32 v28, v24, v20, v18, v14, v10, v8, v4, v0;
    M m;

    v0 = arg0->a0;
    v4 = arg0->a4;
    v8 = arg0->a8;
    v10 = arg0->a10;
    v14 = arg0->a14;
    v18 = arg0->a18;
    v20 = arg0->a20;
    v24 = arg0->a24;
    v28 = arg0->a28;
    m.v0 = v0;
    m.v4 = v4;
    m.v8 = v8;
    m.v10 = v10;
    m.v14 = v14;
    m.v18 = v18;
    m.v20 = v20;
    m.v24 = v24;
    m.v28 = v28;
    fn_8001234C(&m.v0, arg1);
    if (arg2 != 0) {
        arg2->b0 = arg0->a30;
        arg2->b4 = arg0->a34;
        arg2->b8 = arg0->a38;
    }
    return arg1;
}
