#include "types.h"

extern "C" {

extern u8 lbl_80298498[0x10];
extern u8 lbl_802984B4[0x14];
void fn_801778A0(void*);

typedef struct {
    void* vt;
} Obj;

void* fn_801EFAB4(Obj* o, s16 a) {
    if (o != 0) {
        o->vt = lbl_802984B4;
        if (o != 0) {
            o->vt = lbl_80298498;
        }
        if (a > 0) {
            fn_801778A0(o);
        }
    }
    return o;
}

}
