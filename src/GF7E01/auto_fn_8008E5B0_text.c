#include "types.h"

typedef struct {
    u8 pad0[0x38];
    s16 f_38;
} Obj;

extern Obj lbl_802B2900;
extern void *lbl_80385F08;
void fn_8003CE84(Obj *, void *);
void fn_8003CFD0(Obj *, void *);

void fn_8008E5B0(void *arg) {
    if (arg != lbl_80385F08 && ((Obj *) arg)->f_38 <= 0) {
        fn_8003CE84(&lbl_802B2900, arg);
        fn_8003CFD0(&lbl_802B2900, arg);
    }
}
