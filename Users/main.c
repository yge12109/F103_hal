
#include "includes.h"


int main(void)
{
    
    
    /////////////////////////////////// 外设初始化
    HAL_Init();                              /* 初始化Hal库 */
    sys_stm32_clock_init(RCC_PLL_MUL9);      /* 时钟初始化 PLL, 72Mhz */
    delay_init(72);                          /* 时钟频率设置 */
    LedInit();
    BeepInit();
    KeyInitByExti(); //KeyInit();
    DebugUartInit(115200);
    IwdgInit(IWDG_PRESCALER_64, 3125);        /* 初始化IWDG，系统复位时间5000ms */
    
    
    /////////////////////////////////// 上电设备启动标识
    LedStatusSet(en_LED_RED, ON);            /* 上电时红灯LED亮500ms后熄灭，用于提示用户设备启动 */
    delay_ms(500);
    LedStatusSet(en_LED_RED, OFF); 
    
    
    /////////////////////////////////// 外设初始化2
    //WwdgInit(WWDG_PRESCALER_8, 0x7F, 0x5F);   /* 初始化WWDG，系统复位时间58.254ms */
    
    /////////////////////////////////// 定时器外设初始化（通用定时器定时中断指示灯翻转、通用定时器输出PWM占空比调呼吸灯）
    //gtim_timx_int_init(5000 - 1, 7200 - 1);  /* 定时时间=(arr+1)*(psc+1)/fclk=500ms */
    //gtim_timx_pwm_chy_init(500 - 1, 72 - 1);  /* 0.5ms计数周期, 2Khz的PWM. */
    //gtim_timx_cap_chy_init(0XFFFF, 72 - 1);     /* 以1Mhz的频率计数 输入捕获 */
    gtim_timx_cnt_chy_init(0);                  /* 定时器计数初始化, 不分频，自动重装载65535 */
    gtim_timx_cnt_chy_restart();                /* 重启计数 */

    /////////////////////////////////// 用户代码初始化
    printf("start loop\r\n");
    
    
    /////////////////////////////////// 主循环
    while(1)
    {
        //TimPwmTest(); 
        //TimInputCapTest();
        TimInputCapPulseCountingTest();

        //LED_TROGGLE(en_LED_RED);
        //delay_ms(200);
        
        IwdgFeed(); //喂狗
        
        //UartTestDemoByLunXun();
        //UartTestDemoByInt();
        //UartTestDemoByDma();
    }
}


