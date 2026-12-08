#ifndef __IWDG_H
#define __IWDG_H

#include "stm32f1xx_hal.h"
#include "stm32f1xx_hal_iwdg.h"

#include "typedef.h"

void IwdgInit(u32 pres, u32 rlr);

void IwdgFeed(void);


#endif
