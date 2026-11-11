#include "types.h"

typedef struct {
    u32 w[11];
} Blob44;

u32 fn_801D0C20(u32 arg0);
s32 fn_801B6A94(void *a, void *b, void *c);
s32 fn_801CEB3C(u32 a, s32 b);
s32 fn_801D946C(void *a, s32 b);

u32 fn_801D0C20(u32 arg0) {
    s32 sp10;
    struct {
        void *p;
        s32 v;
    } spC;
    M2C_UNK sp8;
    void *arg0v;
    u32 temp_r3;
    void *temp_r31;
    u8 *phi_r8;
    s32 phi_r3;
    s32 phi_r30;

    temp_r3 = *(u32 *) ((u8 *) arg0 + 0x34C8);
    temp_r31 = *(void **) ((u8 *) arg0 + 0x1FB8);
    phi_r30 = 0;
    if (temp_r3 == 0U) {
        phi_r8 = NULL;
    } else if (*(s32 *) ((u8 *) temp_r31 + 0x88) > 0) {
        phi_r8 = NULL;
    } else {
        phi_r8 = (u8 *) (temp_r3 + 0xAD0);
    }
    if (phi_r8 == NULL) {
        phi_r3 = 0;
    } else if (*(s32 *) phi_r8 == 0) {
        phi_r3 = 0;
    } else {
        arg0v = *(void **) temp_r31;
        *(Blob44 *) ((u8 *) arg0 + 0xD64) = *(Blob44 *) (phi_r8 + 0xC);
        spC.p = phi_r8 + 0x38;
        spC.v = *(s32 *) (phi_r8 + 0x238);
        if (fn_801B6A94(arg0v, &spC, &sp8) != 0) {
            phi_r3 = fn_801CEB3C(arg0, -0xFFF0E5);
        } else {
            phi_r3 = 0;
            phi_r30 = 1;
        }
    }
    if (phi_r3 != 0) {
        return (u32) phi_r3;
    }
    *(s32 *) ((u8 *) temp_r31 + 0x74) = 2;
    if ((phi_r30 == 0) || (fn_801D946C((void *) arg0, 0x30) == 0)) {
        *(s32 *) ((u8 *) temp_r31 + 0x78) = 0xC0;
    } else {
        *(s32 *) ((u8 *) temp_r31 + 0x78) = 0xC8;
    }
    return 0U;
}
