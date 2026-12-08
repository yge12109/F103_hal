#ifndef __EXTI_H
#define __EXTI_H

#include "stm32f1xx_hal.h"
#include "stm32f1xx_hal_cortex.h"
#include "stm32f1xx_hal_gpio.h"

#include "key.h"


void KeyInitByExti(void);
enKEY KeyStatusGetByExti(void);
void KeyTestDemoByExti(void);
    
#endif
