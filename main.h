#ifndef MAIN_H
#define	MAIN_H
#include "adc.h"
#include "digital_keypad.h"
#include "clcd.h"
#include "i2c.h"
#include "ds1307.h"

#define PASSWORD_OVERRIDE "1001"
#define PASSWORD_MEM_START_ADDRESS 103

enum OPERATIONS{
    NONE,
    DASHBOARD_OP,
    LOGIN_OP,
    MENU_OP,
    VIEWLOG_OP,
    CLEARLOG_OP,
    SETTIME_OP,
    DOWNLOADLOG_OP,
    CHANGEPSWD_OP
};

void dashboard(unsigned char key);
void login(unsigned char key);
void menu(unsigned char key);
void viewlog(unsigned char key);
void clearlogs(unsigned char key);
void changepassword(unsigned char key);
void settime(unsigned char key);
void downloadlogs(unsigned char key);

#endif	/* MAIN_H */

