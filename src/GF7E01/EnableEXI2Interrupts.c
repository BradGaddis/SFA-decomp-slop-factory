#include "types.h"

__declspec(section ".data") extern u8 TRK_Use_BBA;
__declspec(section ".data") extern M2C_UNK gDBCommTable;

void EnableEXI2Interrupts(void) {
    if (((u8) TRK_Use_BBA == 0) && (((M2C_UNK (*)()) M2C_FIELD(&gDBCommTable, M2C_UNK (**)(), 4)) != NULL)) {
        M2C_FIELD(&gDBCommTable, M2C_UNK (**)(), 4)();
    }
}
