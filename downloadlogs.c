#include <xc.h>
#include "main.h"
#include "uart.h"
#include "clcd.h"
#include "external_eeprom.h"

extern signed int event_counter;
extern unsigned char operation;
extern unsigned char log_value[11];


static unsigned int current_viewing_event = 0; // The number of the event that is currently being viewed.
static __bit in_downloadlogs_screen;

// This function reads the logs from the event log.
static void acquire_log() 
{
    // The current_viewing_event cannot exceed the value of the event_counter, if such an attempt is made, simply return from the function.
    if ((current_viewing_event < 0) || (current_viewing_event > event_counter))
        return;
    
    // This variable has the start address of a particular log based on the event number.
    unsigned int start_address = current_viewing_event * 10;
    
    // Read the log into log_value.
    for (unsigned int i = 0; i < 10; i++) {
        log_value[i] = read_external_eeprom(start_address + i);
    }
    
    // Since this is a string, terminate it with a null character.
    log_value[10] = '\0';
}

// This function displays the log to the UART terminal after applying some formatting to the log data.
static void format_log_display() 
{
    uart_write((current_viewing_event+1)+'0'); // Show the serial number of the event (this is based on the current_viewing_event).
    uart_write(' '); // Write a space.
    
    // Traverse through each element in the log data.
    for (unsigned int i = 0; i < 10; i++) {
        uart_write(log_value[i]);
        
        // Show ':' separator to differentiate between the components of the time.
        if (i == 1 || i == 3)
            uart_write(':');
        else if (i == 5) {
            uart_write(' ');
        } else if (i == 7) {
            uart_write(' ');
        }
    }
    
    uart_write_newline(); // Print a new line to the UART terminal.
}

// This is the function to download the logs.
void downloadlogs(unsigned char key) 
{
     // If the event counter is negative, then the logs are empty. SO go back to the menu.
     if (event_counter == -1) 
     {
        clcd_blinking_text("LOGS EMPTY");    
        operation = MENU_OP;
        return;
     }
    
     // Read the log based on the current_viewing_event.
    acquire_log();
    
    // This function is used to detect if this screen was already invoked. If so, the statements within thin block will not be executed.
    // Otherwise, it will write the header to the UART terminal and also show a wait symbol on the clcd.
    if(in_downloadlogs_screen == 0)
    {
        in_downloadlogs_screen = 1;
        uart_write_string("# TIME     EV SP");
        clcd_blinking_text("....");
    }
    
    
    // Format the event log that that the current_viewing_event points to and display that formatted log to the UART terminal.
    format_log_display();
    
    // If the current_viewing_event exceeds the event_counter then all logs have been sent to the UART terminal. So, exit this screen.
    // By exiting this screen, all important values of this function will be reset.
    
    if(current_viewing_event > event_counter)
    {
        current_viewing_event = 0;
        uart_write_string("--END--");
        in_downloadlogs_screen = 0;
        operation = MENU_OP;
        clcd_blinking_text("COMPLETED");
        return;
    }
    
    // Increment the current_viewing_event, so that in the subsequent iteration, the next event log is shown.
    ++current_viewing_event;   
}
