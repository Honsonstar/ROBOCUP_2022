#include "qrcode.h"
#include <string.h>

QRCODE_t qrcode;

/* 每一槽都能独立容纳完整的 DMA 请求，处理上一槽时继续接收。 */
static uint8_t rx[2][18];
static uint8_t active;

static void start_receive(UART_HandleTypeDef *port)
{
    HAL_UARTEx_ReceiveToIdle_DMA(port, rx[active], sizeof rx[active]);
}

void receive_qrcode_Init(QRCODE_t *qrcode)
{
    qrcode->huart = &huart4;
    start_receive(qrcode->huart);
}

void receive_qrcode_IRQ(QRCODE_t *qrcode, uint16_t size)
{
    const uint8_t *frame = rx[active];
    active ^= 1u;
    start_receive(qrcode->huart);

    if (size >= 9 && memcmp(frame, "HEAD", 4) == 0 && memcmp(frame + 5, "TAIL", 4) == 0) {
        qrcode->message = frame[4];
    }
}

/**********************************************************************
  * 函数名：QR_trigger_1
  * 描述: 发送设置码 命令触发1模式（发送命令后触发识读，当识读成功或者
          超过“单次识读时长”或者收到“命令触发停止”后，设备停止识读）
  * 参数：无
  * 返回值:无
***********************************************************************/
void QR_trigger_1()
{
    uint8_t command[12] = {'$', '1', '0', '8', '0', '0',
                           '0', '-', 'A', 'D', 'B', '0'}; //发送二维码请求命令$108000-ADB0
    HAL_UART_Transmit(&huart4, command, 12, 500);
}

/**********************************************************************
  * 函数名：QR_trigger_2
  * 描述: 发送命令后触发持续识读，只有当发送“命令触发停止”后设备才会停止识读；
  * 参数：无
  * 返回值:无
***********************************************************************/
void QR_trigger_2()
{
    uint8_t command[12] = {'$', '1', '0', '8', '0', '0',
                           '1', '-', '9', 'E', '8', '0'}; //发送二维码请求命令$108000-ADB0
    HAL_UART_Transmit(&huart4, command, 12, 500);
}

/**********************************************************************
  * 函数名：QR_trigger_2
  * 描述: 发送命令后触发持续识读，只有当发送“命令触发停止”后设备才会停止识读；
  * 参数：无
  * 返回值:无
***********************************************************************/
void QR_trigger_stop()
{
    uint8_t command[12] = {'$', '1', '0', '8', '0', '0',
                           '3', '-', 'F', '8', 'E', '3'}; //发送二维码请求命令$108000-ADB0
    HAL_UART_Transmit(&huart4, command, 12, 500);
}

/**********************************************************************
  * 函数名：QR_restart
  * 描述: 重启二维码设备
  * 参数：无
  * 返回值:无
***********************************************************************/
void QR_restart()
{
    uint8_t command[12] = {'$', '0', '1', '0', '5', '0',
                           '0', '-', 'E', 'E', '1', '9'}; //发送二维码重启命令
    HAL_UART_Transmit(&huart4, command, 12, 500);
}

/**********************************************************************
  * 函数名：QR_user
  * 描述: 恢复用户默认设置
  * 参数：无
  * 返回值:无
***********************************************************************/
void QR_restore_default()
{
    uint8_t command[12] = {'$', '0', '1', '0', '2', '0',
                           '2', '-', 'D', '9', '5', '6'}; //恢复用户设置
    HAL_UART_Transmit(&huart4, command, 12, 500);
}
