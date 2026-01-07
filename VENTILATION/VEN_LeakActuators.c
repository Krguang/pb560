/******************************************************************************/
/*                                                                            */
/* 项目编号 :  RB0505                                                         */
/*                                                                            */
/*----------------------------------------------------------------------------*/
/*                                                                            */
/* 文件名 : VEN_LeakActuators.c                                               */
/*                                                                            */
/*----------------------------------------------------------------------------*/

/*----------------------------------------------------------------------------*/


/******************************************************************************/
/*%C 功能描述 : 泄漏模式下执行器管理（鼓风机、氧气阀等控制逻辑）                */
/*%C             处理不同通气模式（CPAP、其他模式）下的执行器控制，包括鼓风机    */
/*%C             制动控制、压力调节及氧气阀调节逻辑                            */
/*%I 输入参数 : 无                                                           */
/*%IO 输入输出 : 无                                                          */
/*%O 输出参数 : 无                                                           */
/******************************************************************************/
/******************************************************************************/
/*                                包含文件                                    */
/******************************************************************************/
#ifndef _TASKING         
// 非Tasking编译器环境下的硬件寄存器定义
#include "LH_ST10F276.h" 
#include <intrins.h>     
#else                    
// Tasking编译器环境下的硬件寄存器定义
#include "regf276e.h"    
#endif                   	
#include "typedef.h"              // 自定义数据类型头文件
#include "enum.h"                 // 枚举类型头文件
#include "Structure.h"            // 数据结构定义头文件
#include "Timer_Data.h"           // 定时器数据头文件
#include "io_declare.h"           // 输入输出声明头文件
#include "define.h"               // 宏定义头文件
#include "Ventilation_Constants.h"// 通风常数定义头文件
#include "DB_Control.h"           // 控制数据库头文件
#include "DB_Config.h"            // 配置数据库头文件
#include "DB_Compute.h"           // 计算数据库头文件
#include "DB_Current.h"           // 当前参数数据库头文件
#include "DB_AlarmStatus.h"       // 警报状态数据库头文件
#include "Ventilation_Datas.h"    // 通风数据结构头文件
#include "VEN_Actuators.h"        // 执行器控制头文件

/******************************************************************************/
/*                            函数主体                                         */
/******************************************************************************/
void VEN_LeakActuators(void)
{
    // 静态变量：记录前一个控制器阶段（用于阶段切换时的初始化）
    static e_VEN_Controller_Phase PreviousControllerPhase = 0;

    // 从数据库读取患者压力测量值（转换为有符号短整型）
    SWORD16 MeasurePatientPressure = (SWORD16)DB_ComputeRead(MEASURE_PATIENT_PRESSURE_S16);
    // 读取呼气时间计数器值（用于制动时间判断）
    UWORD16 VenTeCount = TIM_ReadCounterValue(VEN_TE_COUNT);
    // 从数据库读取调整后的PEEP值（呼气末正压）
    UWORD16 AdjustPeep = DB_CurrentRead(ADJUST_PEEP_U16);
    // 获取当前通气模式（枚举类型）
    e_MODE_TYPES CurrentMode = DB_ControlRead(CURRENT_MODE_U16);
    // 从数据库读取计算后的吸气压力设定点（Pi）
    UWORD16 ComputedPiSetPoint = DB_ComputeRead(COMPUTED_PI_SET_POINT_U16);

    // 声明比例系数和积分系数（用于压力控制计算）
    SWORD32 Kp_Insp = 0;
    SWORD32 Ki_Insp = 0;
    // 静态变量：记录制动结束时间点（用于斜坡上升计算）
    static UWORD16 TimeForRiseKpEndBrake = 0;

#ifdef CONFIG_REGUL_O2
    // 氧气调节校正变量（吸气/呼气阶段校正因子）
    SWORD32 ConsQO2CorrectionInspi = 125;  // 吸气阶段校正因子（125%）
    SWORD32 ConsQO2CorrectionExhal = 75;   // 呼气阶段校正因子（75%）
    SWORD32 ConsQO2 = 0;                   // 氧气目标值
#endif

    // 关闭阀门（防止泄漏模式下阀门堵塞）
    VALVE_CMD = cVALVE_CMD_OFF;

    // --------------------------- CPAP模式处理 ---------------------------
    if (CurrentMode == CPAP)
    {
        // 患者压力偏离PEEP超过±20单位时（需要强控制）
        if ((MeasurePatientPressure > AdjustPeep + 20) || (MeasurePatientPressure < AdjustPeep - 20))
        {
            // 调用鼓风机控制函数（高比例系数，目标为PEEP，压力控制模式）
            ACT_BlowerCmd(cVEN_KP_PPC_HIGH, cVEN_KI_PPC, AdjustPeep, CONTROL_PRESSURE);
        }
        else
        {
            // 调用鼓风机控制函数（低比例系数，目标为PEEP，压力控制模式）
            ACT_BlowerCmd(cVEN_KP_PPC_LOW, cVEN_KI_PPC, AdjustPeep, CONTROL_PRESSURE);
        }

#ifdef CONFIG_REGUL_O2
        // 允许氧气调节时
        if (VEN_AuthorizationRegulO2 == TRUE)
        {
            // 计算氧气目标值
            ConsQO2 = CMP_O2Consigne();
            // 呼气阶段校正（乘以75%）
            ConsQO2 = (ConsQO2 * ConsQO2CorrectionExhal) / 100;
            // 调用氧气阀控制函数（比例积分系数，目标值）
            ACT_O2ValveCmd(cVEN_KPV_VALVE_O2_INSP, cVEN_KIV_VALVE_O2_INSP, ConsQO2);
        }
        else
        {
            // 关闭氧气阀
            VANNE_O2_CMD = cVALVEO2_CMD_OFF;
        }
#endif
    }
    // --------------------------- 非CPAP模式处理（其他通气模式） ---------------------------
    else
    {
        switch (VEN_Controller_Phase)
        {
            // --------------------------- 呼气下降阶段（泄漏模式） ---------------------------
            case VEN_EXH_FALL:
                // 阶段切换时的初始化（首次进入或阶段变化）
                if (VEN_Controller_Phase != PreviousControllerPhase)
                {
                    // 计算积分初始值（基于PEEP和固定因子）
                    VEN_IntegralBlower = cVEN_INTEGRAL_EXH_FACTOR * AdjustPeep;
                    // 积分值下限保护（不低于1800）
                    if (VEN_IntegralBlower < 1800)
                    {
                        VEN_IntegralBlower = 1800;
                    }
                }

                // 患者压力高于PEEP+20且制动时间未超时（700ms）
                if ((MeasurePatientPressure > AdjustPeep + 20) && (VenTeCount <= cTIME_END_BRAKE))
                {
                    // 关闭鼓风机，启用制动功率
                    BLOWER_CMD = cBLOWER_CMD_OFF;
                    ACT_BrakePower(cPOWER);
                    // 记录当前时间作为制动结束时间点
                    TimeForRiseKpEndBrake = VenTeCount;
                }
                else
                {
                    // 关闭制动功率
                    ACT_BrakePower(0);
                    // 计算比例系数（基于时间斜坡函数）
                    Kp_Insp = VEN_RiseCompute((SWORD32)VenTeCount,
                                              TimeForRiseKpEndBrake,
                                              cVEN_KPB_LEAK_EXH_PLATEAU_START,
                                              cVEN_LEAK_EXH_PLATEAU_RAMP_KP_TIME,
                                              cVEN_KPB_LEAK_EXH_PLATEAU_END);
                    // 调用鼓风机控制函数（压力控制模式，目标为PEEP）
                    ACT_BlowerCmd(Kp_Insp, cVEN_KIB_LEAK_EXH_PLATEAU, AdjustPeep, CONTROL_PRESSURE);
                }

#ifdef CONFIG_REGUL_O2
                // 氧气调节逻辑（同CPAP模式，呼气阶段校正）
                if (VEN_AuthorizationRegulO2 == TRUE)
                {
                    ConsQO2 = CMP_O2Consigne();
                    ConsQO2 = (ConsQO2 * ConsQO2CorrectionExhal) / 100;
                    ACT_O2ValveCmd(cVEN_KPV_VALVE_O2_INSP, cVEN_KIV_VALVE_O2_INSP, ConsQO2);
                }
                else
                {
                    VANNE_O2_CMD = cVALVEO2_CMD_OFF;
                }
#endif
                break;

            // --------------------------- 呼气平台阶段（泄漏模式） ---------------------------
            case VEN_EXH_PLAT:
                // 逻辑与呼气下降阶段相同（制动控制和比例系数计算）
                if ((MeasurePatientPressure > AdjustPeep + 20) && (VenTeCount <= cTIME_END_BRAKE))
                {
                    BLOWER_CMD = cBLOWER_CMD_OFF;
                    ACT_BrakePower(cPOWER);
                    TimeForRiseKpEndBrake = VenTeCount;
                }
                else
                {
                    ACT_BrakePower(0);
                    Kp_Insp = VEN_RiseCompute((SWORD32)VenTeCount,
                                              TimeForRiseKpEndBrake,
                                              cVEN_KPB_LEAK_EXH_PLATEAU_START,
                                              cVEN_LEAK_EXH_PLATEAU_RAMP_KP_TIME,
                                              cVEN_KPB_LEAK_EXH_PLATEAU_END);
                    ACT_BlowerCmd(Kp_Insp, cVEN_KIB_LEAK_EXH_PLATEAU, AdjustPeep, CONTROL_PRESSURE);
                }

#ifdef CONFIG_REGUL_O2
                // 氧气调节逻辑同上
                if (VEN_AuthorizationRegulO2 == TRUE)
                {
                    ConsQO2 = CMP_O2Consigne();
                    ConsQO2 = (ConsQO2 * ConsQO2CorrectionExhal) / 100;
                    ACT_O2ValveCmd(cVEN_KPV_VALVE_O2_INSP, cVEN_KIV_VALVE_O2_INSP, ConsQO2);
                }
                else
                {
                    VANNE_O2_CMD = cVALVEO2_CMD_OFF;
                }
#endif
                break;

            // --------------------------- 吸气上升阶段（泄漏模式） ---------------------------
            case VEN_INSP_RISE:
                // 计算积分系数（基于Pi与Peep的差值，使用斜坡函数）
                Ki_Insp = VEN_RiseCompute((SWORD32)(ComputedPiSetPoint - AdjustPeep),
                                          cVEN_DELTA_KI_MIN_LEAK_INSP,
                                          cVEN_KIB_MAX_LEAK_INSP,
                                          cVEN_DELTA_KI_MAX_LEAK_INSP,
                                          cVEN_KIB_MIN_LEAK_INSP);
                // 计算比例系数（基于Pi与Peep的差值，使用斜坡函数）
                Kp_Insp = VEN_RiseCompute((SWORD32)(ComputedPiSetPoint - AdjustPeep),
                                          cVEN_DELTA_KP_MIN_LEAK_INSP,
                                          cVEN_KPB_MIN_LEAK_INSP,
                                          cVEN_DELTA_KP_MAX_LEAK_INSP,
                                          cVEN_KPB_MAX_LEAK_INSP);
                // 上升阶段参数调整（增加比例/积分系数，防止压力超调）
                Kp_Insp += (Kp_Insp * VEN_PerCentRisePI) / 100;
                Ki_Insp += (Ki_Insp * VEN_PerCentRisePI) / 100;
                // 调用鼓风机控制函数（目标为上升阶段的Pi设定点）
                ACT_BlowerCmd(Kp_Insp, Ki_Insp, VEN_Rise_Pi_Set_Point, CONTROL_PRESSURE);

#ifdef CONFIG_REGUL_O2
                // 氧气调节逻辑（吸气阶段校正，乘以125%）
                if (VEN_AuthorizationRegulO2 == TRUE)
                {
                    ConsQO2 = CMP_O2Consigne();
                    ConsQO2 = (ConsQO2 * ConsQO2CorrectionInspi) / 100;
                    ACT_O2ValveCmd(cVEN_KPV_VALVE_O2_INSP, cVEN_KIV_VALVE_O2_INSP, ConsQO2);
                }
                else
                {
                    VANNE_O2_CMD = cVALVEO2_CMD_OFF;
                }
#endif
                break;

            // --------------------------- 吸气平台阶段（泄漏模式） ---------------------------
            case VEN_INSP_PLAT:
                // 计算积分系数（逻辑同上升阶段，基于Pi与Peep差值）
                Ki_Insp = VEN_RiseCompute((SWORD32)(ComputedPiSetPoint - AdjustPeep),
                                          cVEN_DELTA_KI_MIN_LEAK_INSP,
                                          cVEN_KIB_MAX_LEAK_INSP,
                                          cVEN_DELTA_KI_MAX_LEAK_INSP,
                                          cVEN_KIB_MIN_LEAK_INSP);
                // 计算比例系数（逻辑同上升阶段）
                Kp_Insp = VEN_RiseCompute((SWORD32)(ComputedPiSetPoint - AdjustPeep),
                                          cVEN_DELTA_KP_MIN_LEAK_INSP,
                                          cVEN_KPB_MIN_LEAK_INSP,
                                          cVEN_DELTA_KP_MAX_LEAK_INSP,
                                          cVEN_KPB_MAX_LEAK_INSP);
                // 调用鼓风机控制函数（目标为计算出的Pi设定点）
                ACT_BlowerCmd(Kp_Insp, Ki_Insp, ComputedPiSetPoint, CONTROL_PRESSURE);

#ifdef CONFIG_REGUL_O2
                // 氧气调节逻辑（吸气阶段校正）
                if (VEN_AuthorizationRegulO2 == TRUE)
                {
                    ConsQO2 = CMP_O2Consigne();
                    ConsQO2 = (ConsQO2 * ConsQO2CorrectionInspi) / 100;
                    ACT_O2ValveCmd(cVEN_KPV_VALVE_O2_INSP, cVEN_KIV_VALVE_O2_INSP, ConsQO2);
                }
                else
                {
                    VANNE_O2_CMD = cVALVEO2_CMD_OFF;
                }
#endif
                break;
        }
    }
    // 记录当前控制器阶段（用于下次阶段切换判断）
    PreviousControllerPhase = VEN_Controller_Phase;
}