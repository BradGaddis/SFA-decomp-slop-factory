#include "types.h"

typedef struct {
    u8 pad00[8];
    s32 field_8;
    u8 pad0C[0x34];
    u32 field_40;
    u32 field_44;
    u8 pad48[4];
    void *field_4C;
    u8 pad50[0x244];
    u8 field_294[0x20];
    u32 field_2B4;
} Obj;

__declspec(section ".data") extern char lbl_8021BB08[];

extern void fn_801E5338(Obj *);
extern s32 fn_801D7034(u32);
extern void fn_801E3E14(s32);
extern void fn_801E0538(const char *, ...);
extern void fn_801E6118(void *);
extern void fn_801E07D8(u32);
extern void fn_801A834C(void *);

void fn_801E4588(Obj *arg0) {
    u32 t;

    t = arg0->field_40;
    if (t != 0) {
        fn_801E5338(arg0);
        arg0->field_8 = 0;
        if (fn_801D7034(t) != 0) {
            fn_801E3E14(-0x134);
            fn_801E0538(lbl_8021BB08);
        }
        fn_801E6118(arg0->field_294);
        arg0->field_2B4 = 0;
        if (arg0->field_44 != 0) {
            fn_801E07D8(arg0->field_44);
        }
        fn_801A834C(arg0->field_4C);
    }
}
