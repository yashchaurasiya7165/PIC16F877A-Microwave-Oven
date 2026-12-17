#include <xc.h>
#include "menu.h"
#include "mkp.h"
#include "timer0.h"
#include "clcd.h"

volatile unsigned char half_sec_done;
volatile unsigned char one_sec_done;
volatile unsigned char key;
volatile unsigned sec_hash_pressed = 0;


void init_fan_buzzer(void)
{
    TRISCbits.TRISC2 = 0;
    TRISCbits.TRISC1 = 0;
    
    PORTCbits.RC2 = 0;
    PORTCbits.RC1 = 0;

}

void blink(unsigned char *time, unsigned char address)
{
 
    if (half_sec_done == 0)
    {
        write_clcd_str("  ", LINE2(address));       
    }
          
    else if(half_sec_done == 1)
    {
        send_instruction(LINE2(address));
        write_clcd_character((*time / 10) + '0');
        write_clcd_character((*time % 10) + '0');
    }
}

void set_second(unsigned char *sec, unsigned char address)
{
    unsigned char loop_break = 0;
    
    while(loop_break != 1)
    {
        blink(sec,address);
        key = read_matrix_keypad(STATE);
        if(key != ALL_RELEASED)
        {
            if(key != '*'  && key != '#')
            {
                *sec = (*sec * 10) + key;
                
                if(*sec > 9)
                {
                    loop_break = 1;
                }
            }
            
            else
            {
                if(key == '*')
                {
                    *sec = 0;
                }
                
                else if(key == '#')
                {
                    sec_hash_pressed = 1 ;  
                    break;
                }
            }  
        }
        
        if(*sec > 59)
        {
            *sec = 59;        
        }
        
    }
    
    if(sec_hash_pressed != 1)
    {
        send_instruction(LINE2(address));   
        write_clcd_character((*sec / 10) + '0');
        write_clcd_character((*sec % 10) + '0');
    }
}


void set_minute(unsigned char *min, unsigned char address)
{
    unsigned char loop_break = 0;
    
    while(loop_break != 1)
    {
        blink(min,address);
        key = read_matrix_keypad(STATE);
        if(key != ALL_RELEASED)
        {
            if(key != '*'  && key != '#')
            {

                *min = (*min * 10) + key;
            }
            
            else
            {
                if(key == '*')
                {
                    *min = 0;
                }
                
                else if(key == '#')
                {
                    loop_break = 1;
                }
            }
        }
        
        if(*min > 59)
        {
            *min = 59;        
        }
      
    }
    
    send_instruction(LINE2(address));   
    write_clcd_character((*min / 10) + '0');
    write_clcd_character((*min % 10) + '0');
}




void run_mode(unsigned char *min, unsigned char *sec)
{
    unsigned char stop_flag = 0;
    PORTCbits.RC2 = ON;                                //FAN ON
    send_instruction(0x01);                            //clear display
    
    while(*min != 0 || *sec != 0)
    {
        key = read_matrix_keypad(STATE);
        
        if(key == 4)
        {
            if(PORTCbits.RC2 == OFF)
            {
                INTCONbits.GIE = 1;
                PORTCbits.RC2 = ON;                            //FAN ON
            }
            else
            {
                *sec = *sec + 30;
                if(*sec >59)
                {
                    (*min)++;
                    *sec = *sec - 60;
                }
            }
        }
        
        if(key == 5)
        {
            INTCONbits.GIE = 0;
            PORTCbits.RC2 = OFF;                                 //FAN OFF
        }
        
        if(key == 6)
        {
            *min = 0;
            *sec = 0;
            PORTCbits.RC2 = OFF;                                 //FAN OFF
            send_instruction(0x01);                            //clear display
            write_clcd_str("  Back To Menu  ", LINE2(0));
            stop_flag = 1;
            __delay_ms(2000);
            break;
        }
        
        PORTCbits.RC1 = OFF;                                    //BUZZER OFF
        
        write_clcd_str(" Time = ", LINE1(0));
        send_instruction(LINE1(11));
        write_clcd_character(':');
    
        send_instruction(LINE1(9));
        write_clcd_character((*min / 10) + '0');
        write_clcd_character((*min % 10) + '0');
        
        send_instruction(LINE1(12));
        write_clcd_character((*sec / 10) + '0');
        write_clcd_character((*sec % 10) + '0');
        
        write_clcd_str("4.START / +30sec", LINE2(0));
        write_clcd_str("5.PAUSE", LINE3(0));
        write_clcd_str("6.STOP", LINE4(0));
        
        if(one_sec_done == 1)
        {
            (*sec)--;
            one_sec_done = 0;
        }
        
        if(*min != 0 && *sec == 0)
        {
            *sec = 59;
            if(*min > 0)
                (*min)--;
        }
         
    }
    
    if(stop_flag != 1)
    {
        PORTCbits.RC2 = OFF;                                 //FAN OFF
        PORTCbits.RC1 = ON;                                 //BUZZER ON
        send_instruction(0x01);                            //clear display
        write_clcd_str("    Time UP! ", LINE2(0));
        write_clcd_str("Enjoy Your Meal", LINE3(0));
        __delay_ms(2000);
        PORTCbits.RC1 = OFF;                                 //BUZZER ON
    }
}

void set_temp(unsigned char *temp)
{
    unsigned char loop_break = 0;
    
    while(loop_break != 1)
    {
        key = read_matrix_keypad(STATE);
        
        if(key != ALL_RELEASED)
        {
            if(key != '*' && key != '#')
            {
                *temp = (*temp * 10) + key;
            
                if(*temp > 180)
                    *temp = 180;
            
                send_instruction(LINE2(7));
                write_clcd_character((*temp / 100) + '0');
                write_clcd_character(((*temp % 100)/10) + '0');
                write_clcd_character(((*temp % 100)%10) + '0');
            }
            
            else
            {
                if(key == '*')
                {
                    *temp = 0;
                    send_instruction(LINE2(7));
                    write_clcd_character((*temp / 100) + '0');
                    write_clcd_character(((*temp % 100)/10) + '0');
                    write_clcd_character(((*temp % 100)%10) + '0');
                }
                
                else if(key == '#')
                {
                    loop_break = 1;
                }
            }
        }
    }
}

void wait_for_preheating(void)
{
    unsigned char pre_heating_time = 60;
    send_instruction(0x01);                         // clear display
    write_clcd_str("  Pre Heating  ", LINE1(0));
    write_clcd_str("Time Left: 000s", LINE3(0));
    
    while(1)
    {
        send_instruction(LINE3(12));
        write_clcd_character((pre_heating_time/10) + '0');
        write_clcd_character((pre_heating_time%10) + '0');
        if(one_sec_done == 1)
        {
            one_sec_done = 0;
            pre_heating_time--;
            if(pre_heating_time == 0)
                break;
        }
    }
}