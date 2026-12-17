/* 
 * File:   menu.h
 * Author: Intel
 *
 * Created on 27 September, 2026, 11:39 PM
 */

#ifndef MENU_H
#define	MENU_H

#define ON     1
#define OFF    0

extern volatile unsigned char key;
extern volatile unsigned char min;
extern volatile unsigned char sec;
extern volatile unsigned sec_hash_pressed;

void init_fan_buzzer(void);
void set_second(unsigned char *sec, unsigned char address);
void set_minute(unsigned char *min, unsigned char address);
void blink(unsigned char *time,unsigned char address);

void set_temp(unsigned char *temp);
void wait_for_preheating(void);
void run_mode(unsigned char *min, unsigned char *sec);


#endif	/* MENU_H */

