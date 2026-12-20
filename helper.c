#include <stdio.h>
#include <string.h>
#include "helper.h"

char *concat_str_num(char *dest,int source)
{
    char src[10];
    sprintf(src,"%d",source);
    strcat(dest,src);
    
    return dest;
}

char *concat_str(char *dest, char *source)
{
    strcat(dest,source);
    
    return dest;
}

void clear_string(unsigned char *str)
{
    for(int i=0;str[i]!='\0';i++)
        str[i] = '\0';
}

void format_time(char *dest,char *source)
{
    //char source[9];  // "HH:MM:SS"
    // HH -> 
    source[0] = ((source[0] >> 4) & 0x03) + '0';
    source[1] = (source[0] & 0x0F) + '0';
    
    source[2] = ':';
    // MM 
    source[3] = ((source[1] >> 4) & 0x07) + '0';
    source[4] = (source[1] & 0x0F) + '0';
    
    source[5] = ':';
    // SS
    source[6] = ((source[2] >> 4) & 0x07) + '0';
    source[7] = (source[2] & 0x0F) + '0';
    source[8] = '\0';
}

void manipulate_strnum(char *num, uint8_t num_size, uint8_t operation) 
{
       int8_t i;
    
    if (operation == INCREMENT) {
        // Start from the last digit (right to left)
        for (i = num_size - 1; i >= 0; i--) {
            if (num[i] < '9') {
                num[i]++;     // Just needed to increment this digit
                return;       // No carry needed.
            } else {
                num[i] = '0'; // It was a '9', set to '0' and carry to next
            }
        }
    } 
    else if (operation == DECREMENT) {
        // Start from the last digit (right to left)
        for (i = num_size - 1; i >= 0; i--) {
            if (num[i] > '0') {
                num[i]--;     // Just needed to decrement this digit
                return;       // No borrow needed.
            } else {
                num[i] = '9'; // It was a '0', set to '9' and borrow from next
            }
        }
    }
}