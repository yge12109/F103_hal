#ifndef __WWDG_H
#define __WWDG_H

#include "stm32f1xx_hal.h"
#include "stm32f1xx_hal_wwdg.h"

#include "typedef.h"


//Ê¹ÄÜWWDGÊ±ÖÓ
#define WWDG_CLK_ENABLE() do{    \
    __HAL_RCC_WWDG_CLK_ENABLE(); \
}while(0);

void WwdgInit(u32 u32Pres, u8 u8T, u8 u8W);

#endif
