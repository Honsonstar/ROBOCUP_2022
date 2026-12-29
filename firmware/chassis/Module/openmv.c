#include "openmv.h"
#include "bsp_delay.h"

#define HeadByte1 0x2C  //传输数据帧帧头1
#define HeadByte2 0x12  //传输数据帧帧头2
#define CmdByte 0x01    //传输数据帧命令帧
#define StatusByte 0x02 //传输数据帧状态帧
#define EndByte 0x5B    //传输数据帧帧尾

/* 定义openmv信息结构体 */
OPENMV_t openmv;

/* 每一槽都能独立容纳完整的 DMA 请求，处理上一槽时继续接收。 */
static uint8_t rx[2][12];
static uint8_t active;

static void start_receive(UART_HandleTypeDef *port)
{
    HAL_UARTEx_ReceiveToIdle_DMA(port, rx[active], sizeof rx[active]);
}

void receive_openmv_Init(OPENMV_t *openmv)
{
    openmv->huart = &huart7;
    start_receive(openmv->huart);
}

void receive_openmv_IRQ(OPENMV_t *openmv, uint16_t size)
{
    const uint8_t *frame = rx[active];
    active ^= 1u;
    start_receive(openmv->huart);

    if (size >= 5 && frame[0] == HeadByte1 && frame[1] == HeadByte2 && frame[2] == StatusByte &&
        frame[4] == EndByte) {
        openmv->message = frame[3];
    }
}

static void send_command(uint8_t code, uint32_t timeout)
{
    uint8_t frame[] = {HeadByte1, HeadByte2, CmdByte, code, EndByte};
    HAL_UART_Transmit(&huart7, frame, sizeof frame, timeout);
}

/**********************************************************************
  * 函数名：tell_openmv_to_distinguish_Strip
  * 描述: 告诉openmv 机械臂已经升起 可以开始识别条形平台
  * 参数：无
  * 返回值:无
***********************************************************************/
void tell_openmv_to_distinguish_Strip()
{
    send_command(0x01, 1000);
}

/**********************************************************************
  * 函数名：tell_openmv_to_loosen
  * 描述: 告诉openmv 机械臂已经放下 可以松开爪子
  * 参数：无
  * 返回值:无
***********************************************************************/
void tell_openmv_to_loosen()
{
    send_command(0x02, 200);
}

/**********************************************************************
  * 函数名：tell_openmv_to_distinguish_Stepped
  * 描述: 告诉openmv 机械臂已经升起 可以开始识别阶梯平台
  * 参数：无
  * 返回值:无
***********************************************************************/
void tell_openmv_to_distinguish_Stepped()
{
    send_command(0x03, 1000);
}

/**********************************************************************
  * 函数名：tell_claw_to_catch()
  * 描述: 机械臂已下降到阶梯平台对应高度 告诉爪子可以抓取
  * 参数：无
  * 返回值:无
***********************************************************************/
void tell_claw_to_catch()
{
    send_command(0x04, 1000);
    delay_ms(100);
}

/**********************************************************************
  * 函数名：distinguish_red
  * 描述: 告知爪子 识别红球
  * 参数：无
  * 返回值:无
***********************************************************************/
void distinguish_red()
{
    send_command(0x05, 1000);
}

/**********************************************************************
  * 函数名：distinguish_blue
  * 描述: 告知爪子 识别蓝球
  * 参数：无
  * 返回值:无
***********************************************************************/
void distinguish_blue()
{
    send_command(0x06, 1000);
}

/**********************************************************************
  * 函数名：tell_openmv_to_transfer
  * 描述: 告知openmv  开始倒垛的识别
  * 参数：无
  * 返回值:无
***********************************************************************/
void tell_openmv_to_transfer()
{
    send_command(0x07, 1000);
}

/**********************************************************************
  * 函数名：tell_openmv_to_catch_stake()
  * 描述: 告知openmv  开始立桩的识别
  * 参数：无
  * 返回值:无
***********************************************************************/
void tell_openmv_to_catch_stake()
{
    send_command(0x08, 1000);
}

/**********************************************************************
  * 函数名：tell_openmv_to_transfer_blue()
  * 描述: 告知openmv  开始蓝半场倒垛的识别
  * 参数：无
  * 返回值:无
***********************************************************************/
void tell_openmv_to_transfer_blue()
{
    send_command(0x09, 1000);
}

/**********************************************************************
  * 函数名：tell_openmv_to_transfer_red()
  * 描述: 告知openmv  开始红半场倒垛的识别
  * 参数：无
  * 返回值:无
***********************************************************************/
void tell_openmv_to_transfer_red()
{
    send_command(0x00, 1000);
}

void tell_openmv_to_catch_red_disc()
{
    send_command(0x0A, 1000);
}
