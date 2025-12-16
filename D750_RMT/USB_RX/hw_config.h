#ifndef __HW_CONFIG_H
#define __HW_CONFIG_H

#include "stm32f10x.h"
#include "usb_type.h"

void hw_init(void);
void Enter_LowPowerMode(void);
void Leave_LowPowerMode(void);

void delay_ms(uint32_t time);

#endif /*__HW_CONFIG_H*/
