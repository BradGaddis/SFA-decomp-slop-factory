#include "types.h"

struct Ret { u32 w[8]; };
class Base {
public:
    Ret m();
};
typedef Ret (Base::*PMF)();

struct Holder { u8 pad[0xc]; s32 idx; };

typedef struct Blob20 {
    u32 w0, w1, w2, w3, w4, w5, w6, w7, w8, w9;
    u32 w10, w11, w12, w13, w14, w15, w16, w17, w18, w19;
} Blob20;

typedef struct Blob10 {
    u32 w0, w1, w2, w3, w4, w5, w6, w7, w8, w9;
} Blob10;

extern "C" u8 lbl_8_bss_300[];
extern "C" PMF lbl_8_data_232C[];
extern "C" u8 lbl_8_data_A40[];

extern "C" Ret fn_8_34D2C(Base *obj, int unused, Holder *h) {
    u8 *data = lbl_8_data_A40;

    if ((s8)lbl_8_bss_300[0] == 0) {
        u8 *dst = (u8 *)lbl_8_data_232C;
        u8 *src = data + 0x1874;
        *(Blob20 *)dst = *(Blob20 *)src;
        *(Blob10 *)(dst + 0x50) = *(Blob10 *)(src + 0x50);
        lbl_8_bss_300[0] = 1;
    }
    PMF *tab = (PMF *)lbl_8_data_232C;
    return (obj->*tab[h->idx])();
}
