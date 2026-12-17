#include <xc.h>
#include "mkp.h"

void init_matrix_keypad(void)
{
    
    TRISB = TRISB | 0x07;  // Rb0, RB1, RB2 set as read mode
    
    TRISD = TRISD & 0xF0; // RD0, RD1, RD2, RD3
    PORTD = PORTD | 0x0F;  // All connected to vdd
    
    ROW1 = 1;
    ROW2 = 1;
    ROW3 = 1;
    ROW4 = 1;
      
    OPTION_REGbits.nRBPU = 0;
}

static unsigned char scan_switch(void)
{
    ROW1 = 0;
    ROW2 = 1;
    ROW3 = 1;
    ROW4 = 1;
    __delay_us(100);
    
    if(COL1 == 0)
        return 1;
    
    else if(COL2 == 0)
        return 2; 
    
    else if(COL3 == 0)
        return 3;
    
    ROW1 = 1;
    ROW2 = 0;
    ROW3 = 1;
    ROW4 = 1;
    __delay_us(100);
    
    
    if(COL1 == 0)
        return 4;
    
    else if(COL2 == 0)
        return 5; 
    
    else if(COL3 == 0)
        return 6;
    
    ROW1 = 1;
    ROW2 = 1;
    ROW3 = 0;
    ROW4 = 1;
    __delay_us(100);
    
    
    if(COL1 == 0)
        return 7;
    
    else if(COL2 == 0)
        return 8; 
    
    else if(COL3 == 0)
        return 9;
    
    ROW1 = 1;
    ROW2 = 1;
    ROW3 = 1;
    ROW4 = 0;
    __delay_us(100);
    
    if(COL1 == 0)
        return '*';
    
    else if(COL2 == 0)
        return 0; 
    
    else if(COL3 == 0)
        return '#';
    
    return ALL_RELEASED;
}

unsigned char read_matrix_keypad(unsigned char mode)
{
    unsigned char key = scan_switch();
    
    if(mode == LEVEL)
    {
        return key ;
    }
    
    else if(mode == STATE)
    {
        static unsigned char once = 0 ;
        
        if(once == 0 && key != ALL_RELEASED)
        {
            once = 1;
            return(key & ALL_RELEASED);
        }
        
        else if(key == ALL_RELEASED)
        {
            once = 0;
        }        
    }
    __delay_ms(200);
    return ALL_RELEASED;
}
