#include "types.h"

extern void fn_801A8084(const char *, ...);
extern void fn_801A167C(void *);
extern u8 lbl_80218DA8[];

typedef struct {
    u8 unk0;
    s8 unk1;
    s8 unk2;
    u8 pad3[0x19];
    u32 unk1c;
    u32 unk20;
    u32 unk24;
    void *unk28;
    u32 unk2c;
    u8 pad30[4];
    u32 unk34;
} Obj;

void fn_801A834C(Obj *arg0) {
    Obj *p = arg0;

    if (p == NULL) {
        fn_801A8084((const char *)lbl_80218DA8);
        return;
    }
    if (p->unk1 == 0) {
        return;
    }
    p->unk1 = 0;
    if (p->unk28 != NULL && p->unk2 == 1) {
        fn_801A167C(p->unk28);
        p->unk2 = 0;
    }
    p->unk2c = 0;
    if (p == NULL) {
        fn_801A8084((const char *)lbl_80218DA8);
    } else if (p->unk1 == 0) {
        p->unk1c = 0;
        p->unk20 = 0;
        p->unk24 = 0;
    }
    p->unk34 = 0;
}
