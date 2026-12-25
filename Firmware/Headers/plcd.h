
#ifndef PLCD_H
#define PLCD_H

#include "types.h"

/* LCD data and command functions */
void WriteLCD(u8 dat);
void CmdLCD(u8 cmd);
void CharLCD(u8 asciival);

/* LCD initialization and display functions */
void InitLCD(void);
void StrLCD(s8 *s);

/* Numeric display functions */
void u32LCD(u32 n);
void s32LCD(s32 sn);
void f32LCD(f32 fn, u8 ndp);

/* Custom character generation */
void BuildCGRAM(u8 *p, u8 nbytes);

/* Project menu display */
void DisplayMenu(void);

#endif /* PLCD_H */

