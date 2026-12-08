#include "exti.h"
#include "led.h"
#include "beep.h"

#include "delay.h"

//定义按键值
enKEY g_keyValue = en_KEY_NUM;

//按键初始化，以外部中断的方式
void KeyInitByExti(void)
{
    GPIO_InitTypeDef Init = {0};
    
    KEY_01_CLOCK_ENABLE();
    KEY_UP_CLOCK_ENABLE();
    __HAL_RCC_AFIO_CLK_ENABLE();
    
    Init.Pin = KEY_UP_PIN;
    Init.Mode = GPIO_MODE_IT_RISING;
    Init.Pull = GPIO_PULLDOWN;
    Init.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(KEY_UP_PORT, &Init);
    
    Init.Pin = KEY_0_PIN | KEY_1_PIN;
    Init.Mode = GPIO_MODE_IT_FALLING;
    Init.Pull = GPIO_PULLUP;
    Init.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(KEY_0_PORT, &Init);
    
    HAL_NVIC_SetPriority(EXTI0_IRQn, 1, 2);
    HAL_NVIC_SetPriority(EXTI3_IRQn, 2, 1);
    HAL_NVIC_SetPriority(EXTI4_IRQn, 2, 2);
    
    HAL_NVIC_EnableIRQ(EXTI0_IRQn);
    HAL_NVIC_EnableIRQ(EXTI3_IRQn);
    HAL_NVIC_EnableIRQ(EXTI4_IRQn);
}

//通过外部中断获取按键值，带消抖
enKEY KeyStatusGetByExti(void)
{
    enKEY key = en_KEY_NUM;
    
    if (g_keyValue >= en_KEY_NUM)
    {
        return en_KEY_NUM;
    }
    
    delay_ms(20);
    
    key = g_keyValue;
    g_keyValue = en_KEY_NUM;
    
    if (KeyStatusGet(key))
    {
        
        return key;
    }
    else
    {
        return en_KEY_NUM;
    }
}


/*按键的测试演示例程，可放入主循环中调用
 * key0按下时，红绿灯一起闪烁3次
 * key1按下时，红绿灯流水3次
 * keyup按下时，led都灭
 */
void KeyTestDemoByExti(void)
{
    enKEY keyVal = en_KEY_NUM;
    
    keyVal = KeyStatusGetByExti();
    if (keyVal < en_KEY_NUM)
    {
        if (keyVal == en_KEY_UP)
        {
            LedStatusSet(en_LED_GREEN, OFF);
            LedStatusSet(en_LED_RED, OFF);
        }
        else if (keyVal == en_KEY_0)
        {
            LedShanShuo(3);
        }
        else
        {
            LedLiuShui(3);
        }
    }
}




//key_up按键的外部中断服务函数
void EXTI0_IRQHandler(void)
{
    //调用GPIO外部中断服务公共处理接口
    HAL_GPIO_EXTI_IRQHandler(KEY_UP_PIN);
}

//key_0按键的外部中断服务函数
void EXTI4_IRQHandler(void)
{
    //调用GPIO外部中断服务公共处理接口
    HAL_GPIO_EXTI_IRQHandler(KEY_0_PIN);
}

//key_1按键的外部中断服务函数
void EXTI3_IRQHandler(void)
{
    //调用GPIO外部中断服务公共处理接口
    HAL_GPIO_EXTI_IRQHandler(KEY_1_PIN);
}

/**
  * @brief  EXTI line detection callbacks.
  * @param  GPIO_Pin: Specifies the pins connected EXTI line
  * @retval None
  */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    switch (GPIO_Pin)
    {
        case KEY_UP_PIN:
            g_keyValue = en_KEY_UP;
            break;
        case KEY_0_PIN:
            g_keyValue = en_KEY_0;
            break;
        case KEY_1_PIN:
            g_keyValue = en_KEY_1;
            break;
        default:
            g_keyValue = en_KEY_NUM;
            break;
    }
}

