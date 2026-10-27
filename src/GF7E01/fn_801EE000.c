#include "types.h"

__declspec(section ".data") extern M2C_UNK gDBCommTable;

void fn_801EE000(void) {
    M2C_FIELD(&gDBCommTable, M2C_UNK (**)(M2C_UNK *), 0xC)(&gDBCommTable);
}
