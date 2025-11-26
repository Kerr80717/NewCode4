#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main()
{
    printf("This is Master\n");
    //860753215809521   30ED9B9AAE7F1
    int i = 0;
    uint8_t hexArray[16] = {0};
    char str[] = "860753215809521";
    char hex[8];
    long long int num = atoll(str);
    sprintf(hex, "%llx", num);
    printf("long long int :%lld\n", num);
    printf("char hex:%s\n", hex);
    printf("hex:0x%llx\n",num);

    uint8_t myHex[]={0x30,0xed,0x9b,0x9a,0xae,0x7f,0x10};
    for(i=0;i<7;i++)
    {
        printf("%x\n",myHex[i]);
    }

    printf("\n");
    
    return 0;
}