#include "types.h"

__declspec(section ".data") extern M2C_UNK gDBCommTable;

void ReserveEXI2Port(void) {
    M2C_FIELD(&gDBCommTable, M2C_UNK (**)(M2C_UNK *), 0x24)(&gDBCommTable);
}
