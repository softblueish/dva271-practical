#include <stdio.h>
#include <stdlib.h>
#include "ltr303.h"

int gainMap[6] = {1, 2, 4, 8, 48, 96};

int main(){
    printf("Started light sensor program!\n");
    init(1);
    set_active();
    int gainLevel = 0;
    while(1){
        if(has_new_data()){
            int ch1 = sample_data_ch1();
            int ch0 = sample_data_ch0();
            uint8_t gain = get_gain();
            printf("Gain: %dx, Channel 1: %d, Channel 0: %d",gain, ch1,ch0);
            if(!data_valid())
                printf(" (Invalid data)");
            if(ch0 > 3000 && gainLevel > 0)
                gainLevel--;
            if(ch0 < 1000 && gainLevel < 5)
                gainLevel++;
            set_gain(gainMap[gainLevel]);
            printf("\n");
        }
    }
    return 0;
}