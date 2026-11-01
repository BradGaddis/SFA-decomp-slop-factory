#include "types.h"

extern f32 lbl_80385B08;
extern const f32 lbl_8038938C;
extern const f32 lbl_803893D8;
extern void fn_800CC16C(void *, void *, void *, void *, f32);
extern void fn_800CB6B0(void *, void *, void *, void *, void *, void *, void *, void *, f32, f32);

typedef struct {
    u8 pad[8];
    f32 f8;
} Obj;

void fn_800CC4C0(Obj *arg0, void *arg1, void *arg2, void *arg3, void *arg4,
                 void *arg5, void *arg6, f32 farg0, f32 farg1) {
    u8 sp8[0x8];

    if (arg4 != 0) {
        arg0->f8 = arg0->f8 + lbl_80385B08;
    } else {
        if (arg0->f8 > lbl_803893D8) {
            fn_800CC16C(arg2, arg3, arg5, arg6, farg1);
        }
        arg0->f8 = lbl_8038938C;
    }
    fn_800CB6B0(sp8, arg0, arg1, arg2, arg3, arg4, arg5, arg6, farg0, farg1);
}
