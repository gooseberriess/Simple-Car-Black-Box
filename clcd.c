#include <xc.h>
#include <string.h>
#include <stdio.h>
#include "main.h"

static char line1_primary_buf[16]={0}; // Temp buffer
static char line2_primary_buf[16]={0}; // Temp buffer

static void clcd_write(unsigned char byte, unsigned char mode)
{
    CLCD_RS = mode;
    
    CLCD_DATA_PORT = byte & 0xF0;
    CLCD_EN = HI;
    __delay_us(100);
    CLCD_EN = LOW;

    CLCD_DATA_PORT = (byte & 0x0F) << 4;
    CLCD_EN = HI;
    __delay_us(100);
    CLCD_EN = LOW;
    
    __delay_us(4100);
}

static void init_display_controller(void)
{
    /* Startup Time for the CLCD controller */
    __delay_ms(30);
    
    /* The CLCD Startup Sequence */
    clcd_write(EIGHT_BIT_MODE, INST_MODE);
    __delay_us(4100);
    clcd_write(EIGHT_BIT_MODE, INST_MODE);
    __delay_us(100);
    clcd_write(EIGHT_BIT_MODE, INST_MODE);
    __delay_us(1); 
    
    clcd_write(FOUR_BIT_MODE, INST_MODE);
    __delay_us(100);
    clcd_write(TWO_LINES_5x8_4_BIT_MODE, INST_MODE);
    __delay_us(100);
    clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
    __delay_us(500);
    clcd_write(DISP_ON_AND_CURSOR_OFF, INST_MODE);
    __delay_us(100);
}

void init_clcd(void)
{
    /* Setting the CLCD Data Port as Output */
    CLCD_DATA_PORT_DDR = 0x00;
    
    /* Setting the RS and EN lines as Output */
    CLCD_RS_DDR = 0;
    CLCD_EN_DDR = 0;
    
    init_display_controller();
}

void clcd_putch(const char data, unsigned char addr)
{
    clcd_write(addr, INST_MODE);
    clcd_write(data, DATA_MODE);
}

void clcd_print(const char *str, unsigned char addr)
{
    clcd_write(addr, INST_MODE);
    
    while (*str != '\0')
    {
        clcd_write(*str, DATA_MODE); 
        str++;
    }
}



// New functions

// Clear the clcd screen.
void clcd_clear()
{  
    clcd_write(CLEAR_DISP_SCREEN,INST_MODE);
}

// Clear line 1
void clcd_clearL1()
{
    // If line 1 already not cleared, this function will clear that line.
    if(line1_primary_buf[0]!=' ' || line1_primary_buf[2]!=' ')
    {
        
        clcd_write(LINE1(0),INST_MODE);
    
        for(int i=0;i<16;i++)
            clcd_write(' ',DATA_MODE);
        
        memset(line1_primary_buf,' ',16);
    }
}

// Clear line 2.
void clcd_clearL2()
{
    // If line 2 is already not cleared, this function will clear that line.
    if(line2_primary_buf[0]!=' ' || line2_primary_buf[2]!=' ')
    {
        clcd_write(LINE2(0),INST_MODE);
    
        for(int i=0;i<16;i++)
            clcd_write(' ',DATA_MODE);
        
        memset(line2_primary_buf,' ',16);
    }
}

void clcd_print_masked(const char *str,unsigned char addr)
{
    clcd_write(addr,INST_MODE);
    
    while(*str)
    {
        clcd_write(MASK,DATA_MODE);
        str++;
    }
}

// This function will print a text in line 1 only if the already existing
// string in line 1 is different from the currently passed string.
void clcd_printL1(const char *str, uint8_t offset)
{
   if(strcmp(line1_primary_buf,str)!=0)
   {
       clcd_clearL1();
       strcpy(line1_primary_buf,str);
       clcd_print(str,LINE1(offset));   
   }
}

// This function will print a text in line 2 only if the already existing string
// in line 2 is different the currently passed string.
void clcd_printL2(const char *str, uint8_t offset)
{
      if(strcmp(line2_primary_buf,str)!=0)
      {
          clcd_clearL2();
          strcpy(line2_primary_buf,str);
          clcd_print(str,LINE2(offset));
      }
}

void clcd_blinking_text(const char *str)
{
    clcd_clear();   
    memset(line1_primary_buf,' ',16);
    memset(line2_primary_buf,' ',16);
    
    for(int i=0;i<3;i++)
    {
        clcd_print(str,LINE1(0));
        __delay_ms(500);
        clcd_clear();
        __delay_ms(500);
    }
}