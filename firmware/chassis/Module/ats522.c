#include "ats522.h"
#include <string.h>

/***************************  Author:wincent  *************************/
/***************************  date:2021 08    *************************/
/*                  */

ATS522_t ats522;
static uint8_t ATS522_Tx_BUF[ATS522_Tx_MAX_DATA_SIZE];
static volatile uint16_t received_size;

/* 每一槽都能独立容纳完整的 DMA 请求，处理上一槽时继续接收。 */
static uint8_t rx[2][108];
static volatile uint8_t active;

static void start_receive(UART_HandleTypeDef *port)
{
    HAL_UARTEx_ReceiveToIdle_DMA(port, rx[active], sizeof rx[active]);
}

void receive_ats522_Init(ATS522_t *ats522)
{
    ats522->huart = &huart8;
    start_receive(ats522->huart);
}

void receive_ats522_IRQ(ATS522_t *ats522, uint16_t size)
{
    active ^= 1u;
    start_receive(ats522->huart);

    received_size = size;
}

/* 模块应答由主循环在每一步指令后读取。先检查实际收包长度再取帧尾。 */
void Get_ats522(ATS522_t *ats522)
{
    // 只在复制应答时屏蔽中断，防止下一次回调切换 DMA 槽。
    uint8_t frame[sizeof rx[0]];
    uint32_t mask = __get_PRIMASK();
    __disable_irq();
    uint16_t size = received_size;
    received_size = 0;
    if (size < PRTCLEN || size > sizeof frame) {
        __set_PRIMASK(mask);
        return;
    }
    memcpy(frame, rx[active ^ 1u], size);
    __set_PRIMASK(mask);

    uint8_t len = frame[FRAMELEN];
    if (len < PRTCLEN || len > size || len != frame[LENGTH] + PRTCLEN || frame[len - 1] != ETX ||
        frame[CMDTYPE] != 0x02)
        return;

    uint8_t bcc = 0;
    for (int i = 0; i < len - 2; ++i)
        bcc ^= frame[i];
    bcc = (uint8_t)~bcc;
    if (frame[len - 2] != bcc)
        return;

    switch (ATS522_Tx_BUF[COMMAND]) {
    case 'A':
        if (frame[LENGTH] >= 2)
            ats522->ATQ = frame[INFO] | (frame[INFO + 1] << 8);
        break;
    case 'B':
        if (frame[LENGTH] >= sizeof ats522->UID)
            memcpy(ats522->UID, frame + INFO, sizeof ats522->UID);
        break;
    case 'G':
        if (frame[LENGTH] == sizeof ats522->blockdata)
            memcpy(ats522->blockdata, frame + INFO, sizeof ats522->blockdata);
        break;
    }
}

/**********************************************************************
  * 函数名：Clear_SendBUF
  * 描述: 将ats522发送数据缓冲区全部清零
  * 参数：ats522发送数据缓冲区
  * 返回值:无
***********************************************************************/
void Clear_SendBUF(uint8_t *buf)
{
    for (int i = 0; i < ATS522_Tx_MAX_DATA_SIZE; i++) {
        buf[i] = 0;
    }
}

/**********************************************************************
  * 函数名：send_Request
  * 描述:向ats522模块发送请求指令
  * 参数：无
  * 返回值:无
***********************************************************************/
uint8_t send_Request()
{
    char BCC = 0;
    ATS522_Tx_BUF[CMDTYPE] = 0x02;
    ATS522_Tx_BUF[COMMAND] = 'A';
    ATS522_Tx_BUF[LENGTH] = 0x01;
    ATS522_Tx_BUF[FRAMELEN] = ATS522_Tx_BUF[LENGTH] + PRTCLEN;
    ATS522_Tx_BUF[ATS522_Tx_BUF[FRAMELEN] - 1] = ETX;
    ATS522_Tx_BUF[INFO] = 0x52;

    for (int i = 0; i < (ATS522_Tx_BUF[FRAMELEN] - 2); i++) {
        BCC ^= ATS522_Tx_BUF[i];
    }
    ATS522_Tx_BUF[ATS522_Tx_BUF[FRAMELEN] - 2] = ~BCC;

    return HAL_UART_Transmit(&huart8, ATS522_Tx_BUF, ATS522_Tx_BUF[FRAMELEN], 1000);
}

/**********************************************************************
  * 函数名：send_Anticoll
  * 描述:向ats522模块发送防碰撞指令
  * 参数：无
  * 返回值:无
***********************************************************************/
uint8_t send_Anticoll()
{
    char BCC = 0;
    ATS522_Tx_BUF[CMDTYPE] = 0x02;
    ATS522_Tx_BUF[COMMAND] = 'B';
    ATS522_Tx_BUF[LENGTH] = 0x02;
    ATS522_Tx_BUF[FRAMELEN] = ATS522_Tx_BUF[LENGTH] + PRTCLEN;
    ATS522_Tx_BUF[ATS522_Tx_BUF[FRAMELEN] - 1] = ETX;
    ATS522_Tx_BUF[INFO] = 0x93;
    ATS522_Tx_BUF[INFO + 1] = 0x00;

    for (int i = 0; i < (ATS522_Tx_BUF[FRAMELEN] - 2); i++) {
        BCC ^= ATS522_Tx_BUF[i];
    }
    ATS522_Tx_BUF[ATS522_Tx_BUF[FRAMELEN] - 2] = ~BCC;

    return HAL_UART_Transmit(&huart8, ATS522_Tx_BUF, ATS522_Tx_BUF[FRAMELEN], 1000);
}

/**********************************************************************
  * 函数名：send_Select
  * 描述:向ats522模块发送选择指令
  * 参数：无
  * 返回值:无
***********************************************************************/
uint8_t send_Select(ATS522_t *ats522)
{
    char BCC = 0;
    ATS522_Tx_BUF[CMDTYPE] = 0x02;
    ATS522_Tx_BUF[COMMAND] = 'C';
    ATS522_Tx_BUF[LENGTH] = 0x05;
    ATS522_Tx_BUF[FRAMELEN] = ATS522_Tx_BUF[LENGTH] + PRTCLEN;
    ATS522_Tx_BUF[ATS522_Tx_BUF[FRAMELEN] - 1] = ETX;
    ATS522_Tx_BUF[INFO] = 0X93;

    /* 序列号 */
    ATS522_Tx_BUF[INFO + 1] = ats522->UID[0];
    ATS522_Tx_BUF[INFO + 2] = ats522->UID[1];
    ATS522_Tx_BUF[INFO + 3] = ats522->UID[2];
    ATS522_Tx_BUF[INFO + 4] = ats522->UID[3];

    for (int i = 0; i < (ATS522_Tx_BUF[FRAMELEN] - 2); i++) {
        BCC ^= ATS522_Tx_BUF[i];
    }
    ATS522_Tx_BUF[ATS522_Tx_BUF[FRAMELEN] - 2] = ~BCC;

    return HAL_UART_Transmit(&huart8, ATS522_Tx_BUF, ATS522_Tx_BUF[FRAMELEN], 1000);
}

/**********************************************************************
  * 函数名：send_Authkey
  * 描述:向ats522模块发送证实指令
  * 参数：ats522信息结构体
  * 返回值:无
***********************************************************************/
uint8_t send_Authkey(ATS522_t *ats522)
{
    char BCC = 0;
    ATS522_Tx_BUF[CMDTYPE] = 0x02;
    ATS522_Tx_BUF[COMMAND] = 'F';
    ATS522_Tx_BUF[LENGTH] = 0x0C;
    ATS522_Tx_BUF[FRAMELEN] = ATS522_Tx_BUF[LENGTH] + PRTCLEN;
    ATS522_Tx_BUF[ATS522_Tx_BUF[FRAMELEN] - 1] = ETX;
    ATS522_Tx_BUF[INFO] = 0x60; //密钥类型A

    /* 序列号 */
    ATS522_Tx_BUF[INFO + 1] = ats522->UID[0];
    ATS522_Tx_BUF[INFO + 2] = ats522->UID[1];
    ATS522_Tx_BUF[INFO + 3] = ats522->UID[2];
    ATS522_Tx_BUF[INFO + 4] = ats522->UID[3];

    /* 密钥A */
    ATS522_Tx_BUF[INFO + 5] = 0xFF;
    ATS522_Tx_BUF[INFO + 6] = 0xFF;
    ATS522_Tx_BUF[INFO + 7] = 0xFF;
    ATS522_Tx_BUF[INFO + 8] = 0xFF;
    ATS522_Tx_BUF[INFO + 9] = 0xFF;
    ATS522_Tx_BUF[INFO + 10] = 0xFF;

    /* 块区 */
    ATS522_Tx_BUF[INFO + 11] = 0x01;

    for (int i = 0; i < (ATS522_Tx_BUF[FRAMELEN] - 2); i++) {
        BCC ^= ATS522_Tx_BUF[i];
    }
    ATS522_Tx_BUF[ATS522_Tx_BUF[FRAMELEN] - 2] = ~BCC;

    return HAL_UART_Transmit(&huart8, ATS522_Tx_BUF, ATS522_Tx_BUF[FRAMELEN], 1000);
}

/**********************************************************************
  * 函数名：send_Read
  * 描述:向ats522模块发送读取指令
  * 参数：无
  * 返回值:无
***********************************************************************/
uint8_t send_Read()
{
    char BCC = 0;
    ATS522_Tx_BUF[CMDTYPE] = 0x02;
    ATS522_Tx_BUF[COMMAND] = 'G';
    ATS522_Tx_BUF[LENGTH] = 0x01;
    ATS522_Tx_BUF[FRAMELEN] = ATS522_Tx_BUF[LENGTH] + PRTCLEN;
    ATS522_Tx_BUF[ATS522_Tx_BUF[FRAMELEN] - 1] = ETX;

    /* 读取块区 */
    ATS522_Tx_BUF[INFO] = 0x01;

    for (int i = 0; i < (ATS522_Tx_BUF[FRAMELEN] - 2); i++) {
        BCC ^= ATS522_Tx_BUF[i];
    }
    ATS522_Tx_BUF[ATS522_Tx_BUF[FRAMELEN] - 2] = ~BCC;

    return HAL_UART_Transmit(&huart8, ATS522_Tx_BUF, ATS522_Tx_BUF[FRAMELEN], 1000);
}

uint8_t get_ball_id()
{
    Clear_SendBUF(ATS522_Tx_BUF);
    send_Request();
    HAL_Delay(110);

    Clear_SendBUF(ATS522_Tx_BUF);
    send_Anticoll();
    HAL_Delay(110);
    Get_ats522(&ats522);

    Clear_SendBUF(ATS522_Tx_BUF);
    send_Select(&ats522);
    HAL_Delay(110);
    Get_ats522(&ats522);

    Clear_SendBUF(ATS522_Tx_BUF);
    send_Authkey(&ats522);
    HAL_Delay(110);
    Get_ats522(&ats522);

    Clear_SendBUF(ATS522_Tx_BUF);
    ats522.blockdata[0] = 0; // 读卡失败时不要沿用上一颗球的编号。
    send_Read();
    HAL_Delay(110);
    Get_ats522(&ats522);
    return ats522.blockdata[0];
}
