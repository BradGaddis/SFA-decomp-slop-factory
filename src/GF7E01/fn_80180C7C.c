#include "types.h"

typedef struct {
    f64 a[8];
} Big;

__declspec(section ".data") extern Big lbl_802FA2B0;

void fn_80180C7C(void *arg0) {
    lbl_802FA2B0 = *(Big *) arg0;
}
