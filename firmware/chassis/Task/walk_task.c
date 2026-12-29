#include "walk_task.h"
#include "track_task.h"
#include "imu_task.h"
#include "motor.h"
#include "time_cnt.h"
#include "catch_task.h"
#include "lsc.h"
#include "bsp_delay.h"
#include "put_task.h"
#include "openmv.h"
#include "stack_transfer.h"
#include "turntable_task.h"
#include "qrcode.h"

uint8_t red_mode = 0;
uint8_t blue_mode = 0;

int front_bar_sum = 0;
int side_bar_sum = 0;
int back_bar_sum = 0;

extern uint32_t waittime;

Testime Timer;

extern uint8_t putBallOrder[9];

/**********************************************************************
  * 函数名：blue_or_red
  * 描述: 选择红蓝模式
  * 参数：无
  * 返回值:无
***********************************************************************/
void blue_or_red()
{
    while (1) {
        if (HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_14) == 1) {
            red_mode = 1;
            break;
        } else if (HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_15) == 1) {
            blue_mode = 1;
            break;
        }
    }

    if (red_mode) {
        distinguish_red();
        path_plan_red();
    } else if (blue_mode) {
        distinguish_blue();
        path_plan_blue();
    }
}

void walk_two_warehouse_blue()
{
    waittime = 295;
    while (waittime != 0) {
        set_chassis_speed(0, 20, 0);
    }
    set_chassis_speed(0, 0, 0);
    delay_ms(500);
}

void walk_two_warehouse_red()
{
    waittime = 295;
    while (waittime != 0) {
        set_chassis_speed(0, 20, 0);
    }
    set_chassis_speed(0, 0, 0);
    delay_ms(500);
}

/**********************************************************************
  * 函数名：walk_to_warehouse_column3
  * 描述: 从仓库边缘走到第三列
  * 参数：无
  * 返回值:无
***********************************************************************/
void walk_to_warehouse_column3()
{
    waittime = 370;
    while (waittime != 0) {
        set_chassis_speed(0, 20, 0);
    }
    set_chassis_speed(0, 0, 0);
    delay_ms(500);
}

/**********************************************************************
  * 函数名：walk_to_warehouse_column4
  * 描述: 从仓库边缘走到第四列
  * 参数：无
  * 返回值:无
***********************************************************************/
void walk_to_warehouse_column4_red()
{
    waittime = 160;
    while (waittime != 0) {
        set_chassis_speed(0, 20, 0);
    }
    set_chassis_speed(0, 0, 0);
    delay_ms(500);
}

/**********************************************************************
  * 函数名：walk_to_warehouse_column4
  * 描述: 从仓库边缘走到第四列
  * 参数：无
  * 返回值:无
***********************************************************************/
void walk_to_warehouse_column4_blue()
{
    waittime = 150;
    while (waittime != 0) {
        set_chassis_speed(0, -20, 0);
    }
    set_chassis_speed(0, 0, 0);
    delay_ms(500);
}

/**********************************************************************
  * 函数名：walk_one_warehouse
  * 描述: 仓库定位（行走一格仓库的距离）
  * 参数：无
  * 返回值:无
***********************************************************************/
void walk_one_warehouse_red()
{
    waittime = 158;
    while (waittime != 0) {
        set_chassis_speed(0, 20, 0);
    }
    set_chassis_speed(0, 0, 0);
    delay_ms(500);
}

void walk_line3_to_line2_red()
{
    waittime = 158;
    while (waittime != 0) {
        set_chassis_speed(0, 20, 0);
    }
    set_chassis_speed(0, 0, 0);
    delay_ms(500);
}

/**********************************************************************
  * 函数名：walk_one_warehouse
  * 描述: 仓库定位（行走一格仓库的距离）
  * 参数：无
  * 返回值:无
***********************************************************************/
void walk_one_warehouse_blue()
{
    waittime = 162;
    while (waittime != 0) {
        set_chassis_speed(0, 20, 0);
    }
    set_chassis_speed(0, 0, 0);
    delay_ms(500);
}

/**********************************************************************
  * 函数名：walk_line4_to_line_3
  * 描述: 仓库定位（从第四列走到第三列）
  * 参数：无
  * 返回值:无
***********************************************************************/
void walk_line4_to_line_3()
{
    waittime = 155;
    while (waittime != 0) {
        set_chassis_speed(0, 20, 0);
    }
    set_chassis_speed(0, 0, 0);
    delay_ms(500);
}

/**********************************************************************
  * 函数名：walk_to_line_1
  * 描述: 回到第一列仓库
  * 参数：无
  * 返回值:无
***********************************************************************/
void walk_to_line_1()
{
    waittime = 500;
    while (waittime != 0) {
        set_chassis_speed(0, -20, 0);
    }
    set_chassis_speed(0, 0, 0);
    delay_ms(500);
}

/**********************************************************************
  * 函数名：walk_to_line_1
  * 描述: 回到第一列仓库
  * 参数：无
  * 返回值:无
***********************************************************************/
void walk_line2_to_line_1_red()
{
    waittime = 161;
    while (waittime != 0) {
        set_chassis_speed(0, 20, 0);
    }
    set_chassis_speed(0, 0, 0);
    delay_ms(500);
}

/**********************************************************************
  * 函数名：walk_to_line_1
  * 描述: 回到第一列仓库
  * 参数：无
  * 返回值:无
***********************************************************************/
void walk_line2_to_line_1_blue()
{
    waittime = 163;
    while (waittime != 0) {
        set_chassis_speed(0, 20, 0);
    }
    set_chassis_speed(0, 0, 0);
    delay_ms(500);
}

/**********************************************************************
  * 函数名：walk_two_warehouse
  * 描述: 仓库定位（行走两格仓库的距离）
  * 参数：无
  * 返回值:无
***********************************************************************/
void walk_two_warehouse()
{
    waittime = 285;
    while (waittime != 0) {
        set_chassis_speed(0, 20, 0);
    }
    set_chassis_speed(0, 0, 0);
    delay_ms(500);
}

/**********************************************************************
  * 函数名：hit_baffle_red
  * 描述: 撞击挡板
  * 参数：无
  * 返回值:无
***********************************************************************/
void hit_baffle_red()
{
    while (1) {
        set_chassis_speed(30, 0, 0);
        if (HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_14) == 1 &&
            HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_15) == 0) {
            set_chassis_speed(15, 0, 10);
        }

        if (HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_14) == 0 &&
            HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_15) == 1) {
            set_chassis_speed(15, 0, -10);
        }
        if (HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_14) == 1 && HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_15) == 1)
            break;
    }
    set_chassis_speed(0, 0, 0);

    /* 向后退  直到平台边缘 */
    while (1) {
        set_chassis_speed(2, -45, 0);
        if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_12) == 0 && HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_14) == 1)
            break;
    }
    set_chassis_speed(0, 0, 0);
}

/**********************************************************************
  * 函数名：hit_baffle_blue
  * 描述: 撞击挡板
  * 参数：无
  * 返回值:无
***********************************************************************/
void hit_baffle_blue()
{
    while (1) {
        set_chassis_speed(30, 0, 0);
        if (HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_14) == 1 &&
            HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_15) == 0) {
            set_chassis_speed(15, 0, 10);
        }

        if (HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_14) == 0 &&
            HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_15) == 1) {
            set_chassis_speed(15, 0, -10);
        }
        if (HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_14) == 1 && HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_15) == 1)
            break;
    }
    set_chassis_speed(0, 0, 0);

    /* 向后退  直到平台边缘 */
    while (1) {
        set_chassis_speed(2, 45, 0);
        if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_12) == 1 && HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_14) == 0)
            break;
    }
    set_chassis_speed(0, 0, 0);
}

/**********************************************************************
  * 函数名：walk_to_workspace
  * 描述: 到圆盘机作业区
  * 参数：无
  * 返回值:无
***********************************************************************/
void walk_to_workspace_red()
{
    waittime = 128;
    while (waittime != 0) {
        set_chassis_speed(0, 40, 0);
    } //这个循环怎么出来的？
    set_chassis_speed(0, 0, 0);
    delay_ms(500);
}

/**********************************************************************
  * 函数名：walk_to_workspace
  * 描述: 到圆盘机作业区
  * 参数：无
  * 返回值:无
***********************************************************************/
void walk_to_workspace_blue()
{
    waittime = 150;
    while (waittime != 0) {
        set_chassis_speed(0, -30, 0);
    }
    set_chassis_speed(0, 0, 0);
    delay_ms(500);
}

/**********************************************************************
  * 函数名：go_home
  * 描述: 回家
  * 参数：无
  * 返回值:无
***********************************************************************/

#define front_left_IRsensor HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_10)  //前方左侧红外
#define front_right_IRsensor HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_15) //前方右侧红外

#define NO_OBJ 1 //未检测到障碍
#define IS_OBJ 0 //检测到障碍

void go_home_red()
{
    int front_sum = 0;
    set_track_status(&front_bar, false); //管循迹
    while (1) {
        set_chassis_speed(-30, 0, 0); //向后以30的速度行驶
        front_sum = front_bar.ttl_msg[3] + front_bar.ttl_msg[4] + front_bar.ttl_msg[5] +
                    front_bar.ttl_msg[6];
        if (front_sum >= 2)
            break;
    } //巡一条线
    set_chassis_speed(0, 0, 0);
    delay_ms(500);

    set_track_status(&front_bar, true); //循迹

    while (1) {
        set_chassis_speed(0, 30, 0); //向右行驶一段时间

        if (front_left_IRsensor == 0 || front_right_IRsensor == 0) {
            set_track_status(&front_bar, false);
            break;
        } //避障
    }
    set_chassis_speed(0, 0, 0);
    delay_ms(100);

    servogroup_InitInit();

    waittime = 243;
    while (waittime != 0) {
        set_chassis_speed(-55, 0, 0); //向左走
    }

    set_chassis_speed(0, 0, 0);
    delay_ms(500);

    waittime = 515; //205
    while (waittime != 0) {
        set_chassis_speed(0, 55, 0); //向前走
    }
    set_chassis_speed(0, 0, 0);
}

void go_home_blue()
{

    int front_sum_x = 0;
    set_track_status(&front_bar, false);
    while (1) {
        set_chassis_speed(-30, 0, 0);
        front_sum_x = front_bar.ttl_msg[3] + front_bar.ttl_msg[4] + front_bar.ttl_msg[5] +
                      front_bar.ttl_msg[6];
        if (front_sum_x >= 2)
            break;
    }
    set_chassis_speed(0, 0, 0);
    delay_ms(500);

    set_chassis_speed(0, 0, 60);
    delay_ms(2500);

    set_track_status(&front_bar, true);

    front_sum_x = 0;

    while (1) {
        set_chassis_speed(0, 30, 0);
        if (front_left_IRsensor == 0 || front_right_IRsensor == 0) {
            set_track_status(&front_bar, false);
            break;
        }
    }
    set_chassis_speed(0, 0, 0);
    delay_ms(100);

    servogroup_InitInit();

    waittime = 242;
    while (waittime != 0) {
        set_chassis_speed(55, 0, 0);
    }

    set_chassis_speed(0, 0, 0);
    delay_ms(500);

    waittime = 520;
    while (waittime != 0) {
        set_chassis_speed(0, 55, 0);
    }
    set_chassis_speed(0, 0, 0);
}

/**********************************************************************
  * 函数名：path_plan_red
  * 描述: 路径规划(红半场)
  * 参数：无
  * 返回值:无
***********************************************************************/
void path_plan_red()
{
    set_track_status(&front_bar, false); //按编码器行走，读取横线时不叠加循迹修正
    servogroup_Init();
    delay_ms(1000);
    span(0);

    move_by_encoder(Y_direct, 1050); //向y方向走1050，用编码器规定路程，只有比例控制

    int active_sensors = 0;

    while (1) {
        set_chassis_speed(0, 50, 0); //y方向以速度50前进
        active_sensors = front_bar.ttl_msg[1] + front_bar.ttl_msg[2] + front_bar.ttl_msg[3] +
                         front_bar.ttl_msg[4] + front_bar.ttl_msg[5] + front_bar.ttl_msg[6] +
                         front_bar.ttl_msg[7] + front_bar.ttl_msg[8];
        if (active_sensors >= 6)
            break;
    } //循迹板数到线，退出循环

    move_by_encoder(Y_direct, 1350); //数到线后向前走1350，用编码器规定路程，只有比例控制

    delay_ms(500);
    move_by_encoder(X_direct, 900); //y方向移动完向右走900，用编码器规定路程，只有比例控制

    hit_baffle_red();            //撞击挡板并移动到挡板最右端
    Catch_Steppedplatform_red(); //抓平台上的球

    move_by_encoder(X_direct, -1100); //向左移动1100，用编码器控制路程，只有比例控制
    delay_ms(500);
    move_by_encoder(Y_direct, 500); //向前走500，用编码器控制路程，只有比例控制，冲过了一条线

    int front_1 = 0;
    while (1) {
        set_chassis_speed(0, 70, 0);
        front_1 = front_bar.ttl_msg[1] + front_bar.ttl_msg[2] + front_bar.ttl_msg[3] +
                  front_bar.ttl_msg[4] + front_bar.ttl_msg[5] + front_bar.ttl_msg[6] +
                  front_bar.ttl_msg[7] + front_bar.ttl_msg[8];
        if (front_1 >= 6)
            break;
    } //数一条线
    set_chassis_speed(0, 0, 0);
    delay_ms(500);
    move_by_encoder(Y_direct, 100); //数到线仍然前进100，用编码器控制路程，只有比例控制
    delay_ms(500);
    move_by_encoder(X_direct, -600); //向左移动600，用编码器控制路程，只有比例控制
    set_chassis_speed(0, 0, 60);     //转向
    delay_ms(2500);

    hit_baffle_red(); //撞击挡板并移动到挡板最右端
    walk_to_workspace_red();
    final_Catch_disc_red(); //圆盘机抓取完毕

    move_by_encoder(X_direct, -200); //向左移动200
    delay_ms(500);

    waittime = 390;
    while (waittime != 0) {
        set_chassis_speed(0, 90, 0);
    } //以90的速度向前走一段时间

    hit_baffle_red(); //撞击仓库，并移到仓库最左边

    stack_transfer_red(); //倒垛
    hit_baffle_red();     //撞击仓库，并移到仓库最左边

    qrcode.message = 0;
    int cnt = 0;
    uint8_t last_qrcode = 0;
    uint8_t message = 0;
    set_chassis_speed(2, 50, 0); //向前以50速度移动一秒
    delay_ms(1000);
    set_chassis_speed(2, 12, 0); //向前以12速度移动
    while (1) {
        message = qrcode.message;
        if (message == 0x31 || message == 0x32 || message == 0x33) {
            if (message != last_qrcode) {
                last_qrcode = message;
                if (cnt == 0) {
                    putBallOrder[2] = message - 0x20;
                } else if (cnt == 1) {
                    putBallOrder[5] = message - 0x20;
                } else if (cnt == 2) {
                    putBallOrder[8] = message - 0x20;
                }
                cnt++;
            }
        }
        if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_12) == 1 &&
            HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_14) == 0) {
            if (cnt != 3) {
                //没找齐
                putBallOrder[2] = 0x13;
                putBallOrder[5] = 0x12;
                putBallOrder[8] = 0x11;
            }
            set_chassis_speed(0, 0, 0);
            break;
        }
    }

    hit_baffle_red();

    re_and_final_lay_red(); //将有IC数据的球放入仓库

    go_home_red();
}

/**********************************************************************
  * 函数名：path_plan_blue
  * 描述: 路径规划(蓝半场)
  * 参数：无
  * 返回值:无
***********************************************************************/
void path_plan_blue()
{
    set_track_status(&front_bar, false);
    servogroup_Init();
    delay_ms(2000);
    span(0);

    move_by_encoder(Y_direct, -1500);

    int active_sensors = 0;
    while (1) {
        set_chassis_speed(0, -50, 0);
        active_sensors = front_bar.ttl_msg[1] + front_bar.ttl_msg[2] + front_bar.ttl_msg[3] +
                         front_bar.ttl_msg[4] + front_bar.ttl_msg[5] + front_bar.ttl_msg[6] +
                         front_bar.ttl_msg[7] + front_bar.ttl_msg[8];
        if (active_sensors >= 6)
            break;
    }

    move_by_encoder(Y_direct, -800);

    delay_ms(500);
    move_by_encoder(X_direct, 900);

    hit_baffle_blue();
    Catch_Steppedplatform_blue();

    move_by_encoder(X_direct, -800);
    delay_ms(500);
    move_by_encoder(Y_direct, -900);

    int front_2 = 0;
    while (1) {
        set_chassis_speed(0, -70, 0);
        front_2 = front_bar.ttl_msg[1] + front_bar.ttl_msg[2] + front_bar.ttl_msg[3] +
                  front_bar.ttl_msg[4] + front_bar.ttl_msg[5] + front_bar.ttl_msg[6] +
                  front_bar.ttl_msg[7] + front_bar.ttl_msg[8];
        if (front_2 >= 6)
            break;
    }

    move_by_encoder(Y_direct, 100);

    move_by_encoder(X_direct, -700);

    set_chassis_speed(0, 0, 60);
    delay_ms(2500);

    hit_baffle_blue();
    walk_to_workspace_blue();
    final_Catch_disc_blue();

    move_by_encoder(X_direct, -200);
    delay_ms(500);

    waittime = 390;
    while (waittime != 0) {
        set_chassis_speed(0, -90, 0);
    }

    hit_baffle_red();
    stack_transfer_blue();
    hit_baffle_red();
    qrcode.message = 0;
    int cnt = 0;
    uint8_t last_qrcode = 0;
    uint8_t message = 0;
    set_chassis_speed(2, 50, 0);
    delay_ms(1000);
    set_chassis_speed(2, 12, 0);
    while (1) {
        message = qrcode.message;
        if (message == 0x31 || message == 0x32 || message == 0x33) {
            if (message != last_qrcode) {
                last_qrcode = message;
                if (cnt == 0) {
                    putBallOrder[2] = message - 0x20;
                } else if (cnt == 1) {
                    putBallOrder[5] = message - 0x20;
                } else if (cnt == 2) {
                    putBallOrder[8] = message - 0x20;
                }
                cnt++;
            }
        }
        if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_12) == 1 &&
            HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_14) == 0) {
            if (cnt != 3) {
                //没找齐
                putBallOrder[2] = 0x13;
                putBallOrder[5] = 0x12;
                putBallOrder[8] = 0x11;
            }
            set_chassis_speed(0, 0, 0);
            break;
        }
    }

    hit_baffle_red();

    re_and_final_lay_blue();
    hit_baffle_red();
    walk_to_warehouse_column4_red();

    go_home_blue();
}
