#include <xc.h>
#include "interrupts.h"

int *system_1s = NULL; // This is incremented every one second.
int *system_500ms = NULL; // This is incremented every 500 millisecond.

void init_250msTimer()
{
    T0CS = 0;
    PSA = 0;
    OPTION_REGbits.PS = 0b111;
    
    TMR0 = 61;
    TMR0IE = 1;
    GIE = 1;
}


void __interrupt() ISR()
{ 
    // A timer that executes an event after every 250ms.
    static int count_250ms = 0;
    static int count_500ms = 0;
    static int count_1s = 0;
    if(TMR0IF)
    {
        TMR0IF = 0;
        TMR0 = 61;
        count_250ms++;
        
        // If this counts 25 times, 250 milliseconds has passed.
        if(count_250ms >= 25)
        {
            ++count_1s;
            ++count_500ms;
            count_250ms = 0;
        }
        
        // If this count_500ms counts 2 times, 500 milliseconds has passed.
        if(count_500ms >=2)
        {
            if(system_500ms!=NULL)
                ++(*system_500ms);
            
            count_500ms = 0;
            
        }
        
        // If this count_1s counts 4 times, 1 second has passed.
        if(count_1s >=4)
        {
            if(system_1s!=NULL)
                ++(*system_1s);
            
            count_1s = 0;
        }
    }
}

// A function to track 1 seconds.
void track_1s(int *variable)
{
    system_1s = variable;
}

// This function stops the 1 second tracker.
void untrack_1s()
{
    system_1s = NULL;
}

// This function tracks changes every 500 milliseconds.
void track_500ms(int *variable)
{
    system_500ms = variable;
}

// This function stops the 500 millisecond tracker.
void untrack_500ms()
{
    system_500ms = NULL;
}