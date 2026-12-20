#include<xc.h>

#define _XTAL_FREQ 20000000

// Initialize the UART peripheral.
void init_uart()
{
    TRISC6 = 0; // Set as output for transmission.
    //TRICS7 = 1; // Set as input for reception.
    
    SPBRG = 129;
    
    BRGH = 1;
    SYNC = 0; // Async mode.
    SPEN = 1; // Serial port enable.
    TXEN = 1; // Enable transmit
    //CREN = 1; // Enable reception.
    
}

// Write a character to the terminal using UART.
void uart_write(unsigned char data)
{
    while(!TXIF);
    TXREG = data;
}

// Write a new line to the terminal using UART.
void uart_write_newline()
{
    uart_write('\r');
    uart_write('\n');
}

// Write a string to the terminal using UART.
void uart_write_string(unsigned char *str)
{
    for(int i=0;str[i]!='\0';i++)
    {
        uart_write(str[i]);
    }
    
    uart_write_newline();
}

// This is delay may be used if required during a UART communication.
void uart_delay()
{
    __delay_ms(1000); 
}