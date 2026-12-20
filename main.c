#pragma config WDTE = OFF

#include <xc.h>
#include "clcd.h"
#include "main.h"
#include "interrupts.h"
#include "uart.h"


unsigned char operation = DASHBOARD_OP;

// A function to initialize all modules and peripherals.
void init_config()
{
    init_adc();
    init_clcd();
    init_digital_keypad();
    init_i2c(100000); 
    init_ds1307();
    init_250msTimer();
    init_uart();
}

void main(void) {
    init_config(); // Initialize all modules and peripherals.
    
    unsigned char key;
    
    /*
     * The following is the main loop of this program.
     * The value that is currently held by operation determines which screen is shown to the user.
     * The value of operation may be changed anywhere in the program (at any screen).
     * Each of dashboard(),login(),menu(), viewlog(),clearlogs(), changepassword(),setitime(), downloadlogs() is a function that
     * corresponds to a screen (that is shown to the user).
     * 
     * The if-else block in the main loop invokes the appropriate screen that corresponds to the operation.
     * 
     * The main loop continously checks for two things:
     * 1. The current key that is pressed on the keypad.
     * 2. The current value of the variable operation.
     * 
     * If operation has an unknown value, "ERROR STATE !!" shown to the user on the clcd.
     */
    
    
    while(1)
    {
        key = read_digital_keypad(STATE);       
       
        if(operation == DASHBOARD_OP)
        {
            dashboard(key);
        }
        else if(operation == LOGIN_OP)
        {
            login(key);
        }
        else if(operation == MENU_OP)
        {
            menu(key);
        }
        else if(operation == VIEWLOG_OP)
        {
            viewlog(key);
        }
        else if(operation == CLEARLOG_OP)
        {
            clearlogs(key);
        }
        else if(operation == CHANGEPSWD_OP)
        {
            changepassword(key);
        }
        else if(operation == SETTIME_OP)
        {
            settime(key);
        }
        else if(operation == DOWNLOADLOG_OP)
        {
            downloadlogs(key);
        }
        else
        {
            clcd_clear();
            clcd_printL1("ERROR STATE !!",0);
        }
           
    }
}
