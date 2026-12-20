#include <xc.h>
#include "main.h"
#include "clcd.h"
#include "helper.h"

static __bit in_menu_screen;

// SW2 - Hover / Scroll Up
// SW1 - Hover / Scroll Down

static uint8_t inframe_menu_numbers[] = {0, 1}; // Each of the number in this array is the menu number.
static uint8_t inframe_menu_selected_number = 0; // This signifies the menu number that is being selected currently.
extern unsigned char operation;

// This function resets all important variables.
static void exit_menu_screen()
{
    in_menu_screen = 0;
}

// The menu function
void menu(unsigned char key) {
    // The entries available in the menu.
    char menu_entries[5][7] =
    {
        {"VW LG"},
        {"CLR LG"},
        {"DWN LG"},
        {"ST TM."},
        {"CH PS."}
    };
    
    // This function detects if we are in the menu screen, if so the screen cleared and the key value is reset.
    if(in_menu_screen==0)
    {
        clcd_clearL1();
        clcd_clearL2();
        key = ALL_RELEASED;
        in_menu_screen = 1;
    }
    
    
    // The following two statements is used to highlight the menu on the clcd.
    clcd_highlightL1(menu_entries[inframe_menu_numbers[0]],0,inframe_menu_selected_number==inframe_menu_numbers[0]);
    clcd_highlightL2(menu_entries[inframe_menu_numbers[1]],0,inframe_menu_selected_number==inframe_menu_numbers[1]);
    
    
    // Scroll Down
    if(key == SW1)
    {
        // If the selected option is not number 4, continue incrementing 
        // the selected option when scroll down button is pressed.
        if(inframe_menu_selected_number!=4)
        {
            ++inframe_menu_selected_number;
        }
        
        // If the last option is not on the lcd screen, continue incrementing.
        if(inframe_menu_numbers[1]!=4)
        {
            ++inframe_menu_numbers[0];
            ++inframe_menu_numbers[1];
        }
    }
    
    // Scroll Up
    if(key == SW2)
    {
        // If the selected option is not number 0, continue decrementing
        // the selected option when scroll up button is pressed.
        if(inframe_menu_selected_number!=0)
        {
            --inframe_menu_selected_number;
        }
        
        // Unless the first option is not on the lcd screen, continue decrementing.
        if(inframe_menu_numbers[0]!=0)
        {
            --inframe_menu_numbers[0];
            --inframe_menu_numbers[1];
        }
    }
    
    // If SW5 is pressed, trigger exit screen and go back to the dashboard.
    if(key == SW5)
    {
        operation = DASHBOARD_OP;
        exit_menu_screen();
        return;
    }
    
    // This portion decides on the operation to perform when a selection is complete.
    // If switch SW4 is pressed, based on the current value of selected menu entry (which is inframe_menu_selected_number), the appropriate
    // screen is invoked.
    // The value that goes to operation decides the final screen displayed to the user.
    if(key == SW4)
    {
        switch(inframe_menu_selected_number)
        {
            case 0:
                operation = VIEWLOG_OP;
                exit_menu_screen();
            break;
            
            case 1:
                operation = CLEARLOG_OP;
                exit_menu_screen();
            break;
            
            case 2:
                operation = DOWNLOADLOG_OP;
                exit_menu_screen();
            break;
            
            case 3:
                operation = SETTIME_OP;
                exit_menu_screen();
            break;
            
            case 4:
                operation = CHANGEPSWD_OP;
                exit_menu_screen();
            break;
            
            default:
                ;
        }
    }
}
