#include<xc.h>
#include "clcd.h"
#include "mkp.h"
#include "timer0.h"
#include "menu.h"

#pragma config WDTE = OFF

volatile unsigned char half_sec_done;
volatile unsigned char key;
volatile unsigned sec_hash_pressed;

void main(void)
{
    unsigned char temp = 0;
    unsigned char min = 0;
    unsigned char sec = 0;
    
    init_fan_buzzer();
    init_CLCD_DDR();
    CLCD_initialization();
    init_matrix_keypad();
    init_timer();

    INTCONbits.GIE = 1;
    
    // Costom character making all pixel black ()for loading)
    create_loading_sign();
    
    for(unsigned char i = 0; i<16; i++)
    {
        send_instruction(LINE1(i));
        write_clcd_character(0);
        __delay_ms(50);
    }
    
    write_clcd_str("    Power ON    ", LINE2(0));
    write_clcd_str(" Microwave Oven ", LINE3(0));
    
    for(unsigned char i = 0; i<16; i++)
    {
        send_instruction(LINE4(i));
        write_clcd_character(0);
        __delay_ms(50);
    }
    
    __delay_ms(1000);
    send_instruction(0x01);
    
    write_clcd_str("1.Micro", LINE1(0));
    write_clcd_str("2.Grill", LINE2(0));
    write_clcd_str("3.Convection", LINE3(0));
    write_clcd_str("4.Start", LINE4(0));
    
    while(1)
    {
        key = read_matrix_keypad(STATE);
        
        if(key == 1)
        {
            send_instruction(0x01);         // clear display
            write_clcd_str("  Power = 900W  ", LINE2(0));
            __delay_ms(1000);
            
            send_instruction(0x01);        //clear display
            write_clcd_str("SET TIME <MM:SS>", LINE1(0));
            write_clcd_str("TIME : 00:00", LINE2(0));
            write_clcd_str("*:CLEAR  #:ENTER", LINE4(0));
            
            
            set_second(&sec,10);
            if(sec_hash_pressed != 1)
            {
                set_minute(&min,7); 
            }
            run_mode(&min,&sec);
            sec_hash_pressed = 0;
        } 
        
        if(key == 2)
        {
            send_instruction(0x01);         // clear display
            write_clcd_str("SET TIME <MM:SS>", LINE1(0));
            write_clcd_str("TIME : 00:00", LINE2(0));
            write_clcd_str("*:CLEAR  #:ENTER", LINE4(0));
            
            
            set_second(&sec,10);
            if(sec_hash_pressed != 1)
            {
                set_minute(&min,7); 
            }
            run_mode(&min,&sec);
            sec_hash_pressed = 0;
        }
        
        if(key == 3)
        {
            send_instruction(0x01);                         // clear display
            write_clcd_str("SET Temp <*C>", LINE1(0));
            write_clcd_str("TEMP = 000", LINE2(0));
            write_clcd_str("*:CLEAR  #:ENTER", LINE4(0));
            
            set_temp(&temp);
            
            send_instruction(0x01);                         // clear display
            write_clcd_str("SET TIME <MM:SS>", LINE1(0));
            write_clcd_str("TIME : 00:00", LINE2(0));
            write_clcd_str("*:CLEAR  #:ENTER", LINE4(0));
            
            set_second(&sec,10);
            if(sec_hash_pressed != 1)
            {
                set_minute(&min,7); 
            }
            
            wait_for_preheating();
            
            run_mode(&min,&sec);
            sec_hash_pressed = 0;
        }
        
        if(key == 4)
        {
            send_instruction(0x01);                         // clear display
            write_clcd_str("SET Temp <*C>", LINE1(0));
            write_clcd_str("TEMP = 000", LINE2(0));
            write_clcd_str("*:CLEAR  #:ENTER", LINE4(0));
            
            sec = 30;
            run_mode(&min,&sec);
        }
        
        send_instruction(0x01);
        write_clcd_str("1.Micro", LINE1(0));
        write_clcd_str("2.Grill", LINE2(0));
        write_clcd_str("3.Convection", LINE3(0));
        write_clcd_str("4.Start", LINE4(0));
    }
}
