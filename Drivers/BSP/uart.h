#ifndef __UART_H
#define __UART_H

#include "stm32f1xx_hal.h"
#include "stm32f1xx_hal_gpio.h"
#include "stm32f1xx_hal_uart.h"


#include "typedef.h"


/* 定义串口例程实现的几种方式，此工程会将 串口通信 常用的几种方式都实现，通过宏来区分具体是哪种方式：普通轮询、中断、中断+DMA */
#define DEBUG_UART_TEST_TYPE  2//1 /* 0:普通轮询； 1:中断； 2:中断+DMA */


/* 定义串口 与 串口时钟使能 */
#define DEBUG_UART          USART1

#define DEBUG_UART_CLK_ENABLE() do{ \
    __HAL_RCC_USART1_CLK_ENABLE(); \
}while (0);

/* 定义串口TX RX两个引脚 与 gpio时钟使能 */
#define DEBUG_UART_TX_PORT  GPIOA
#define DEBUG_UART_TX_PIN   GPIO_PIN_9

#define DEBUG_UART_RX_PORT  GPIOA
#define DEBUG_UART_RX_PIN   GPIO_PIN_10

#define DEBUG_UART_TX_RX_CLK_ENABLE() do{ \
    __HAL_RCC_GPIOA_CLK_ENABLE(); \
}while (0);


extern u8 u8RecvBuf[2];


void DebugUartInit(u32 buad);

#if DEBUG_UART_TEST_TYPE == 0
void UartSendLunXun(u8 ch);
u8 UartRecvLunXun(void);
void UartTestDemoByLunXun(void);
#elif (DEBUG_UART_TEST_TYPE == 1)
void UartTestDemoByInt(void);
#elif (DEBUG_UART_TEST_TYPE == 2)
void UartTestDemoByDma(void);
#endif

#endif
