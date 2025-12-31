#include "motor_DM.h"
#include "cmsis_os2.h"
#include "stm32h7xx_hal_def.h"

void MITCtrl(void *arguments)
{
    UNUSED(arguments);
    DM_motor_t *DM_motor = pvPortMalloc(sizeof(DM_motor_t));

    DM_motor->can_cfg.id = 0x01;
    DM_motor->motor_msg.can_msg.id = 0x11;
    DM_motor->can_cfg.port = CAN1_PORT;

    DM_motor->tmp.PMAX = 12.5;
    DM_motor->tmp.VMAX = 3;
    DM_motor->tmp.TMAX = 100;

    Motor_DM_Init(DM_motor);
    Motor_DM_Enable(DM_motor);


    while (1)
    {
        // 刷新电机状态
        Motor_DM_Refresh(DM_motor);

        MIT_CtrlMotorDM(DM_motor, 8, 0, 1,0, 0);
        osDelay(20);
    }
}
