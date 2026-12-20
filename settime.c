#include <xc.h>
#include <stdlib.h>
#include <stdio.h>
#include "main.h"
#include "ds1307.h"
#include "interrupts.h"
#include "helper.h"


// A union that holds the value of the time.
typedef union {

    struct {
        unsigned char hh[2]; // Hours
        unsigned char mm[2]; // Minutes
        unsigned char ss[2]; // Seconds
    } component;

    unsigned char completetime[6]; // This member is used to access the above values at once.

} Time;


static __bit in_settime_screen = 0;
static uint8_t time_part = 0;
unsigned char clock_reg[3];
static unsigned int timer_500ms;
extern unsigned char operation;

// This function is used to show time on the CLCD.
static void show_time(Time time, uint8_t part) 
{
    // The part = 0 is the hours.
    if (part == 0) 
    {
        if(timer_500ms%3==2)
        {
            clcd_putch(' ',LINE2(0));
            clcd_putch(' ',LINE2(1));
        }
        else
        {
            clcd_putch(time.component.hh[0], LINE2(0));
            clcd_putch(time.component.hh[1], LINE2(1));
        }     
    }
    else
    {
        clcd_putch(time.component.hh[0],LINE2(0));
        clcd_putch(time.component.hh[1],LINE2(1));
    }

    clcd_putch(':', LINE2(2));
    
    // The part = 1 is the minutes
    if (part == 1) {
        
        if(timer_500ms%3==2)
        {
            clcd_putch(' ', LINE2(3));
            clcd_putch(' ', LINE2(4));
        }
        else
        {
            clcd_putch(time.component.mm[0], LINE2(3));
            clcd_putch(time.component.mm[1], LINE2(4));
        }      
    }
    else
    {
        clcd_putch(time.component.mm[0], LINE2(3));
        clcd_putch(time.component.mm[1], LINE2(4));
    }

    clcd_putch(':', LINE2(5));
    
    // The part = 2 is the seconds.
    if (part == 2) 
    {
        if(timer_500ms%3==2)
        {
            clcd_putch(' ',LINE2(6));
            clcd_putch(' ',LINE2(7));
        }
        else
        {
            clcd_putch(time.component.ss[0], LINE2(6));
            clcd_putch(time.component.ss[1], LINE2(7));
        }
    }
    else
    {
        clcd_putch(time.component.ss[0], LINE2(6));
        clcd_putch(time.component.ss[1], LINE2(7));
    }
}

static void exit_settime_screen()
{
    in_settime_screen = 0;
    time_part = 0;
    untrack_500ms();
}

// This function is used to set the time.
void settime(unsigned char key) {
    
    Time time; // This union hold the current time.
    
    // If this function is invoked for the first time after the being exited before, the following block will be executed.
    if (in_settime_screen == 0) {
        clcd_clear(); // Clear the lcd screen.
        get_time(clock_reg); // Get the current time.
        // Extract the time from clock_reg into the Time union so that it can be manipulated.
        retrieve_time(clock_reg,time.component.hh,time.component.mm,time.component.ss); 
        in_settime_screen = 1; // Prevent this block from being executed again until this screen is exited.
        track_500ms(&timer_500ms); // A 500 millisecond timer track is being done.
        key = ALL_RELEASED; // Reset the key.
    }
     
    // Display the title
    clcd_printL1("CHANGE TIME", 0);
    
    // Show the time with component of the time specified by time_part blinking.
    show_time(time,time_part);
    
    // Move left
    if(key == SW2)
    {
        if(time_part<=1)
            ++time_part;
    }
    
    // Move right
    if(key == SW1)
    {
        if(time_part>=1)
            --time_part;
    }
    
    // Increase the time
    if(key == SW3)
    {
        /*
         * manipulate_strnum(): This function is used to increment or decrement a number that held in a string from.
         * The time_part variable decides which component of the time the user is trying to change. If it is 
         * 1-> Hour , 2-> Minute, 3-> Seconds.
         * Based on the part that the user selects, the user will be able to increment the time.
         */
        switch(time_part)
        {
            case 0:
                if(!(time.component.hh[0]=='2' && time.component.hh[1]=='3'))
                    manipulate_strnum(time.component.hh,2,INCREMENT);
            break;
            
            case 1:
                if(!(time.component.mm[0]=='5' && time.component.mm[1]=='9'))
                    manipulate_strnum(time.component.mm,2,INCREMENT);
            break;
            
            case 2:
                if(!(time.component.ss[0]=='5' && time.component.ss[1]=='9'))
                    manipulate_strnum(time.component.ss,2,INCREMENT);
            break;
        }
    }
    
    // Decrease the time
    if(key == SW4)
    {
        switch(time_part)
        {
                    /*
         * manipulate_strnum(): This function is used to increment or decrement a number that held in a string from.
         * The time_part variable decides which component of the time the user is trying to change. If it is 
         * 1-> Hour , 2-> Minute, 3-> Seconds.
         * Based on the part that the user selects, the user will be able to decrement the time.
         */
            case 0:
                if(!(time.component.hh[0]=='0' && time.component.hh[1]=='0'))
                    manipulate_strnum(time.component.hh,2,DECREMENT);
            break;
            
            case 1:
                if(!(time.component.mm[0]=='0' && time.component.mm[1]=='0'))
                    manipulate_strnum(time.component.mm,2,DECREMENT);
            break;
            
            case 2:
                if(!(time.component.ss[0]=='0' && time.component.ss[1]=='0'))
                    manipulate_strnum(time.component.ss,2,DECREMENT);
            break;
        }
    }
    
    // Set the time in the RTCand go back to the menu screen.
    if(key == SW5)
    {
        set_time(time.component.hh,time.component.mm,time.component.ss); // This function sets the time in the RTC.
        clcd_blinking_text("NEW TIME SET"); // Show the user that the time in RTC has been set.
        exit_settime_screen(); // Exit the screen.
        operation = MENU_OP; // This statement ensures that the menu screen shown.
    }
}
