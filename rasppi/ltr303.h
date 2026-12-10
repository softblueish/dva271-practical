#ifndef LTR303_C
#define LTR303_C
#include <linux/i2c-dev.h>
#include <linux/i2c.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <i2c/smbus.h>
#include <stdint.h>
#endif

int32_t init(int adapter_nr);

int32_t set_active(void);

int32_t has_new_data(void);

uint16_t sample_data_ch1(void);

uint16_t sample_data_ch0(void);

uint32_t set_gain(uint8_t gain);

uint32_t get_gain(void);

int32_t data_valid(void);