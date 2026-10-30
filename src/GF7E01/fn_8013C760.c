#include "types.h"

typedef void (*Callback)(u32, void*);

typedef struct {
    /* 0x00 */ u8 pad0[0x38];
    /* 0x38 */ Callback callback;
} Obj;

void fn_8013C760(u32 arg, Obj* obj) {
    if (obj->callback != NULL) {
        obj->callback(arg, obj);
    }
}
