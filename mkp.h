/* 
 * File:   mkp.h
 * Author: Intel
 *
 * Created on 27 September, 2026, 7:34 PM
 */

#ifndef MKP_H
#define	MKP_H

#include <xc.h>

#define _XTAL_FREQ 20000000


#define LEVEL                                   0
#define STATE                                   1


#define ALL_RELEASED            0xFF

#define ROW1 PORTDbits.RD3
#define ROW2 PORTDbits.RD2
#define ROW3 PORTDbits.RD1
#define ROW4 PORTDbits.RD0

#define COL1 PORTBbits.RB0
#define COL2 PORTBbits.RB1
#define COL3 PORTBbits.RB2


void init_matrix_keypad(void);
unsigned char read_matrix_keypad(unsigned char mode);
static unsigned char scan_keypad(void);


#endif	/* MKP_H */

