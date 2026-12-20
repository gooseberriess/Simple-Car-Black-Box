#include<stdint.h>
#include<string.h>

#ifndef CLCD_H
#define	CLCD_H

#define _XTAL_FREQ                  20000000

#define CLCD_DATA_PORT_DDR          TRISD
#define CLCD_RS_DDR                 TRISE2
#define CLCD_EN_DDR                 TRISE1

#define CLCD_DATA_PORT              PORTD
#define CLCD_RS                     RE2
#define CLCD_EN                     RE1

#define INST_MODE                   0
#define DATA_MODE                   1

#define HI                          1
#define LOW                         0

#define LINE1(x)                    (0x80 + x)
#define LINE2(x)                    (0xC0 + x)

#define EIGHT_BIT_MODE              0x33
#define FOUR_BIT_MODE               0x02
#define TWO_LINES_5x8_4_BIT_MODE    0x28
#define CLEAR_DISP_SCREEN           0x01
#define DISP_ON_AND_CURSOR_OFF      0x0C



void init_clcd(void);
void clcd_putch(const char data, unsigned char addr);
void clcd_print(const char *str, unsigned char addr);


// New macros

#define MASK '*'

#define clcd_highlightL1(str,offset,is_highlight) { \
                                                        if(is_highlight) \
                                                        {\
                                                            char disp[10] = ">"; \
                                                            strcat(disp,str); \
                                                            clcd_printL1(disp,offset); \
                                                        }\
                                                        else\
                                                        {\
                                                            clcd_printL1(str,offset); \
                                                        }\
                                                  }
#define clcd_highlightL2(str,offset,is_highlight) { \
                                                        if(is_highlight)\
                                                        {\
                                                            char disp[10] = ">"; \
                                                            strcat(disp,str); \
                                                            clcd_printL2(disp,offset); \
                                                        }\
                                                        else\
                                                        {\
                                                            clcd_printL2(str,offset);\
                                                        }\
                                                   }
                                                   
                                                        

// New functions

void clcd_clear();
void clcd_clearL1();
void clcd_clearL2();
void clcd_print_masked(const char *str, unsigned char addr);
void clcd_printL1(const char *str,uint8_t offset);
void clcd_printL2(const char *str,uint8_t offset);
void clcd_blinking_text(const char *str);

#endif	/* CLCD_H */

