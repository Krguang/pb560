/******************************************************************************/
/*                                                                            */
/* 项目编号  :  RB0505                                                      */
/*                                                                            */
/*----------------------------------------------------------------------------*/
/*                                                                            */
/* 文件名  : VEN_Cycles.c                												*/
/*                                                                            */
/*----------------------------------------------------------------------------*/

/*----------------------------------------------------------------------------*/


/******************************************************************************/
/*%C                     功能描述 :                            */
/*%C                 通气周期管理             					*/
/*                                                                            */
/******************************************************************************/
/*%I 输入参数 :  无                                   					*/
/*%IO 输入/输出 :    无	                                                */
/*%O 输出参数 : 无					  												*/
/******************************************************************************/
// 声明周期数据
#define DECLARATION_CYCLES_DATAS

/******************************************************************************/
/*                                包含文件		                           */
/******************************************************************************/

#include "typedef.h"
#include "enum.h"
#include "io_declare.h"
#include "Structure.h"
#include "DB_Control.h"
#include "DB_Current.h"
#include "DB_Compute.h"
#include "DB_Config.h"
#include "Timer_Data.h"
#include "Ventilation_Constants.h"
#include "Ventilation_Datas.h"
#include "Ventilation_Cycles_Datas.h"
#include "VEN_Cycles.h"
#include "Ventilation_Compute_data.h"

/******************************************************************************/
/*                            函数主体                                   */
/******************************************************************************/
// 该函数用于进行通气周期管理
void VEN_Cycles(void)
{
    // 从控制数据库中读取当前通气模式
    e_MODE_TYPES CurrentMode = DB_ControlRead(CURRENT_MODE_U16);  
    // 从控制数据库中读取模式更改标志
    UWORD16 ChangeMode = DB_ControlRead(CHANGE_MODE_U16);
    // 从控制数据库中读取通气授权标志
    UWORD16 VentilAuthorization = DB_ControlRead(VENTIL_AUTHORIZATION_U16);
    // 从当前数据库中读取调整后的呼吸暂停时间
    UWORD16 AdjustApnea = DB_CurrentRead(ADJUST_APNEA_U16);
    // 从计算数据库中读取测量的鼓风机速度
    SWORD16 MeasureSpeedBlower = (SWORD16)DB_ComputeRead(MEASURE_SPEED_BLOWER_U16);
    // 从控制数据库中读取阀门检测进行标志
    UWORD16 ValveDetectInProgress =	DB_ControlRead(VALVE_DETECT_IN_PROGRESS_U16);
    // 从当前数据库中读取吸气压力设定点
    UWORD16 PiSetPoint = DB_CurrentRead(PI_SET_POINT_U16);
    // 初始化吸气检测类型为受控吸气
    e_InspDetectType InspirationDetectionType = CONTROLLED;
    // 初始化延迟时间为0
    UWORD16 Delay = 0;

    /*****************************************************************************/
    /*%C               当通气处于待机模式时 :                */
    /*%C                  通气授权标志为假                           */
    /*****************************************************************************/
    // 如果通气未被授权
    if (VentilAuthorization == FALSE)
    {
        // 启动将调整数据复制到当前数据库的操作
        DB_CopyMngt();

        // 将计算得到的吸气压力设定点写入计算数据库
        DB_ComputeWrite(COMPUTED_PI_SET_POINT_U16,PiSetPoint);
        // 初始化设定点互斥锁为未锁定状态
        CMP_SetPoint_Mutex = FALSE;
        // 初始化上升步长互斥锁为未锁定状态
        CMP_UpStep_Mutex = FALSE;
        // 初始化下降步长互斥锁为未锁定状态
        CMP_DownStep_Mutex = FALSE;
        // 初始化目标潮气量对应的吸气压力为0
        CMP_TargetVT_Pi = 0;

        // 初始化通气模式激活状态变量和标志
        CYC_ActiveModeState.VolPres = ACTIVATED;
        CYC_ActiveModeState.Psvt = ACTIVATED;
        CYC_ActiveModeState.Psv = ACTIVATED;
        CYC_ActiveModeState.Vsimv = ACTIVATED;
        CYC_ActiveModeState.Psimv = ACTIVATED;
        CYC_ActiveModeState.Cpap = ACTIVATED;
        // 标记吸气时间未过期
        CYC_TiExpired = FALSE;
        // 标记呼气时间未过期
        CYC_TeExpired = FALSE;

        // 将吸气类型设置为无吸气
        InspirationDetectionType = NO_INSP;	
        // 将通气状态写入控制数据库，设置为通气禁用
        DB_ControlWrite(VENTIL_STATE_U16, VEN_VENTIL_DISABLE);
        // 初始化首次吸气激活标志为假
        CYC_FirstInspirationActive = FALSE;		  

        // 标记当通气停止时重置视线计数器
        RazSightCpt = TRUE;

        // 如果正在进行模式更改，并且数据库复制已完成，则发起通气请求
        if(ChangeMode == TRUE)
        {
            // 启动鼓风机速度测试定时器
            TIM_StartDecounter (SEC_SPEED_BLOW_TIM, TIME_SPEED_BLOW);
            // 写入通气请求标志到配置数据库
            DB_ConfigWrite(VENTIL_REQ_U16,TRUE);
            // 重置模式更改标志
            DB_ControlWrite(CHANGE_MODE_U16, FALSE);
            // 标记同步重置警报
            VEN_Synchro_Reset_Alarms = TRUE;	  
        }
    }

    /*****************************************************************************/
    /*%C                   如果通气正在进行...                           */
    /*****************************************************************************/
    else
    {
        /*****************************************************************************/
        /*%C                           超时管理 :                         */
        /*%C  如果在呼气阶段请求了模式更改，并且呼气延迟超时：*/
        /*%C  - 在容量和压力模式下为呼吸暂停时间 + 1秒*/
        /*%C  - 在持续气道正压通气（CPAP）和压力支持通气（PSVT）模式下为3秒*/
        /*%C  - 在容量同步间歇指令通气（VSIMV）和压力同步间歇指令通气（PSIMV）模式下为0秒（2秒的初始化在CYC_Vsimv_CyclesMngt中处理）*/
        /*****************************************************************************/
        if ( (ChangeMode == TRUE) 
          && ((CYC_TiExpired == TRUE)
          || (CurrentMode == CPAP)) )
        {
            // 标记同步重置警报
            VEN_Synchro_Reset_Alarms = TRUE;	
            // 停止通气
            DB_ConfigWrite(VENTIL_REQ_U16,FALSE);
            // 禁用通气授权
            DB_ControlWrite(VENTIL_AUTHORIZATION_U16,FALSE);
            // 锁定氧气阀门互斥锁
            VEN_MutexVanneO2 = TRUE;

            // 将调节阶段设置为吸气阶段，因此呼气时间过期标记为假，吸气时间过期标记为假
            CYC_TeExpired = FALSE;
            CYC_TiExpired = FALSE;

            // 初始化通气模式激活状态变量和标志
            CYC_ActiveModeState.VolPres = ACTIVATED;
            CYC_ActiveModeState.Psvt = ACTIVATED;
            CYC_ActiveModeState.Psv = ACTIVATED;
            CYC_ActiveModeState.Cpap = ACTIVATED;
            CYC_ActiveModeState.Vsimv = ACTIVATED;
            CYC_ActiveModeState.Psimv = ACTIVATED;
            // 初始化首次吸气激活标志为假
            CYC_FirstInspirationActive = FALSE;
        }

        /*****************************************************************************/
        /*%C	根据当前模式调用状态机 :       */
        /*****************************************************************************/
        switch (CurrentMode)
        {
#ifdef CONFIG_VOL_MODE
            // 如果当前模式是容量控制通气（VOL）
            case VOL :
                // 调用容量/压力通气周期管理函数，并获取吸气检测类型
                InspirationDetectionType = CYC_Pres_Vol_CyclesMngt();
                // 设置控制器类型为流量控制
                VEN_ControllerType = CONTROL_FLOW;
                // 将控制器类型写入控制数据库
                DB_ControlWrite(CONTROLER_TYPE_U16,VEN_ControllerType);
                break;
#endif
            // 如果当前模式是压力控制通气（PRES）
            case PRES :
                // 调用容量/压力通气周期管理函数，并获取吸气检测类型
                InspirationDetectionType = CYC_Pres_Vol_CyclesMngt();
                // 设置控制器类型为压力控制
                VEN_ControllerType = CONTROL_PRESSURE;
                // 将控制器类型写入控制数据库
                DB_ControlWrite(CONTROLER_TYPE_U16,VEN_ControllerType);
                break;

            // 如果当前模式是压力支持通气（PSVT）
            case PSVT :    
                // 调用压力支持通气周期管理函数，并获取吸气检测类型
                InspirationDetectionType = CYC_Psvt_CyclesMngt();
                // 设置控制器类型为压力控制
                VEN_ControllerType = CONTROL_PRESSURE;
                // 将控制器类型写入控制数据库
                DB_ControlWrite(CONTROLER_TYPE_U16,VEN_ControllerType);
                break;
#ifdef CONFIG_SIMV_MODE
            // 如果当前模式是容量同步间歇指令通气（VSIMV）
            case VSIMV :  
                // 调用容量同步间歇指令通气周期管理函数，并获取吸气检测类型
                InspirationDetectionType = CYC_Vsimv_CyclesMngt();
                // 如果SIMV周期是压力支持通气（PSV）周期
                if(VEN_SIMVCycle == PSV_Cycle)
                {
                    // 设置控制器类型为压力控制
                    VEN_ControllerType = CONTROL_PRESSURE;
                    // 将控制器类型写入控制数据库
                    DB_ControlWrite(CONTROLER_TYPE_U16,VEN_ControllerType);
                }
                // 否则
                else
                {
                    // 设置控制器类型为流量控制
                    VEN_ControllerType = CONTROL_FLOW;
                    // 将控制器类型写入控制数据库
                    DB_ControlWrite(CONTROLER_TYPE_U16,VEN_ControllerType);
                }
                break;

            // 如果当前模式是压力同步间歇指令通气（PSIMV）
            case PSIMV :      
                // 调用压力同步间歇指令通气周期管理函数，并获取吸气检测类型
                InspirationDetectionType = CYC_Psimv_CyclesMngt();
                // 设置控制器类型为压力控制
                VEN_ControllerType = CONTROL_PRESSURE;
                // 将控制器类型写入控制数据库
                DB_ControlWrite(CONTROLER_TYPE_U16,VEN_ControllerType);
                break;
#endif

            // 如果当前模式是持续气道正压通气（CPAP）
            case CPAP :
                // 调用持续气道正压通气周期管理函数，并获取吸气检测类型
                InspirationDetectionType = CYC_CpapCyclesMngt();
                // 设置控制器类型为压力控制
                VEN_ControllerType = CONTROL_PRESSURE;
                // 将控制器类型写入控制数据库
                DB_ControlWrite(CONTROLER_TYPE_U16,VEN_ControllerType);
                break;

            default:
                // 将吸气类型设置为无吸气
                InspirationDetectionType = NO_INSP;
                break;
        }

        /*****************************************************************************/
        /*             生成呼吸和控制器阶段           */ 
        /*****************************************************************************/
        /* 如果吸气阶段已结束，那么 */
        /* 将正确的状态写入控制数据库：VEN_EXHALATION（呼气状态） */
        /* 调用 "CYC_Exh_Controller_Phase" 函数 */
        if (CYC_TiExpired == TRUE)
        {
            // 将通气状态写入控制数据库，设置为呼气状态
            DB_ControlWrite(VENTIL_STATE_U16, VEN_EXHALATION);
            // 调用呼气控制器阶段处理函数
            CYC_Exh_Controller_Phase();
        }
        /* 否则，如果呼气阶段已结束，并且吸气类型为 */
        /* 受控吸气，那么 */ 
        /* 将正确的状态写入控制数据库：VEN_INSPIRATION_CONTROLED（受控吸气状态） */
        /* 调用 "CYC_Insp_Controller_Phase" 函数 */
        else if(CYC_TeExpired == TRUE) 
        {
            // 调用吸气控制器阶段处理函数
            CYC_Insp_Controller_Phase();
            if(InspirationDetectionType == CONTROLLED)
            {
                // 将通气状态写入控制数据库，设置为受控吸气状态
                DB_ControlWrite(VENTIL_STATE_U16, VEN_INSPIRATION_CONTROLED);
            }
            else if(InspirationDetectionType == TRIGGERED)
            {
                // 将通气状态写入控制数据库，设置为触发吸气状态
                DB_ControlWrite(VENTIL_STATE_U16, VEN_INSPIRATION_TRIGGERED);
            }
        }
    }
}