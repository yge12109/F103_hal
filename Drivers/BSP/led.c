#include "led.h"
#include "delay.h"

void LedInit(void)
{
    GPIO_InitTypeDef GPIO_Init = {0};
    
    /* GPIO时钟使能 */
    LED_RED_O_CLK_EN();//__HAL_RCC_GPIOB_CLK_ENABLE();
    LED_GREEN_1_CLK_EN();//__HAL_RCC_GPIOE_CLK_ENABLE();
    
    /* LED的GPIO模式配置 */
    GPIO_Init.Pin = LED_RED_0_PIN;
    GPIO_Init.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_Init.Pull = GPIO_NOPULL;
    GPIO_Init.Speed = GPIO_SPEED_FREQ_MEDIUM;
    
    HAL_GPIO_Init(LED_RED_0_PORT, &GPIO_Init);
    
    GPIO_Init.Pin = LED_GREEN_1_PIN;
    GPIO_Init.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_Init.Pull = GPIO_NOPULL;
    GPIO_Init.Speed = GPIO_SPEED_FREQ_MEDIUM;
    
    HAL_GPIO_Init(LED_GREEN_1_PORT, &GPIO_Init);
    
    /* 初始化配置默认LED状态为关 */
    LedStatusSet(en_LED_RED, OFF);
    LedStatusSet(en_LED_GREEN, OFF);
}

/*
 * LED状态配置
 */
void LedStatusSet(enLED led, u8 status)
{
    switch (led)
    {
        case en_LED_RED:
            if (ON == status)
            {
                HAL_GPIO_WritePin(LED_RED_0_PORT, LED_RED_0_PIN, LED_RED_0_ACTIVE_LEVEL);
            }
            else if (OFF == status)
            {
                HAL_GPIO_WritePin(LED_RED_0_PORT, LED_RED_0_PIN, LED_RED_0_DISACTIVE_LEVEL);
            }
            break;
        case en_LED_GREEN:
            if (ON == status)
            {
                HAL_GPIO_WritePin(LED_GREEN_1_PORT, LED_GREEN_1_PIN, LED_GREEN_1_ACTIVE_LEVEL);
            }
            else if (OFF == status)
            {
                HAL_GPIO_WritePin(LED_GREEN_1_PORT, LED_GREEN_1_PIN, LED_GREEN_1_DISACTIVE_LEVEL);
            }
            break;
        default:
            break;
    }
}

/*
 * LED流水灯
 */
void LedLiuShui(u8 count)
{
    u8 i = 0;
    
    for (i = 0; i < count; i++)
    {
        LedStatusSet(en_LED_RED, OFF);
        LedStatusSet(en_LED_GREEN, ON);
        delay_ms(500);
        LedStatusSet(en_LED_RED, ON);
        LedStatusSet(en_LED_GREEN, OFF);
        delay_ms(500);
    }
}

/*
 * LED闪烁灯
 */
void LedShanShuo(u8 count)
{
    u8 i = 0;
    
    for (i = 0; i < count; i++)
    {
        LedStatusSet(en_LED_RED, OFF);
        LedStatusSet(en_LED_GREEN, OFF);
        delay_ms(500);
        LedStatusSet(en_LED_RED, ON);
        LedStatusSet(en_LED_GREEN, ON);
        delay_ms(500);
    }
//    for (i = 0; i < count; i++)
//    {
//        HAL_GPIO_TogglePin(LED_RED_0_PORT, LED_RED_0_PIN);
//        HAL_GPIO_TogglePin(LED_GREEN_1_PORT, LED_GREEN_1_PIN);
//        delay_ms(500);
//    }
}
