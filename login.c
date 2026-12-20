#include <xc.h>
#include <string.h>
#include "main.h"
#include "interrupts.h"
#include "helper.h"
#include "external_eeprom.h"

extern unsigned char operation;  

static __bit in_login_screen = 0;
static unsigned char pass[5];
static uint8_t pass_count = 0;
static unsigned int count_30s = 0;
static uint8_t attempts = 0;


static void exit_screen_login()
{
    attempts = 0;
    count_30s = 0;
    pass_count = 0;
    clear_string(pass);
    in_login_screen = 0;
}

static _Bool is_password_correct()
{
    if(strcmp(pass,PASSWORD_OVERRIDE)==0)
        return 1;
    
    unsigned int start_addr = PASSWORD_MEM_START_ADDRESS;
    for(unsigned int i=0;i<5;i++)
    {
        if(pass[i] != read_external_eeprom(start_addr+i))
            return 0;
    }
    
    return 1;
}

void login(unsigned char key) {


    // To prevent the previous key from being recorded again.
    if (in_login_screen == 0) {
        key = ALL_RELEASED;
        in_login_screen = 1;
        for(int i=0;i<5;i++)
            pass[i] = '\0';
        clcd_clear();
    }

    // Accept password inputs only if less than four password characters are entered.

    if (pass_count < 4) {
        clcd_printL1("ENTER PASSWORD", 0);

        if (key == SW4) {
            pass[pass_count++] = '1';
        }

        if (key == SW5) {
            pass[pass_count++] = '0';
        }
        clcd_print_masked(pass, LINE2(0));
    }
    

    // If the password input is four or over, the evaluate the password.
    if (pass_count >= 4) 
    {
        // If the password input is correct, then goto the dashboard page.
        if (is_password_correct()) 
        {
            //clcd_printL1("CORRECT", 0);
            exit_screen_login();
            operation = MENU_OP;
        } 
        else 
        {  
            // If the password is incorrect, show wrong password three times and if the password is still wrong,
            // then wait for 30 seconds before allowing the user to enter the password.
            
            // The logic for the number counting the attempts.
            if(attempts != 3)
            {
                clcd_printL1("WRONG PASSWORD", 0);
                char disp[14] = "Attempts: ";
                clcd_printL2(concat_str_num(disp,(attempts+1)),0);
                ++attempts;
                pass_count = 0;
                clear_string(pass);
                __delay_ms(1000);
                clcd_clear();
            }
            else
            {
                // The logic for waiting 30 seconds.
                while(1)
                {                  
                    if(count_30s == 30)
                    {
                        attempts = 0;
                        pass_count = 0;
                        clear_string(pass);
                        count_30s = 0;
                        untrack_1s();
                        clcd_clear();
                        break;
                    }
                    
                    track_1s(&count_30s);
                    char disp[9] = "Wait: ";
                    clcd_printL1(concat_str_num(disp,count_30s),0);
                    clcd_clearL2();
                }
            }
        }
    }
}
