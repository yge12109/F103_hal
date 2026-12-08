#ifndef __BEEP_H
#define __BEEP_H

#include "stm32f1xx_hal.h"
#include "stm32f1xx_hal_gpio.h"

#include "typedef.h"


/* BEEP时钟使能 */
#define BEEP_CLK_EN() do{           \
    __HAL_RCC_GPIOB_CLK_ENABLE();    \
}while(0);


/* BEEP管脚、pin、电平定义 */
#define BEEP_PORT               GPIOB
#define BEEP_PIN                GPIO_PIN_8
#define BEEP_ACTIVE_LEVEL       GPIO_PIN_SET
#define BEEP_DISACTIVE_LEVEL    GPIO_PIN_RESET


void BeepInit(void);
void BeepStatusSet(u8 status);
void BeepDiDi(u16 time);

#endif
