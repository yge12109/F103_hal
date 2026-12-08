/*
 * led灯驱动头文件
 */

#ifndef __LED_H
#define __LED_H

#include "stm32f1xx_hal.h"
#include "stm32f1xx_hal_gpio.h"

#include "typedef.h"

/* LED灯枚举 */
typedef enum _enLED{
    en_LED_RED,
    en_LED_GREEN,
    en_LED_NUM,
}enLED;


/* LED时钟使能 */
#define LED_RED_O_CLK_EN()  do{     \
    __HAL_RCC_GPIOB_CLK_ENABLE(); \
}while(0);
#define LED_GREEN_1_CLK_EN()  do{     \
    __HAL_RCC_GPIOE_CLK_ENABLE(); \
}while(0);


/* LED对应管脚定义，有效电平定义 */
#define LED_RED_0_PORT   GPIOB
#define LED_RED_0_PIN    GPIO_PIN_5
#define LED_RED_0_ACTIVE_LEVEL  GPIO_PIN_RESET
#define LED_RED_0_DISACTIVE_LEVEL  GPIO_PIN_SET

#define LED_GREEN_1_PORT    GPIOE
#define LED_GREEN_1_PIN     GPIO_PIN_5
#define LED_GREEN_1_ACTIVE_LEVEL   GPIO_PIN_RESET
#define LED_GREEN_1_DISACTIVE_LEVEL   GPIO_PIN_SET

/* LED翻转宏 */
#define LED_TROGGLE(led) do{                                 \
    if (led == en_LED_RED)                                   \
    {                                                        \
        HAL_GPIO_TogglePin(LED_RED_0_PORT, LED_RED_0_PIN);   \
    }                                                        \
    else                                                     \
    {                                                         \
        HAL_GPIO_TogglePin(LED_GREEN_1_PORT, LED_GREEN_1_PIN);  \
    }                                                             \
}while(0);



void LedInit(void);
void LedStatusSet(enLED led, u8 status);
void LedLiuShui(u8 count);
void LedShanShuo(u8 count);

#endif
