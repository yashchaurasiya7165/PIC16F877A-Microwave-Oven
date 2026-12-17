/* 
 * File:   clcd.h
 * Author: Intel
 *
 * Created on 22 September, 2026, 10:45 PM
 */

#ifndef CLCD_H
#define	CLCD_H

#include<xc.h>
#include<string.h>

#define _XTAL_FREQ 20000000

#define E    PORTEbits.RE1
#define RS   PORTEbits.RE2

#define LINE1(x)    (0x80 + x)
#define LINE2(x)    (0xC0 + x)
#define LINE3(x)    (0x90 + x)
#define LINE4(x)    (0xD0 + x)


void init_CLCD_DDR(void);
void CLCD_initialization(void);
void send_instruction(unsigned char command);
void send_nibble(unsigned char command);

void write_clcd_str(const char *str, unsigned char address);
void write_clcd_character(char ch);


void create_loading_sign(void);


#endif	/* CLCD_H */



