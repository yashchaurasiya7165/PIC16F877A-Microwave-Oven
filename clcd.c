#include <xc.h>
#include "clcd.h"

void init_CLCD_DDR(void)
{
    TRISD = TRISD & 0x0F;     // RD3 to RD7 set as output
    
    TRISE1 = 0;     // E pin
    TRISE2 = 0;     // RS pin
    
    E = 0;
    RS = 0;
}

void CLCD_initialization(void)
{
    // CLCD init delay
    __delay_ms(40);
    
    
    send_nibble(0x30);
    __delay_us(4100);
    
    send_nibble(0x30);
    __delay_us(100);
    
    send_nibble(0x30);
    __delay_us(100);
    
    send_nibble(0x20);
    
    // Function set -> 4 bit data line, 2 lines , 5x8 font
    send_instruction(0x28);
    
   // Clear display
    send_instruction(0x01);
    
   //display set -> Display ON, cursor OFF, Cursor Blink OFF
    send_instruction(0x0C);
    
    //Entry mode set, Increment the cursor, Display shift OFF
    send_instruction(0x06);
    
        
}

void send_nibble(unsigned char command)
{

    PORTD = (PORTD & 0x0F) | command ;               
    
    E = 1;
    __delay_us(1);
    E = 0;
    __delay_us(10);
    
}

void send_instruction(unsigned char command)
{
    
    RS = 0;                    // Instruction mode
    
    unsigned char msb_bits = command & 0xF0;                                    
    send_nibble(msb_bits);
    
    unsigned char lsb_bits = (command << 4);
    send_nibble(lsb_bits);
    
}


void write_clcd_str(const char *str, unsigned char address)
{
    unsigned char lsb_bits;
    unsigned char msb_bits;
    
    send_instruction(address);
    RS = 1;               //Data mode
    
    
    while (*str != '\0')
    {
        msb_bits = *str & 0xF0;                                    
        send_nibble(msb_bits);
    
        lsb_bits = (*str << 4);
        send_nibble(lsb_bits);
        
        str++;
    }
}

void write_clcd_character(char ch)
{
    RS = 1;               //Data mode
    
    unsigned char msb_bits = ch & 0xF0;                                    
    send_nibble(msb_bits);
    
    unsigned char lsb_bits = (ch << 4);
    send_nibble(lsb_bits);
}

void create_loading_sign(void)
{
    unsigned char i;
    unsigned char loading[8] = {0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x00};
    send_instruction(0x40);        //select CGRAM character 0
    
    for(i = 0 ; i<8; i++)
    {
        write_clcd_character(loading[i]);      //all pixels saved in CGRAM
    }
}


