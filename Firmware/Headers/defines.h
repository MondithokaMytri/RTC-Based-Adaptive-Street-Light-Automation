
#ifndef DEFINES_H
#define DEFINES_H

/* Write an 8-bit value at the specified bit position */
#define WRITEBYTE(WORD,STARTBIT,BYTE) \
    WORD = ((WORD & ~(0xFF << STARTBIT)) | (BYTE << STARTBIT))

/* Read the value of a single bit */
#define READBIT(WORD,BIT) \
    ((WORD >> BIT) & 1)

/* Set the specified bit */
#define SETBIT(WORD,BIT) \
    WORD = WORD | (1 << BIT)

/* Write a 4-bit value at the specified bit position */
#define WRITENIBBLE(WORD,STARTBIT,BYTE) \
    WORD = ((WORD & ~(0xF << STARTBIT)) | (BYTE << STARTBIT))

/* Read a 4-bit value from the specified bit position */
#define READNIBBLE(WORD,STARTBIT) \
    ((WORD >> STARTBIT) & 15)

#endif /* DEFINES_H */

