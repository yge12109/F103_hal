#include "beep.h"
#include "delay.h"




void BeepInit(void)
{
    GPIO_InitTypeDef GPIO_Init = {0};
    
    BEEP_CLK_EN();
    
    GPIO_Init.Pin = BEEP_PIN;
    GPIO_Init.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_Init.Pull = GPIO_NOPULL;
    GPIO_Init.Speed = GPIO_SPEED_FREQ_HIGH;
    
    
    HAL_GPIO_Init(BEEP_PORT, &GPIO_Init);
    
    BeepStatusSet(OFF);
}


void BeepStatusSet(u8 status)
{
    if (ON == status)
    {
        HAL_GPIO_WritePin(BEEP_PORT, BEEP_PIN, BEEP_ACTIVE_LEVEL);
    }
    else
    {
        HAL_GPIO_WritePin(BEEP_PORT, BEEP_PIN, BEEP_DISACTIVE_LEVEL);
    }
    
}


void BeepDiDi(u16 time)
{
    BeepStatusSet(ON);
    delay_ms(time);
    BeepStatusSet(OFF);
    delay_ms(time);
}
