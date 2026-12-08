#include "iwdg.h"


IWDG_HandleTypeDef iwdgInit = {0};

/* 看门狗时间T(ms) = (4*2^pres*rlr)/40KHz
*/
void IwdgInit(u32 pres, u32 rlr)
{
    
    
    iwdgInit.Instance = IWDG;
    iwdgInit.Init.Prescaler = pres;
    iwdgInit.Init.Reload = rlr;
    
    HAL_IWDG_Init(&iwdgInit);
}

void IwdgFeed(void)
{
    HAL_IWDG_Refresh(&iwdgInit);
}

