#include "wwdg.h"
#include "led.h"


WWDG_HandleTypeDef wwdgHandler = {0};

/* 窗口看门狗初始化，形参分别是预分频系数、计数器值、窗口值 */
void WwdgInit(u32 u32Pres, u8 u8T, u8 u8W)
{
    WWDG_CLK_ENABLE();
    
    
    wwdgHandler.Instance = WWDG;
    wwdgHandler.Init.Prescaler = u32Pres;
    wwdgHandler.Init.Counter = u8T;
    wwdgHandler.Init.Window = u8W;
    wwdgHandler.Init.EWIMode = WWDG_EWI_ENABLE; //使能早喂狗
    
    HAL_WWDG_Init(&wwdgHandler);
}

/* mspinit */
void HAL_WWDG_MspInit(WWDG_HandleTypeDef *hwwdg)
{
    HAL_NVIC_SetPriority(WWDG_IRQn, 1, 2);
    HAL_NVIC_EnableIRQ(WWDG_IRQn);
}


/* 窗口看门狗中断服务函数入口 */
void WWDG_IRQHandler(void)
{
    HAL_WWDG_IRQHandler(&wwdgHandler); //调用窗口看门狗公共中断处理接口
}

/* 窗口看门狗提前喂狗中断回调函数 */
void HAL_WWDG_EarlyWakeupCallback(WWDG_HandleTypeDef *hwwdg)
{
    HAL_WWDG_Refresh(&wwdgHandler); //先喂狗
    
    LED_TROGGLE(en_LED_GREEN);
}

