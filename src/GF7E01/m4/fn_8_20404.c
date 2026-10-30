#include "types.h"

typedef struct Record {
    u32 x;
    u32 y;
    u32 z;
} Record;

extern Record lbl_8_data_1424;

void fn_8_1F584(u8* self, Record* record);

void fn_8_20404(u8* self) {
    Record local = lbl_8_data_1424;

    fn_8_1F584(self, &local);
}
