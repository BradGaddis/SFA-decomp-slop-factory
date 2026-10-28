#include "types.h"

typedef u32 (*Handler)(s32);

typedef struct {
    Handler fn;
    s32 arg;
} Entry;

__declspec(section ".data") extern Entry lbl_80363398[];

u32 fn_801AAEA4(s32 idx) {
    Entry *base = lbl_80363398;

    if (base[idx].fn != 0) {
        return base[idx].fn(base[idx].arg);
    }
    return (u32) base;
}
