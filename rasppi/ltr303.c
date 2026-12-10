#include "ltr303.h"
#include <stdio.h>
#include <stdlib.h>

int file;
int addr;

uint16_t combine_bytes(uint8_t low, uint8_t high){
    return (uint16_t)(high << 8 | low);
}

uint8_t get_low_byte(uint16_t value){
    return (uint8_t)(value & 0xFF);
}

uint8_t get_high_byte(uint16_t value){
    return (uint8_t)((value >> 8) & 0xFF);
}

int32_t init(int adapter_nr){
    char filename[20];
    sprintf(filename,"/dev/i2c-%d",adapter_nr);
    if ((file = open(filename,O_RDWR)) < 0) {
    /* ERROR HANDLING; you can check errno to see what went wrong */
    exit(1);
    }
    addr = 0x29; /* The I2C address */
    if (ioctl(file,I2C_SLAVE,addr) < 0) {
        /* ERROR HANDLING; you can check errno to see what went wrong */
        exit(1);
    }
    return file;
}

uint8_t read_byte(uint8_t reg){
    __s32 res;
    res = i2c_smbus_read_byte_data(file,reg); /* Read from reg */
    return (uint8_t)res;
}

uint8_t write_byte(uint8_t reg, uint8_t value){
    i2c_smbus_write_byte_data(file,reg,value); /* Write to reg */
    return 0;
}

int32_t set_active(void){
    write_byte(0x80,0x01); /* Write 0x01 to reg 0x81 */
    return 0;
}

int32_t has_new_data(void){
    __s32 res;
    res = read_byte(0x8C); /* Read from reg 0x8C */
    if((res & 0x04) && !(res & 0x80)){
        return 1;
    }
    return 0;
}

uint16_t sample_data_ch1(void) {
    uint8_t low  = read_byte(0x88);
    uint8_t high = read_byte(0x89);
    return combine_bytes(low, high);
}

uint16_t sample_data_ch0(void) {
    uint8_t low  = read_byte(0x8A);
    uint8_t high = read_byte(0x8B); // Reading 0x8B unlocks the registers
    return combine_bytes(low, high);
}

uint32_t set_gain(uint8_t gain) {
    uint8_t bytesToSend = read_byte(0x80);
    bytesToSend = bytesToSend & 0b11100011;
    switch(gain) {
        case 1:
            bytesToSend = bytesToSend | 0b00000000;
            break;
        case 2:
            bytesToSend = bytesToSend | 0b00000100;
            break;
        case 4:
            bytesToSend = bytesToSend | 0b00001000;
            break;
        case 8:
            bytesToSend = bytesToSend | 0b00001100;
            break;
        case 48:
            bytesToSend = bytesToSend | 0b00011000;
            break;
        case 96:
            bytesToSend = bytesToSend | 0b00011100;
            break;

    }
    write_byte(0x80,bytesToSend); /* Write 0x00 to reg 0x81 */
    return 0;
}

uint32_t get_gain(void) {
    uint8_t alcControlByte = read_byte(0x80);
    uint8_t gain = (alcControlByte & 0b00011100) >> 2;
    switch(gain){
        case 0:
            return 1;
        case 1:
            return 2;
        case 2:
            return 4;
        case 3:
            return 8;
        case 6:
            return 48;
        case 7:
            return 96;

    }
    return 8;
}

int32_t data_valid(void) {
    uint8_t res;
    res = read_byte(0x8C); /* Read from reg 0x8C */
    res = (res & 0b10000000) >> 1;
    if(!res){
        return 1;
    }
    return 0;
}
