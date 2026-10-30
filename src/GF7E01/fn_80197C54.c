#include "types.h"

typedef struct {
    s32 field_0;
    u8 pad4[4];
    s32 field_8;
    s32 field_C;
} Obj;

extern Obj lbl_8034AEA0;

extern void fn_801A32B4(void);
extern void fn_801A56B0(void);
extern void fn_801A5DF8(void);
extern void fn_801A1FAC(void);
extern void fn_801A88A8(void);
extern void fn_8019DBD0(void);
extern void fn_801AB1A0(s32, s32);
extern void fn_801AA9D4(void);
extern void fn_801991B4(void);
extern void fn_8019EA6C(void);
extern void fn_801A9670(void);
extern void fn_801AA4A8(void);
extern void fn_801AA57C(void);
extern void fn_8019DBB0(void);

void fn_80197C54(void) {
    Obj *p = &lbl_8034AEA0;

    if (--p->field_0 == 0) {
        fn_801A32B4();
        fn_801A56B0();
        fn_801A5DF8();
        fn_801A1FAC();
        fn_801A88A8();
        fn_8019DBD0();
        fn_801AB1A0(2, 1);
        fn_801AB1A0(4, p->field_C);
        fn_801AB1A0(5, p->field_8);
        fn_801AA9D4();
        fn_801991B4();
        fn_8019EA6C();
        fn_801A9670();
        fn_801AA4A8();
        fn_801AA57C();
        fn_8019DBB0();
    }
}
