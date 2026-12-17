/* 
 * File:   timer0.h
 * Author: Intel
 *
 * Created on 27 September, 2026, 7:35 PM
 */

#ifndef TIMER0_H
#define	TIMER0_H


void init_timer(void);
void isr(void);

extern volatile unsigned char half_sec_done;
extern volatile unsigned char one_sec_done;

#endif	/* TIMER0_H */

