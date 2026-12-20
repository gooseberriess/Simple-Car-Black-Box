#include <xc.h>
#include "main.h"
#include "clcd.h"
#include "external_eeprom.h"

#define _XTAL_FREQ 20000000


static __bit in_clearlogs_screen;

extern unsigned char operation;
extern unsigned int eeprom_available_log_address;
extern signed int event_counter;

// This function will be invoked when this screen is exited.
static void exit_screen_viewlog()
{
    in_clearlogs_screen = 0;
}

// This function invokes the process for clearing the external eeprom logs and also the screen.
void clearlogs(unsigned char key)
{
    // If this screen was not already shown, execute the statements under this block.
    if(in_clearlogs_screen==0)
    {
        in_clearlogs_screen = 1;
        key = ALL_RELEASED;
    }
    

    // This loop will zero out everything from the address 0 to the address 99 which where the logs are stored.
    for(int i=0;i<100;i++)
        write_external_eeprom(i, 0);
    
    
    eeprom_available_log_address = 0; // Reset the available log address to zero.
    event_counter = -1; // Reset the event counter to -1 to signify that no logs are available.
    
    
    // The following two statements will clear the clcd entirely.
    clcd_clearL1();
    clcd_clearL2();
    
    // Show a blinking text that displays : "ALL LOGS CLEARED".
    for(int i=0;i<3;i++)
    {
        clcd_printL1("ALL LOGS CLEARED",0);
        __delay_ms(500);
        clcd_clearL1();
        __delay_ms(500);
    }
    
    // In the next iteration of the main program's loop, the menu screen will be invoked.
    operation = MENU_OP;
    
    // Reset all important variables of this screen.
    exit_screen_viewlog();
}
