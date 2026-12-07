#include <stdio.h>
#include <stdlib.h>
#include "ltr303.h"

int main(){
    printf("Started light sensor program!\n");
    init(1);
    set_active();
    while(1){
        if(has_new_data()){
            uint16_t ch1 = sample_data_ch1();
            uint16_t ch0 = sample_data_ch0();
            printf("Channel 1: %d, Channel 0: %d\n",ch1,ch0);
        }
    }
    return 0;
}