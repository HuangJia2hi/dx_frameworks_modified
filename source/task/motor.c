#include "motor_DM.h"
#include "stm32h7xx_hal_def.h"
void motor_task(void *argument)
{
    UNUSED(argument);
    // 定义一个 DM_motor_t 类型的 motor 结构体
    DM_motor_t *DM_motor = pvPortMalloc(sizeof(DM_motor_t));

    // 设置 CAN 配置的 ID
    DM_motor->can_cfg.id = 0x003;

    // 设置电机消息的 CAN ID
    DM_motor->motor_msg.can_msg.id = 0x13;

    // 设置 CAN 端口
    DM_motor->can_cfg.port = CAN1_PORT;

    // 设置电机参数
    DM_motor->tmp.PMAX = 12.5;
    DM_motor->tmp.VMAX = 3;
    DM_motor->tmp.TMAX = 1;


    // 初始化电机
    Motor_DM_Init(DM_motor);

    // 启用电机
    Motor_DM_Enable(DM_motor);
    
    float angle = 0;
    float tor = 0;

    // 无限循环
    while (true)
    {
        // 刷新电机状态
        Motor_DM_Refresh(DM_motor);

        // 获取电机角度
        angle = DM_motor->motor_msg.motor_angle;
        tor = DM_motor->motor_msg.torque_current;

        // 控制电机的位置和速度
        MIT_CtrlMotorDM(DM_motor, 8, 1, 1.0f, 1.0f, 0.0f);
    }
}