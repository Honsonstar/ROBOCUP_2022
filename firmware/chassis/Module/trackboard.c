#include "trackboard.h"

#define START_BYTE_1 0x55 //帧头1
#define START_BYTE_2 0x55 //帧头2
#define END_BYTE 0x88     //帧尾

TRACKINGBOARD_t front_bar = {.id = FRONT_BAR};
TRACKINGBOARD_t back_bar = {.id = BACK_BAR};
TRACKINGBOARD_t side_bar = {.id = SIDE_BAR};

static void unpack_bar(TRACKINGBOARD_t *bar, uint8_t bits)
{
    // 扩展板将第 1 路打包到最高位，第 8 路打包到最低位。
    for (int i = 1; i <= 8; ++i) {
        bar->ttl_msg[i] = (bits & (0x80u >> (i - 1))) != 0;
    }
}

/* 每一槽都能独立容纳完整的 DMA 请求，处理上一槽时继续接收。 */
static uint8_t rx[2][14];
static uint8_t active;

static void start_receive(UART_HandleTypeDef *port)
{
    HAL_UARTEx_ReceiveToIdle_DMA(port, rx[active], sizeof rx[active]);
}

void receive_trackboard_Init(TRACKINGBOARD_t *trackboard)
{
    trackboard->huart = &huart2;
    start_receive(trackboard->huart);
}

void receive_trackboard_IRQ(TRACKINGBOARD_t *trackboard, uint16_t size)
{
    const uint8_t *frame = rx[active];
    active ^= 1u;
    start_receive(trackboard->huart);

    // 帧后可能跟有扩展板 printf 输出的 CR/LF。
    if (size < 6 || frame[0] != START_BYTE_1 || frame[1] != START_BYTE_2 || frame[5] != END_BYTE)
        return;

    unpack_bar(&front_bar, frame[2]);
    unpack_bar(&back_bar, frame[3]);
    unpack_bar(&side_bar, frame[4]);
}
