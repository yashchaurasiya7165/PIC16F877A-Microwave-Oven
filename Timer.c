#include <xc.h>
#include "timer0.h"

void init_timer(void)
{
    TMR0 = 6;
    
    INTCONbits.TMR0IE = 1;  // timer0 interrupt enable
    
    OPTION_REGbits.T0CS = 0;   // timer source set as internal clock
    
    INTCONbits.TMR0IF = 0;  // Flag reset
    
    OPTION_REGbits.PSA = 1; // prescaler assign to watch dog timer
    
    
}
