#include <xc.h>
#include <string.h>
#include "main.h"
#include "helper.h"
#include "external_eeprom.h"

static __bit change_password_screen = 0;
extern unsigned char operation;
static unsigned char pass[5] = {0};
static unsigned char pass_chk[5] = {0};


static void exit_change_password_screen()
{
    change_password_screen = 0;
    clear_string(pass);
    clear_string(pass_chk);
    
}

// This function invokes the change password screen.
void changepassword(unsigned char key) {

    if (change_password_screen == 0) {
        clcd_clear();
        change_password_screen = 1;
    }


    key = ALL_RELEASED;
    
    uint8_t pass_count = 0;
           
    // This is an internal while loop that is used to read the keys pressed by the user when the user is being asked to
    // enter a new password.
    while (1) {
        unsigned char localKey = read_digital_keypad(STATE);
        if (pass_count < 4) {
            clcd_printL1("NEW PASSWORD", 0); // Show the title to the user.
            
            // If SW4 is pressed, the user has entered '1'.
            if (localKey == SW4) {
                pass[pass_count++] = '1';
                __delay_ms(150);
            }
            
            // If the SW5 is pressed, the user has entered '0'.
            if (localKey == SW5) {
                pass[pass_count++] = '0';
                __delay_ms(150);
            }
            
            // Do not show the password on the screen.
            clcd_print_masked(pass, LINE2(0));
        }
        
        // If four characters has been entered, the stop accepting the password from the user.
        if(pass_count>=4)
        {
            pass_count = 0;
            break;
        }
    }
    
    clcd_clear();
    
    // This is an internal while loop which is used to read the key from the user when being asked to check the 
    // password that was already entered.
    while (1) {
        unsigned char localKey = read_digital_keypad(STATE);
        if (pass_count < 4) {
            clcd_printL1("RE-ENTER", 0); // Show the title to the user.

            // If SW4 is pressed, the user has entered '1'.
            if (localKey == SW4) {
                pass_chk[pass_count++] = '1';
                __delay_ms(150);
                localKey = ALL_RELEASED;
            }

            // If the SW5 is pressed, the user has entered '0'.
            if (localKey == SW5) {
                pass_chk[pass_count++] = '0';
                __delay_ms(150);
                localKey = ALL_RELEASED;
            }
            
            // Do not show the password on the screen.
            clcd_print_masked(pass_chk,LINE2(0));
        }
        
        // If four characters has been entered, stop accepting the password from the user.
        if(pass_count >=4)
            break;
    }
    
    // Compare the passwords that user was asked to enter and if it is same, change the password, otherwise
    // inform the user that user has entered the wrong password the second time.
    if(strcmp(pass,pass_chk)==0)
    {
        unsigned int start_addr = PASSWORD_MEM_START_ADDRESS;
        
        // This loop ensures that the new password is stored on the external EEPROM.
        for(unsigned int i=0;i<5;i++)
        {
            write_external_eeprom(start_addr+i,pass[i]);
        }
        clcd_blinking_text("CHANGE SUCCESS");
    }
    else
    {
        clcd_clearL1();
        clcd_clearL2();
        clcd_blinking_text("VERIFY WRONG");   
    }
    
    // Exit this screen.
    operation = MENU_OP;
    exit_change_password_screen();
}
