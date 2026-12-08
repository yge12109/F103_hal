#ifndef __KEY_H
#define __KEY_H

#include "stm32f1xx_hal.h"
#include "stm32f1xx_hal_gpio.h"

#include "typedef.h"


/* KEY类型枚举 */
typedef enum _enKEY{
    en_KEY_UP,
    en_KEY_0,
    en_KEY_1,
    en_KEY_NUM,
}enKEY;

/* KEY时钟使能*/
#define KEY_UP_CLOCK_ENABLE()  do{     \
    __HAL_RCC_GPIOA_CLK_ENABLE();      \
}while(0);

#define KEY_01_CLOCK_ENABLE()  do{     \
    __HAL_RCC_GPIOE_CLK_ENABLE();      \
}while(0);



/* KEY的IO、管脚、有效电平定义 */
//key_up
#define KEY_UP_PORT     GPIOA
#define KEY_UP_PIN      GPIO_PIN_0

//key1
#define KEY_1_PORT      GPIOE
#define KEY_1_PIN       GPIO_PIN_3

//key2
#define KEY_0_PORT      GPIOE
#define KEY_0_PIN       GPIO_PIN_4






void KeyInit(void);
u8 KeyStatusGet(enKEY keyType);
enKEY KeyStatusGetByMode(u8 LongPressMode);

void KeyTestDemoByGpio(void);


#endif
