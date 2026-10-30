#include "types.h"

typedef struct Record {
    u32 x;
    u32 y;
    u32 z;
} Record;

extern Record lbl_8_data_13C4;

void fn_8_2048C(u8* self, Record* record);

void fn_8_20CF8(u8* self) {
    Record local = lbl_8_data_13C4;

    fn_8_2048C(self, &local);
}
