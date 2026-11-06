#include "types.h"

typedef struct {
    f64 v[8];
} Blk8;

__declspec(section ".data") extern Blk8 lbl_802FA0B0;

void fn_8015D214(Blk8 arg0) {
    lbl_802FA0B0 = arg0;
}
