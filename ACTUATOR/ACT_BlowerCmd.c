/******************************************************************************/
/*                                                                            */
/* 项目编号 :  RB0505                                                         */
/*                                                                            */
/*----------------------------------------------------------------------------*/
/*                                                                            */
/* 文件名 : ACT_BlowerCmd.c                                                    */
/*                                                                            */
/*----------------------------------------------------------------------------*/

/*----------------------------------------------------------------------------*/


/******************************************************************************/
/*%C 功能描述 : 鼓风机控制命令（基于速度、压力或流量调节）                      */
/*             根据不同的控制类型（速度、压力、流量）计算鼓风机的控制命令           */
/* 输入参数 : Ki - 积分系数                                                   */
/*            Kp - 比例系数                                                   */
/*            Consigne - 目标值（速度、压力或流量）                             */
/*            TypeRegul - 控制类型（速度、压力、流量等）                         */
/******************************************************************************/
/*%I 输入参数 : Kp     - 比例系数                                              */
/*%I 输入参数 : Ki     - 积分系数                                              */
/*%I 输入参数 : Consigne - 目标值                                              */
/*%I 输入参数 : TypeRegul - 控制类型                                            */
/*%IO 输入输出参数 : 无                                                       */
/*%O 输出参数 : 无                                                           */
/******************************************************************************/

/******************************************************************************/
/*                                包含文件                                    */
/******************************************************************************/
#include "io_declare.h"           // 输入输出声明头文件
#include "typedef.h"              // 自定义数据类型头文件
#include "enum.h"                 // 枚举类型头文件
#include "DB_Control.h"           // 控制数据库头文件
#include "DB_Compute.h"           // 计算数据库头文件
#include "DB_AlarmStatus.h"       // 警报状态数据库头文件
#include "ACT_BlowerCmd.h"        // 鼓风机控制命令头文件
#include "Ventilation_Constants.h"// 通风常数定义头文件
#define DECLARATION_VENTILATION_DATAS
#include "Ventilation_Datas.h"    // 通风数据结构头文件
/******************************************************************************/
/*                            函数主体                                         */
/******************************************************************************/
void ACT_BlowerCmd(SWORD32 Kp,          // 比例系数
                   SWORD32 Ki,          // 积分系数
                   UWORD16 Consigne,    // 目标值（速度、压力、流量等）
                   e_VEN_ControllerType TypeRegul)  // 控制类型枚举
{
    // 从数据库读取状态和测量值
    UWORD16 VentilAuthorization = DB_ControlRead(VENTIL_AUTHORIZATION_U16);
    // 通气授权状态（是否允许鼓风机运行）
    
    UWORD16 Alarm_Turbine_overheat = DB_AlarmStatusRead(ALARM_TURBINE_OVERHEAT_U16);
    // 涡轮过热警报状态（检测到过热时触发）
    
    UWORD16 MeasureSpeedBlower = DB_ComputeRead(MEASURE_SPEED_BLOWER_U16);
    // 鼓风机实际转速测量值
    
    SWORD16 FilterInternalPressure = (SWORD16)DB_ComputeRead(FILTER_INTERNAL_PRESSURE_S16);
    // 过滤器内部压力测量值（转换为有符号短整型）
    
    SWORD16 MeasurePatientPressure = (SWORD16)DB_ComputeRead(MEASURE_PATIENT_PRESSURE_S16);
    // 患者压力测量值（转换为有符号短整型）
    
    SWORD16 MeasureQinsp = (SWORD16)DB_ComputeRead(MEASURE_QINSP_S16);
    // 吸气流量测量值（转换为有符号短整型）
    
    SWORD16 MeasureValvePressure = (SWORD16)DB_ComputeRead(MEASURE_VALVE_PRESSURE_S16);
    // 阀门压力测量值（转换为有符号短整型）
    
    SWORD16 MeasureQexh = (SWORD16)DB_ComputeRead(MEASURE_QEXH_S16);
    // 呼气流量测量值（转换为有符号短整型）
    
    UWORD16 High_Pressure_Exhalation_Detected = DB_ControlRead(HIGH_PRESSURE_EXHALATION_DETECTED_U16);
    // 呼气高压检测状态（检测到呼气时高压时触发）
    
    SWORD32 BlowerCommand = 0;       // 鼓风机控制命令（初始化为0）
    SWORD32 Prop = 0;                // 比例项计算结果
    SWORD32 Error = 0;               // 目标值与测量值的误差


    /* 根据控制类型计算误差 */
    // 控制类型为速度控制
    if (TypeRegul == CONTROL_SPEED)
    {
        // 速度控制的差值计算：目标速度 - 实际转速
        Error = (SWORD32)Consigne - (SWORD32)MeasureSpeedBlower;
    }
    // 控制类型为压力控制
    else if (TypeRegul == CONTROL_PRESSURE)
    {
        // 压力控制的差值计算：目标压力 - 患者压力
        Error = (SWORD32)Consigne - (SWORD32)MeasurePatientPressure;
    }
    // 控制类型为阀门压力控制
    else if (TypeRegul == CONTROL_PRESSURE_VALVE)
    {
        // 阀门压力控制的差值计算：目标阀门压力 - 实际阀门压力
        Error = (SWORD32)Consigne - (SWORD32)MeasureValvePressure;
    }
    // 控制类型为流量控制（吸气流量）
    else if (TypeRegul == CONTROL_FLOW)
    {
        // 流量控制的差值计算：目标流量 - 吸气流量
        Error = (SWORD32)Consigne - (SWORD32)MeasureQinsp;
    }
    // 控制类型为呼气流量控制
    else if (TypeRegul == CONTROL_FLOW_EXH)
    {
        // 呼气流量控制的差值计算：目标呼气流量 - 实际呼气流量
        Error = (SWORD32)Consigne - (SWORD32)MeasureQexh;
    }
    // 控制类型为维护模式压力控制
    else if (TypeRegul == CONTROL_PRESSURE_MAINT)
    {
        // 维护模式压力控制的差值计算：目标压力 - 过滤器内部压力
        Error = (SWORD32)Consigne - (SWORD32)FilterInternalPressure;
    }

    // 比例项计算：Kp * 误差 / 1000（降低比例系数敏感度）
    Prop = (Kp * Error) / 1000;
    // 积分项累加：Ki * 误差 / 1000（降低积分系数敏感度）
    VEN_IntegralBlower = VEN_IntegralBlower + (Ki * Error) / 1000;
    // 积分项饱和处理：确保积分值在有效范围内 [cVEN_INTEGRAL_MIN, cVEN_INTEGRAL_MAX]
    VEN_IntegralBlower = saturation(VEN_IntegralBlower, cVEN_INTEGRAL_MIN, cVEN_INTEGRAL_MAX);

    // 总控制命令计算：(比例项 + 积分项) / 10（进一步调整比例）
    BlowerCommand = (Prop + VEN_IntegralBlower) / 10;

    /* 通气模式下的特殊处理 */
    // 当通气授权有效、患者压力≤1cmH2O（10单位）、控制命令超过阈值且非流量控制时
    if ((VentilAuthorization == TRUE) 
        && (MeasurePatientPressure <= 10) 
        && (BlowerCommand >= cVEN_INTEGRAL_MAX/10 - 2600) 
        && (TypeRegul != CONTROL_FLOW))
    {
        // 将鼓风机命令调整为固定值（约3000rpm）
        BlowerCommand = cVEN_INTEGRAL_MAX/10 - 2600;
    }

    // 鼓风机命令限制：确保在 [0, cVEN_INTEGRAL_MAX/10] 范围内（速度限制）
    BlowerCommand = saturation(BlowerCommand, 0, cVEN_INTEGRAL_MAX / 10);
    // 反向计算命令值（具体逻辑与硬件控制相关）
    BlowerCommand = cVEN_INTEGRAL_MAX / 10 - BlowerCommand;


    /* 故障处理：停止鼓风机 */
    // 检测到呼气高压或涡轮过热时
    if ((High_Pressure_Exhalation_Detected == TRUE) 
        || (Alarm_Turbine_overheat >= ALARM_TRUE))
    {
        // 重置目标值为0（强制停止）
        Consigne = 0;
    }

    // 当目标值为0时（完全停止设置）
    if (Consigne == 0)
    {
        // 设置鼓风机命令为关闭状态
        BlowerCommand = cBLOWER_CMD_OFF;
        // 重置积分项（避免重启时的累积误差）
        VEN_IntegralBlower = 0;
    }

    /* 保护机制：制动命令 */
    // 如果鼓风机命令不是关闭状态
    if (BlowerCommand != cBLOWER_CMD_OFF)
    {
        // 关闭制动功率（允许鼓风机运行）
        ACT_BrakePower(0);
    }
    // 将计算后的鼓风机命令写入数据库
    DB_ComputeWrite(BLOWER_COMMAND_U16, (UWORD16)BlowerCommand);
    // 更新全局变量（供其他模块使用）
    BLOWER_CMD = (UWORD16)BlowerCommand;
}