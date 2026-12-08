#include "uart.h"
#include "led.h"
#include "delay.h"
#if (DEBUG_UART_TEST_TYPE == 2)
#include "stm32f1xx_hal_dma.h"
#endif


/******************************************************************************************/
/* 加入以下代码, 支持printf函数, 而不需要选择use MicroLIB */

#if 1
#include "stdio.h"

#if (__ARMCC_VERSION >= 6010050)            /* 使用AC6编译器时 */
__asm(".global __use_no_semihosting\n\t");  /* 声明不使用半主机模式 */
__asm(".global __ARM_use_no_argv \n\t");    /* AC6下需要声明main函数为无参数格式，否则部分例程可能出现半主机模式 */

#else
/* 使用AC5编译器时, 要在这里定义__FILE 和 不使用半主机模式 */
#pragma import(__use_no_semihosting)

struct __FILE
{
    int handle;
    /* Whatever you require here. If the only file you are using is */
    /* standard output using printf() for debugging, no file handling */
    /* is required. */
};

#endif

/* 不使用半主机模式，至少需要重定义_ttywrch\_sys_exit\_sys_command_string函数,以同时兼容AC6和AC5模式 */
int _ttywrch(int ch)
{
    ch = ch;
    return ch;
}

/* 定义_sys_exit()以避免使用半主机模式 */
void _sys_exit(int x)
{
    x = x;
}

char *_sys_command_string(char *cmd, int len)
{
    return NULL;
}


/* FILE 在 stdio.h里面定义. */
FILE __stdout;

/* MDK下需要重定义fputc函数, printf函数最终会通过调用fputc输出字符串到串口 */
int fputc(int ch, FILE *f)
{
    while ((DEBUG_UART->SR & 0X40) == 0);     /* 等待上一个字符发送完成 */

    DEBUG_UART->DR = (uint8_t)ch;             /* 将要发送的字符 ch 写入到DR寄存器 */
    //HAL_UART_Transmit(&g_stDebugUartHandler, (uint8_t*)&ch, 1, HAL_MAX_DELAY);
    return ch;
}
#endif








/* 串口句柄 */
UART_HandleTypeDef g_stDebugUartHandler = {0};
//串口接收buf
u8 u8RecvBuf[2] = {0};

#if (DEBUG_UART_TEST_TYPE == 2)
//串口发送的DMA句柄
DMA_HandleTypeDef g_stDebugUartTxHandler = {0};
//串口接收的DMA句柄
DMA_HandleTypeDef g_stDebugUartRxHandler = {0};
#endif


/* debug串口初始化--uart1 */
void DebugUartInit(u32 buad)
{
    g_stDebugUartHandler.Instance = DEBUG_UART;
    
    g_stDebugUartHandler.Init.BaudRate = buad;
    g_stDebugUartHandler.Init.WordLength = UART_WORDLENGTH_8B;
    g_stDebugUartHandler.Init.StopBits = UART_STOPBITS_1;
    g_stDebugUartHandler.Init.Parity = UART_PARITY_NONE;
    g_stDebugUartHandler.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    g_stDebugUartHandler.Init.Mode = UART_MODE_TX_RX;
    //g_stDebugUartHandler.Init.OverSampling = UART_OVERSAMPLING_16;
    

    HAL_UART_Init(&g_stDebugUartHandler); //此接口内部会调用使能Uart

#if (DEBUG_UART_TEST_TYPE == 1)
    //中断初始化
    HAL_NVIC_SetPriority(USART1_IRQn, 1, 2);
    HAL_NVIC_EnableIRQ(USART1_IRQn);
    
    //使能串口中断接收，该函数会开启接收中断：标志位 RXNE
    HAL_UART_Receive_IT(&g_stDebugUartHandler, u8RecvBuf, 1);
    
#elif (DEBUG_UART_TEST_TYPE == 2)
    //使能DMA1时钟
    __HAL_RCC_DMA1_CLK_ENABLE();
    
    // RX: USART1_RX → DMA1 Channel5, 外设→内存, NORMAL模式, 1字节
    g_stDebugUartRxHandler.Instance = DMA1_Channel5;
    g_stDebugUartRxHandler.Init.Direction = DMA_PERIPH_TO_MEMORY;
    g_stDebugUartRxHandler.Init.PeriphInc = DMA_PINC_DISABLE;
    g_stDebugUartRxHandler.Init.MemInc = DMA_MINC_ENABLE;
    g_stDebugUartRxHandler.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    g_stDebugUartRxHandler.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
    g_stDebugUartRxHandler.Init.Mode = DMA_NORMAL;
    g_stDebugUartRxHandler.Init.Priority = DMA_PRIORITY_VERY_HIGH;
    HAL_DMA_Init(&g_stDebugUartRxHandler);
    __HAL_LINKDMA(&g_stDebugUartHandler, hdmarx, g_stDebugUartRxHandler); //将dma接收句柄绑定到串口句柄上
    
    // TX: USART1_TX → DMA1 Channel4, 内存→外设，normal模式
    g_stDebugUartTxHandler.Instance = DMA1_Channel4;
    g_stDebugUartTxHandler.Init.Direction = DMA_MEMORY_TO_PERIPH;
    g_stDebugUartTxHandler.Init.MemInc = DMA_MINC_ENABLE;
    g_stDebugUartTxHandler.Init.PeriphInc = DMA_PINC_DISABLE;
    g_stDebugUartTxHandler.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    g_stDebugUartTxHandler.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
    g_stDebugUartTxHandler.Init.Mode = DMA_NORMAL;
    g_stDebugUartTxHandler.Init.Priority = DMA_PRIORITY_HIGH;
    HAL_DMA_Init(&g_stDebugUartTxHandler);
    __HAL_LINKDMA(&g_stDebugUartHandler, hdmatx, g_stDebugUartTxHandler); //将dma发送句柄绑定到串口句柄上
    
    //使能dma中断
    HAL_NVIC_SetPriority(DMA1_Channel5_IRQn, 1, 2);
    HAL_NVIC_EnableIRQ(DMA1_Channel5_IRQn); //rx完成中断
    HAL_NVIC_SetPriority(DMA1_Channel4_IRQn, 1, 2);
    HAL_NVIC_EnableIRQ(DMA1_Channel4_IRQn); //tx完成中断
    
    //usart中断初始化
    HAL_NVIC_SetPriority(USART1_IRQn, 1, 2);
    HAL_NVIC_EnableIRQ(USART1_IRQn);
    
    
    //启动一次DMA接收（1字节）
    HAL_UART_Receive_DMA(&g_stDebugUartHandler, u8RecvBuf, 1);
#endif
}



/**
 * @brief       UART底层初始化函数
 * @param       huart: UART句柄类型指针
 * @note        此函数会被HAL_UART_Init()调用
 *              完成时钟使能，引脚配置，中断配置
 * @retval      无
 */
void HAL_UART_MspInit(UART_HandleTypeDef *huart)
{
    GPIO_InitTypeDef gpio_init_struct = {0};

    if (huart->Instance == DEBUG_UART)                          /* 如果是串口1，进行串口1 MSP初始化 */
    {
        DEBUG_UART_TX_RX_CLK_ENABLE();                          /* 使能串口TX \ RX脚时钟 */
        DEBUG_UART_CLK_ENABLE();                                /* 使能串口时钟 */
        
        gpio_init_struct.Pin = DEBUG_UART_TX_PIN;               /* 串口发送引脚号 */
        gpio_init_struct.Mode = GPIO_MODE_AF_PP;                /* 复用推挽输出 */
        gpio_init_struct.Speed = GPIO_SPEED_FREQ_HIGH;          /* IO速度设置为高速 */
        HAL_GPIO_Init(DEBUG_UART_TX_PORT, &gpio_init_struct);
                
        gpio_init_struct.Pin = DEBUG_UART_RX_PIN;               /* 串口RX脚 模式设置 */
        gpio_init_struct.Mode = GPIO_MODE_AF_INPUT;             /* 串口RX脚 必须设置成输入模式 */
        gpio_init_struct.Pull = GPIO_PULLUP;                    /* 上拉 */
        
        HAL_GPIO_Init(DEBUG_UART_RX_PORT, &gpio_init_struct);
    }
}

#if (DEBUG_UART_TEST_TYPE == 0)
void UartSendLunXun(u8 ch)
{
    while ((DEBUG_UART->SR & 0X40) == 0);     /* 等待上一个字符发送完成 */

    DEBUG_UART->DR = ch;             /* 将要发送的字符 ch 写入到DR寄存器 */
}

u8 UartRecvLunXun(void)
{
    u8 ch = 0xFF;
    
    while ((DEBUG_UART->SR & 0X20) == 0);     /* 等待数据接收可以读出 */

    ch = DEBUG_UART->DR;             /* 将接收到的字符从DR寄存器写入到 ch */
    
    return ch;
}

void UartTestDemoByLunXun(void)
{
#if 0
    printf("zzz\r\n");
    if (0x15 == UartRecvLunXun())
    {
        UartSendLunXun(0x35);
        printf("  aaa\r\n");
    }
    printf("ccc\r\n");
#else

    enLED led = en_LED_NUM;
    
    // ★ 清空 RX 缓冲，丢弃所有 TX 活动期间残留的字节
    while (__HAL_UART_GET_FLAG(&g_stDebugUartHandler, UART_FLAG_RXNE)) {
        (void)g_stDebugUartHandler.Instance->DR;   // 读 DR 清除 RXNE
    }
    
    HAL_UART_Receive(&g_stDebugUartHandler, u8RecvBuf, sizeof(u8RecvBuf), HAL_MAX_DELAY); //200);
    HAL_UART_Transmit(&g_stDebugUartHandler, u8RecvBuf, sizeof(u8RecvBuf), 100);
    if (u8RecvBuf[0] == 'R')
    {
        led = en_LED_RED;
    }
    else if (u8RecvBuf[0] == 'G')
    {
        led = en_LED_GREEN;
    }
    
    if (led != en_LED_NUM)
    {
        LedStatusSet(led, ((u8RecvBuf[1] == '1') ? ON : OFF));
    }
    
    printf("zzz\n");
    printf("ccc\n");
    
#endif
}


#elif (DEBUG_UART_TEST_TYPE == 1)
//串口中断服务函数
void USART1_IRQHandler(void)
{
    //串口中断公共处理函数,内部会调用HAL_UART_RxCpltCallback
    HAL_UART_IRQHandler(&g_stDebugUartHandler);
}

//接收完成中断回调
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == DEBUG_UART)
    {
        if (u8RecvBuf[0] == 'R')
        {
            LedStatusSet(en_LED_RED, ON);
            HAL_UART_Transmit_IT(&g_stDebugUartHandler, u8RecvBuf, 1);
        }
        else
        {
            LedStatusSet(en_LED_RED, OFF);
        }
        
        
        HAL_UART_Receive_IT(&g_stDebugUartHandler, u8RecvBuf, 1); //重新使能串口接收中断
    }
}

void UartTestDemoByInt(void)
{
    delay_ms(100);
    printf("***\n");

}


#elif (DEBUG_UART_TEST_TYPE == 2)
//dma中断服务函数
void DMA1_Channel5_IRQHandler(void)
{
    HAL_DMA_IRQHandler(&g_stDebugUartRxHandler); //dma中断公共服务函数
}
//dma中断服务函数
void DMA1_Channel4_IRQHandler(void)
{
    HAL_DMA_IRQHandler(&g_stDebugUartTxHandler); //dma中断公共服务函数
}

//串口中断服务函数
void USART1_IRQHandler(void)
{
    //串口中断公共处理函数,内部会调用HAL_UART_RxCpltCallback
    HAL_UART_IRQHandler(&g_stDebugUartHandler);
}

//接收完成中断回调
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == DEBUG_UART)
    {

        if (u8RecvBuf[0] == 'R')
        {
            LedStatusSet(en_LED_RED, ON);
            HAL_UART_Transmit_DMA(&g_stDebugUartHandler, u8RecvBuf, 1);
        }
        else
        {
            LedStatusSet(en_LED_RED, OFF);
        }
        
        HAL_UART_Receive_DMA(&g_stDebugUartHandler, u8RecvBuf, 1); //重新使能串口接收中断
    }
}

void UartTestDemoByDma(void)
{
    delay_ms(100);
    //printf("### %d %c\n", count, val);

}

#endif






