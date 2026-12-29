#ifndef TEST_USART_H
#define TEST_USART_H

#include <stdint.h>

typedef struct {
    uint8_t *buffer;
    uint16_t capacity;
} UART_HandleTypeDef;

extern UART_HandleTypeDef huart2, huart4, huart7, huart8;
void HAL_UARTEx_ReceiveToIdle_DMA(UART_HandleTypeDef *port, uint8_t *buffer, uint16_t capacity);
uint8_t HAL_UART_Transmit(UART_HandleTypeDef *port, uint8_t *buffer, uint16_t size,
                          uint32_t timeout);
void HAL_Delay(uint32_t ms);

static inline uint32_t __get_PRIMASK(void)
{
    return 0;
}
static inline void __disable_irq(void) {}
static inline void __set_PRIMASK(uint32_t mask)
{
    (void)mask;
}

#endif
