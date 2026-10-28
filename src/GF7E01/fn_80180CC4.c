#include "types.h"

typedef struct {
    f64 f[8];
} DoubleBlock;

__declspec(section ".data") extern DoubleBlock lbl_802FA2B0;

void fn_80180CC4(DoubleBlock* out) {
    *out = lbl_802FA2B0;
}
