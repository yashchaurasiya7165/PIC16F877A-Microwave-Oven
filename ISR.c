#include <xc.h>
#include "timer0.h"

volatile unsigned char half_sec_done = 0;
volatile unsigned char one_sec_done = 0;

__interrupt() void isr(void) 
{
    static unsigned int half_sec_count = 0;
    static unsigned int one_sec_count = 0;

    if(INTCONbits.TMR0IF == 1)
    {
        if(++half_sec_count == 10000)                     // 0.5 sec
        {
            half_sec_done = !half_sec_done;
            half_sec_count = 0;
        }
        
        if(++one_sec_count == 20000)                     // 1 sec
        {
            one_sec_done = 1;
            one_sec_count = 0;
        }
        
        INTCONbits.TMR0IF = 0;
    }
}

