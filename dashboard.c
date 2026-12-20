#include <xc.h>
#include "main.h"
#include "external_eeprom.h"

unsigned char clock_reg[3], speed[3] = {0};
char *event[ ] = {"ON", "GN", "G1", "G2", "G3", "G4", "GR", "C "};
int pos = 0;
unsigned int adc_val;
unsigned int eeprom_available_log_address = 0; // This is the next empty address that can be filled with a log value.

// The following statement declares a variable that keeps track of the number of logs that are logged. When a log is made
// the event_counter is incremented by 1. If there are no logs, then the event_counter is at -1.
signed int event_counter = -1;

// This variable is used to determine which screen must shown.
extern unsigned char operation;

void store_event() {

    char hh[2], mm[2], ss[2];
    retrieve_time(clock_reg, hh, mm, ss);

    // If the memory exhausted, then the address has reached the maximum value. So reset the address to 0.
    // In-turn, all subsequent writes will start from the 0th address.
    if (eeprom_available_log_address >= 100)
        eeprom_available_log_address = 0;

    // The maximum number of storable events is only 10, so reset the event counter after it reaches 10.
    if (event_counter >= 9)
        event_counter = 0;
    else
        ++event_counter;

    // First log the time in the order : HH,MM,SS
    write_external_eeprom(eeprom_available_log_address++, hh[0]); // B0
    write_external_eeprom(eeprom_available_log_address++, hh[1]); // B1
    write_external_eeprom(eeprom_available_log_address++, mm[0]); // B2
    write_external_eeprom(eeprom_available_log_address++, mm[1]); // B3
    write_external_eeprom(eeprom_available_log_address++, ss[0]); // B4
    write_external_eeprom(eeprom_available_log_address++, ss[1]); // B5

    // Second, log the gear position
    write_external_eeprom(eeprom_available_log_address++, event[pos][0]); // B6
    write_external_eeprom(eeprom_available_log_address++, event[pos][1]); // B7

    // Third, log the speed
    write_external_eeprom(eeprom_available_log_address++, speed[0]); // B8
    write_external_eeprom(eeprom_available_log_address++, speed[1]); // B9
                                                                    // Total = 10
}

void dashboard(unsigned char key) {

    int adc_val_local = 0;
    clcd_print(" TIME     EV  SP", LINE1(0)); // Show the title placeholder on the screen.

    // display time
    get_time(clock_reg);
    display_time(clock_reg);

    // event display ( Gear pos and speed )
    
    /*
     * 1. If switch SW4 is pressed: Goto the login screen.
     * 2. If switch SW1,SW2,SW3: Change the position variable (The Gear).
     * 
     * If one of SW1, SW2 or SW3 is pressed, an event is logged using the function: store_event().
     */
    if (key == SW4) {
        operation = LOGIN_OP;
    }
    if (key == SW1) {
        pos = 7;
        store_event();
    }
    else if (key == SW2) {
        if (pos < 6)
            pos++;

        store_event();
    }
    else if (key == SW3) {
        if (pos > 1)
            pos--;

        store_event();
    }

    clcd_print(event[pos], LINE2(10)); // Display the gear position

    adc_val_local = (read_adc(CHANNEL0)) / 10; // Reading the potentiometer value.

    
    speed[0] = (adc_val_local / 10) + '0'; // Store the first digit of the speed in speed[0] of the speed string.
    speed[1] = (adc_val_local % 10) + '0'; // Store the second digit of the speed in speed[1] of the speed string.
    
    // If the potentiometer is rotated, the value that the potentiometer provides is read using the ADC and stored in
    // adc_val. Also, no value is stored in adc_val unless the potentiometer has a significant change in the reading.
    // If the value of the potentiometer changes and it gets stored in adc_val, an event log is made using store_event().
    if ((adc_val_local > adc_val + 1) || (adc_val_local > adc_val + 1)) {
        adc_val = adc_val_local;
        store_event();
    }

    clcd_print(speed, LINE2(14)); // Display the speed

}