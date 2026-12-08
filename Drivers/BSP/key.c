#include "key.h"
#include "delay.h"

#include "led.h"


void KeyInit(void)
{
    GPIO_InitTypeDef GPIO_Init = {0};
    
    KEY_UP_CLOCK_ENABLE();
    KEY_01_CLOCK_ENABLE();
    
    GPIO_Init.Mode = GPIO_MODE_INPUT;
    GPIO_Init.Pin = KEY_UP_PIN;
    GPIO_Init.Pull = GPIO_PULLDOWN;
    GPIO_Init.Speed = GPIO_SPEED_FREQ_HIGH;
    
    HAL_GPIO_Init(KEY_UP_PORT, &GPIO_Init);

#if 1    
    GPIO_Init.Mode = GPIO_MODE_INPUT;
    GPIO_Init.Pin = KEY_0_PIN | KEY_1_PIN;
    GPIO_Init.Pull = GPIO_PULLUP;
    GPIO_Init.Speed = GPIO_SPEED_FREQ_HIGH;

    HAL_GPIO_Init(KEY_0_PORT, &GPIO_Init);
#else
    GPIO_Init.Mode = GPIO_MODE_INPUT;
    GPIO_Init.Pin = KEY_0_PIN;
    GPIO_Init.Pull = GPIO_PULLUP;
    GPIO_Init.Speed = GPIO_SPEED_FREQ_HIGH;

    HAL_GPIO_Init(KEY_0_PORT, &GPIO_Init);
    
    GPIO_Init.Mode = GPIO_MODE_INPUT;
    GPIO_Init.Pin = KEY_1_PIN;
    GPIO_Init.Pull = GPIO_PULLUP;
    GPIO_Init.Speed = GPIO_SPEED_FREQ_HIGH;
    
    HAL_GPIO_Init(KEY_1_PORT, &GPIO_Init);
#endif
}


u8 KeyStatusGet(enKEY keyType)
{
    GPIO_TypeDef *pGPIOx = NULL;
    u16 GPIO_Pin = GPIO_PIN_All;
    GPIO_PinState activeState = GPIO_PIN_SET;
    
    switch (keyType)
    {
        case en_KEY_UP:
        {
            pGPIOx = KEY_UP_PORT;
            GPIO_Pin = KEY_UP_PIN;
            activeState = GPIO_PIN_SET;
            break;
        }
        case en_KEY_0:
        {
            pGPIOx = KEY_0_PORT;
            GPIO_Pin = KEY_0_PIN;
            activeState = GPIO_PIN_RESET;
            break;
        }
        case en_KEY_1:
        {
            pGPIOx = KEY_1_PORT;
            GPIO_Pin = KEY_1_PIN;
            activeState = GPIO_PIN_RESET;
            break;
        }
        default:
            break;
    }
    
//    if (activeState == HAL_GPIO_ReadPin(pGPIOx, GPIO_Pin))
//    {
//        delay_ms(10);
//        if (activeState == HAL_GPIO_ReadPin(pGPIOx, GPIO_Pin))
//        {
//            return 1;
//        }
//        else
//        {
//            return 0;
//        }
//    }
//    else
//    {
//        return 0;
//    }
    
    return ((activeState == HAL_GPIO_ReadPin(pGPIOx, GPIO_Pin)) ? 1 : 0);
}


//LongPressMode-长按时是否一直响应按键标志，1-一直响应；0-长按时只响应一次
enKEY KeyStatusGetByMode(u8 LongPressMode)
{
    enKEY retKey = en_KEY_NUM;
    static u8 u8KeyUpFlag = 1; //按键松开标志
    
    if (1 == LongPressMode)  //长按要一直响应的话，就要每次进该API时能够识别按键是否按下
    {
        u8KeyUpFlag = 1;
    }
    
    if ((1 == u8KeyUpFlag) && 
        (1 == KeyStatusGet(en_KEY_UP)) || (1 == KeyStatusGet(en_KEY_0)) || (1 == KeyStatusGet(en_KEY_1)))
    {
        delay_ms(10);
        u8KeyUpFlag = 0; //标记按键已经被按下
        if (1 == KeyStatusGet(en_KEY_UP))
            retKey = en_KEY_UP;
        else if (1 == KeyStatusGet(en_KEY_0))
            retKey = en_KEY_0;
        else if (1 == KeyStatusGet(en_KEY_1))
            retKey = en_KEY_1;
    }
    
    if ((0 == KeyStatusGet(en_KEY_UP)) && (0 == KeyStatusGet(en_KEY_0)) && (0 == KeyStatusGet(en_KEY_1)))
    {
        u8KeyUpFlag = 1; 
    }
    
    return retKey;
}


/*按键的测试演示例程，可放入主循环中调用
 * key0按下时，green led亮
 * key1按下时，red led亮
 * keyup按下时，led都灭
 */
void KeyTestDemoByGpio(void)
{
    if (en_KEY_UP == KeyStatusGetByMode(0))
    {
        LedStatusSet(en_LED_GREEN, OFF);
        LedStatusSet(en_LED_RED, OFF);
    }
    else if (en_KEY_0 == KeyStatusGetByMode(0))
    {
        LedStatusSet(en_LED_GREEN, ON);
    }
    else if (en_KEY_1 == KeyStatusGetByMode(0))
    {
        LedStatusSet(en_LED_RED, ON);
    }
}


