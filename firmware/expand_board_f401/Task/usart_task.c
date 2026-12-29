#include "usart_task.h"

#define START_BYTE_1 0x55 //帧头1
#define START_BYTE_2 0x55 //帧头2
#define END_BYTE 0x88     //帧尾

/* 发送给主控的循迹信息*/
static uint8_t TRACKING_BOARD_TX_BUF[6];

static uint8_t pack_bar(const bool bar[])
{
    uint8_t bits = 0;
    for (int i = 1; i <= 8; ++i)
        bits = (bits << 1) | bar[i];
    return bits;
}

void pack_bar_message(bool frontbar[], bool backbar[], bool sidebar[])
{
    TRACKING_BOARD_TX_BUF[0] = START_BYTE_1;
    TRACKING_BOARD_TX_BUF[1] = START_BYTE_2;
    TRACKING_BOARD_TX_BUF[2] = pack_bar(frontbar);
    TRACKING_BOARD_TX_BUF[3] = pack_bar(backbar);
    TRACKING_BOARD_TX_BUF[4] = pack_bar(sidebar);
    TRACKING_BOARD_TX_BUF[5] = END_BYTE;
}

void send_tracking_message(void)
{
    HAL_UART_Transmit(&huart2, TRACKING_BOARD_TX_BUF, sizeof TRACKING_BOARD_TX_BUF, 50);
}
