#include <xc.h>
#include "clcd.h"
#include "external_eeprom.h"
#include "main.h"
#include "helper.h"

extern unsigned char operation;
static __bit in_viewlog_screen = 0;
//extern unsigned int eeprom_available_log_address;
extern signed int event_counter;

//static unsigned int eeprom_current_viewing_log_address = 0;
unsigned char log_value[11];
static unsigned int current_viewing_event = 0;

// This screen exits this screen and before exiting resets all important variables of this screen.
static void exit_screen_viewlog() {
    in_viewlog_screen = 0;
    for(int i=0;i<10;i++)
    {
        log_value[i] = '\0';
    }
}

// This function is used to acquire the logs from the user.
static void acquire_log() {
    
    // If the currently viewing event is set to a value less than 0 over over the maximum events that is in the external EEPROM,
    // simply return.
    if ((current_viewing_event < 0) || (current_viewing_event > event_counter))
        return;

    unsigned int start_address = current_viewing_event * 10; // This address changes based on the currently viewing event.
    
    // Acquire all details for the current event.
    for (unsigned int i = 0; i < 10; i++) {
        log_value[i] = read_external_eeprom(start_address + i);
    }
    
    // The log_value must be seen as a string to be displayed on the CLCD. So, end the string with '\0'.
    log_value[10] = '\0';
}

// This function places the logs on the screen.
static void format_log_display() {
    clcd_clearL2();
    unsigned int pos = 0;
    clcd_putch((current_viewing_event+1)+'0',LINE2(pos++));
    clcd_putch(' ',LINE2(pos++));
    
    // Loop through the data of a particular log and show it on the screen.
    for (unsigned int i = 0; i < 10; i++) {
        clcd_putch(log_value[i], LINE2(pos++));

        if (i == 1 || i == 3) // For showing the separator between components of the time.
            clcd_putch(':', LINE2(pos++));
        else if (i == 5) {
            //clcd_putch(' ', LINE2(pos++));
            clcd_putch(' ', LINE2(pos++));
        } else if (i == 7) {
            clcd_putch(' ', LINE2(pos++));
        }
    }
}

// This is the function that will be invoked for viewing logs on the clcd.
void viewlog(unsigned char key) {
    if (in_viewlog_screen == 0) {
        clcd_clear();
        in_viewlog_screen = 1;
        key = ALL_RELEASED;
    }

    acquire_log();
    
    // If the event counter is -1, there are no events to show. So inform the user that the logs are empty.
    if (event_counter == -1) {
        clcd_clearL1();
        clcd_clearL2();

        for (int i = 0; i < 3; i++) {
            clcd_printL1("LOGS EMPTY", 0);
            __delay_ms(500);
            clcd_clearL1();
            __delay_ms(500);
        }
        operation = MENU_OP;
        exit_screen_viewlog();
        return;
    } else { // If the event counter is not -1, the first display the title. Then display the logs under the title.
        clcd_printL1("# TIME     EV SP", 0);
        format_log_display(); // Display the formatted logs.
    }

    // Scroll Down
    if (key == SW1) {
        if (current_viewing_event <= event_counter)
            ++current_viewing_event;
    }

    // Scroll Up
    if (key == SW2) {
        if (current_viewing_event >= 0)
            --current_viewing_event;
    }
    
    // If the key SW4 is pressed then, go back to the menu.
    if(key == SW4)
    {
        operation = MENU_OP;
        exit_screen_viewlog();
        clcd_clear();
        return;
    }
}
