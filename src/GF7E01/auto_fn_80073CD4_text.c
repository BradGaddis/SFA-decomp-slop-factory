#include "types.h"

extern s32 fn_80071E0C(s32);

s32 fn_80073CD4(s32 val) {
    switch (val) {
    case 7:
    case 25:
    case 28:
        val = 1;
        break;
    case 23:
    case 26:
        val = 2;
        break;
    }
    return fn_80071E0C(val);
}
