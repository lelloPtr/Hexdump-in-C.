/*this is my version of hexdump, following the ideas of the great antirez(i'm watching his playlist on c).
size_t po is the print offset that helps to print the line enclosed the | |, as the hexdump in unix.
as regards the variable pad, it helps to padding when the lenght is multiple of the costant "HEXSUMP_CHARS_PER_LINE".*/
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <ctype.h>
#define HEXDUMP_CHARS_PER_LINE 16
#define HEXDUMP_CHARS_PER_BYTE 8

size_t a = 0; //global variable useful to keep track fo the offsets, incremented by the print_os of 16 so it will print the next hex offset.
void print_os(void){
        printf("%08zX  ",a);
        a+=16;

}

void hexdump(void *p,size_t len){
        unsigned char *byte = p;
        size_t po = 0;

        for(size_t j = 0; j<len; j++){
                if(j%HEXDUMP_CHARS_PER_LINE == 0){
                        printf("%08zX  ",(size_t)a);
                        a+=16;
                }
                printf("%02X ",byte[j]);
                if((j+1)%HEXDUMP_CHARS_PER_BYTE == 0) printf(" ");
                if((j+1)%HEXDUMP_CHARS_PER_LINE == 0 || j==len-1){
                        if(j==len-1){
                                int pad = HEXDUMP_CHARS_PER_LINE-(len%HEXDUMP_CHARS_PER_LINE);
                                pad%=HEXDUMP_CHARS_PER_LINE;
                                for(int i=0;i<pad;i++){
                                        if((i+j+1)%HEXDUMP_CHARS_PER_BYTE == 0){
                                                printf("  ");
                                        }
                                        printf("   ");
                                }
                        }
                        printf("|");
                        for(size_t i=po; i<=j; i++){
                                int c = isprint(byte[i]) ? byte[i] : '.';
                                printf("%c",c);
                        }
                        po=j+1;
                        printf("|\n");
                }
        }
}
