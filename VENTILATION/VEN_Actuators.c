/******************************************************************************/
/*                                                                            */
/* 项目编号  :  RB0505                                                        */
/*                                                                            */
/*----------------------------------------------------------------------------*/
/*                                                                            */
/* 文件名    : VEN_Actuators.c                                                */
/*                                                                            */
/*----------------------------------------------------------------------------*/

/*----------------------------------------------------------------------------*/

/******************************************************************************/
/*%C                     功能描述 :                                            */
/*%C                  执行器管理                                               */
/*                                                                            */
/******************************************************************************/
/*%I 输入参数 :  无                                                          */
/*%IO 输入/输出 :  无                                                         */
/*%O 输出参数 :  无                                                           */
/******************************************************************************/
/*                                包含文件		                           */
/******************************************************************************/
#ifndef _TASKING
// 非Tasking编译器环境下包含特定头文件
#include "LH_ST10F276.h"
#include <intrins.h>
#else
// Tasking编译器环境下包含特定头文件
#include "regf276e.h"
#endif
// 包含自定义类型定义头文件
#include "typedef.h"
// 包含枚举类型头文件
#include "enum.h"
// 包含结构体定义头文件
#include "Structure.h"
// 包含定时器数据头文件
#include "Timer_Data.h"
// 包含IO声明头文件
#include "io_declare.h"
// 包含宏定义头文件
#include "define.h"
// 包含通气常量头文件
#include "Ventilation_Constants.h"
// 包含数据库控制头文件
#include "DB_Control.h"
// 包含数据库配置头文件
#include "DB_Config.h"
// 包含数据库计算头文件
#include "DB_Compute.h"
// 包含数据库当前值头文件
#include "DB_Current.h"
// 包含数据库报警状态头文件
#include "DB_AlarmStatus.h"
// 包含通气数据头文件
#include "Ventilation_Datas.h"
// 包含通气执行器头文件
#include "VEN_Actuators.h"

/******************************************************************************/
/*                            函数主体                                         */
/******************************************************************************/
void VEN_Actuators(void)
{

	// 上一次调节阶段
	static e_VEN_Controller_Phase PreviousControllerPhase = 0;
	// 从数据库读取呼吸机启动请求
	UWORD16 VentilReq = DB_ConfigRead(VENTIL_REQ_U16);
	// 从数据库读取通气允许状态
	UWORD16 VentilAuthorization = DB_ControlRead(VENTIL_AUTHORIZATION_U16);
	// 从数据库读取患者压力测量值
	SWORD16 MeasurePatientPressure = (SWORD16)DB_ComputeRead(MEASURE_PATIENT_PRESSURE_S16);
	// 从数据库读取鼓风机速度测量值
	SWORD16 MeasureSpeedBlower = (SWORD16)DB_ComputeRead(MEASURE_SPEED_BLOWER_U16);
	// 从数据库读取呼气时间计数器值
	UWORD16 VenTeCount = TIM_ReadCounterValue(VEN_TE_COUNT);
	// 从数据库读取当前调节模式
	UWORD16 CurrentMode = DB_ControlRead(CURRENT_MODE_U16);
	// 从数据库读取调整后的PEEP值
	UWORD16 AdjustPeep = DB_CurrentRead(ADJUST_PEEP_U16);
	// 从数据库读取计算后的PI设定点
	UWORD16 ComputedPiSetPoint = DB_ComputeRead(COMPUTED_PI_SET_POINT_U16);
	// 从数据库读取调整后的Ti控制值
	UWORD16 AdjustTiControl = DB_CurrentRead(ADJUST_TI_CONTROL_U16);
	// 从数据库恢复呼气流量使用状态
	UWORD16 ExhalFlowUse = DB_ControlRead(EXHAL_FLOW_USE_U16);
	// 从数据库读取呼气高压检测标志
	UWORD16 High_Pressure_Exhalation_Detected =
		DB_ControlRead(HIGH_PRESSURE_EXHALATION_DETECTED_U16);
	// 从数据库读取儿科回路调整状态
	UWORD16 AdjustPediatricCircuit = DB_ConfigRead(ADJUST_PEDIATRIC_CIRCUIT_U16);
	// 从数据库读取吸气流量测量值
	SWORD16 MeasureQinsp = (SWORD16)DB_ComputeRead(MEASURE_QINSP_S16);
	// 从数据库读取儿科回路状态（重复定义，可能为代码冗余）
	UWORD16 PediatricCircuit = DB_ConfigRead(ADJUST_PEDIATRIC_CIRCUIT_U16);
	// 从数据库恢复阀门检测标志
	UWORD16 ValveDetected = DB_ControlRead(VALVE_DETECTED_U16);
	// 从数据库读取调整后的斜坡值
	UWORD16 AdjustRamp = DB_CurrentRead(ADJUST_RAMP_U16);
	// 从数据库读取涡轮过热报警状态
	UWORD16 Alarm_Turbine_Overheat = DB_AlarmStatusRead(ALARM_TURBINE_OVERHEAT_U16);
	// 从数据库读取FiO2校准请求
	UWORD16 CalibFio2Req = DB_ControlRead(CALIB_FIO2_REQ_U16);

	// 吸气阶段比例增益
	SWORD32 Kp_Insp = 0;
	// 吸气阶段积分增益
	SWORD32 Ki_Insp = 0;
	// 呼气阶段比例增益
	SWORD32 Kp_Exal = 0;
	// 呼气阶段积分增益
	SWORD32 Ki_Exal = 0;
	// 最小值
	SWORD32 Min = 0;
	// 最大值
	SWORD32 Max = 0;

	// 容积模式下阀门命令初始化
	UWORD16 ValveCmd = 0;
	// 静态变量：阀门Boost值
	static UWORD16 ValveBoost = 0;
	// 从数据库读取呼气流量校准命令
	e_CalibrationCommand CalibFlowExhReq = DB_ControlRead(CALIB_FLOW_EXH_REQ_U16);

	// 从数据库读取控制设置点
	UWORD16 SetupControlSetPoint = DB_ControlRead(SETUP_CONTROL_SET_POINT_U16);

	// 第一周期标志
	static BIT FirstExhalationActive = TRUE;

	// 鼓风机互斥标志
	static UWORD16 MutexBlower = FALSE;

	// 上一次当前模式
	static UWORD16 PreviousCurrentMode = PRES;

#ifdef CONFIG_REGUL_O2
	// O2校正变量（吸气阶段）
	SWORD32 ConsQO2CorrectionInspi = 125;
	// O2校正变量（呼气阶段）
	SWORD32 ConsQO2CorrectionExhal = 75;
	// O2目标值
	SWORD32 ConsQO2 = 0;
#endif

	///////////////////
	//     空闲状态      //
	///////////////////
	// 如果呼气流量校准请求为无校准，且（呼吸机启动请求为假或非自愿停止为真）
	if ((CalibFlowExhReq == NO_CALIB) && ((VentilReq == FALSE) || (VEN_UnvolontaryStop == TRUE)))
	{

		VEN_MutexVanneO2 = FALSE;
		// 初始化控制积分值
		VEN_IntegralBlower = 0;
		VEN_IntegralValve = 0;
		VEN_VentilationStart = FALSE;

		// 关闭阀门
		VALVE_CMD = cVALVE_CMD_OFF;

		// 停止鼓风机
		BLOWER_CMD = cBLOWER_CMD_OFF;

#ifdef CONFIG_REGUL_O2
		// 关闭O2阀门
		VANNE_O2_CMD = cVALVEO2_CMD_OFF;
		// 初始化自动FiO2校准状态
		DB_AlarmStatusWrite(ALARM_CALIB_FIO2_U16, ALARM_FALSE);
		DB_ControlWrite(CALIB_FIO2_REQ_U16, NO_CALIB);

		VEN_AuthorizationRegulO2 = FALSE;
		VEN_LaunchCalibO2 = FALSE;
#endif

		// 如果检测到非自愿停止，禁止启动 bip 音
		if (VEN_UnvolontaryStop == TRUE)
		// 非自愿停止后禁止启动 bip 音
		{
			VEN_StartBip = FALSE;
		}
		// 重置非自愿停止标志
		VEN_UnvolontaryStop = FALSE;

		// 转速超过3000转时中等制动，低于3000转时最大制动
		if (MeasureSpeedBlower > 3000)
		{
			ACT_BrakePower(cPOWER);
		}
		else
		{
			ACT_BrakePower(cPOWER_MAX);
		}

		// 初始化鼓风机速度测试定时器
		TIM_StartDecounter(SEC_SPEED_BLOW_TIM,
						   TIME_SPEED_BLOW);
	}
	///////////////////
	//     初始化状态      //
	///////////////////
	// 如果呼吸机启动请求为真且通气允许为假
	if ((VentilReq == TRUE) && (VentilAuthorization == FALSE))
	{

		// 阀门检测尚未完成
		DB_ControlWrite(VALVE_DETECT_IN_PROGRESS_U16, TRUE);

		if (VEN_VentilationStart == FALSE)
		{
			// 初始化阀门检测定时器
			TIM_StartDecounter(VEN_VALVE_TIM,
							   TIME_VALVE);
			VEN_VentilationStart = TRUE;
		}
		// 调用制动管理，设置无制动
		ACT_BrakePower(0);
		// 打开阀门
		VALVE_CMD = cVALVE_CMD_ON;
		// 调用鼓风机速度测试调节函数
		ACT_BlowerCmd(cVEN_KPB_INIT,
					  cVEN_KIB_INIT,
					  cSPEED_BLOWER_TEST,
					  CONTROL_SPEED);
		// 调用阀门检测函数
		ACT_ValveDetected();

		// 激活第一周期标志
		FirstExhalationActive = TRUE;

		// 初始化压力上升百分比为默认值（压力调节相关的上升梯度参数）
		VEN_PerCentRisePI = cVEN_PER_CENT_RISE_PRESS_DEF;
		// 初始化流量上升百分比为默认值（流量调节相关的上升梯度参数）
		VEN_PerCentRiseQI = cVEN_PER_CENT_RISE_FLOW_DEF;

		// 初始化压力上调步长为最小步长（压力控制时的最小调整幅度）
		VEN_PressureUpStep = cMIN_STEP;
		// 初始化压力下调步长为最小步长（压力控制时的最小调整幅度）
		VEN_PressureDownStep = cMIN_STEP;
	}

	//////////////////////////
	//   通气激活状态      //
	//////////////////////////
	// 如果呼吸机启动请求为真且通气允许为真
	else if (VentilReq == TRUE && VentilAuthorization == TRUE)
	{
#ifdef CONFIG_REGUL_O2
		// 启用O2调节阶段
		VEN_O2_Autorization();
#endif
		if (ValveDetected == TRUE)
		{
			// 根据控制器阶段进行切换
			switch (VEN_Controller_Phase)
			{
				/////////////////////////////////
				//   呼气下降阶段 - 阀门   //
				/////////////////////////////////
				// 如果控制器阶段为呼气下降阶段
			case VEN_EXH_FALL:

				// 首次进入该阶段时初始化鼓风机积分值
				if (VEN_Controller_Phase != PreviousControllerPhase)
				{
					// 如果未使用呼气流量、非儿科回路且调整后PEEP大于90
					if ((ExhalFlowUse == FALSE) && (AdjustPediatricCircuit == FALSE) && (AdjustPeep > 90))
					{
						// 计算积分值并添加静态补偿
						VEN_IntegralBlower = (SWORD32)cVEN_INTEGRAL_EXH_FALL_FACTOR * (SWORD32)AdjustPeep;
						VEN_IntegralBlower = VEN_IntegralBlower / 10;
						VEN_IntegralBlower = VEN_IntegralBlower + cVEN_INTEGRAL_EXH_FALL_STATIC;
					}
					else
					{
						// 基础积分计算，确保不低于1800
						VEN_IntegralBlower = cVEN_INTEGRAL_EXH_FACTOR * AdjustPeep;
						if (VEN_IntegralBlower < 1800)
						{
							VEN_IntegralBlower = 1800;
						}
					}
				}

				// 检测到呼气高压时打开阀门并关闭鼓风机
				if (High_Pressure_Exhalation_Detected == TRUE)
				{
					VALVE_CMD = cVALVE_CMD_OFF;
				}

				// 如果呼气时间计数器小于阀门打开斜坡时间
				else if (VenTeCount <= VEN_TempRiseOpenValve)
				{
					// 按斜坡计算阀门开度并执行
					ValveCmd = (UWORD16)VEN_RiseCompute((SWORD32)VenTeCount,
														0,
														cVALVE_CMD_OFF,
														VEN_TempRiseOpenValve,
														VEN_CommandFlow / 10);
					ACT_ValveCmd(ValveCmd);
					ValveBoost = 0;
				}
				else
				{
					// 使用闭环控制计算阀门开度并执行
					ValveCmd = (UWORD16)(VEN_CommandFlow / 10);
					ACT_ValveCmd((UWORD16)(ValveCmd));
				}

				// 关闭鼓风机
				BLOWER_CMD = cBLOWER_CMD_OFF;

				// 根据模式、呼气流量使用状态和PEEP值调整制动功率
				if (CurrentMode != CPAP)
				{
					if ((ExhalFlowUse == FALSE) && (AdjustPeep > 50))
					{
						ACT_BrakePower((UWORD16)cPOWER_BRAKE_PEP_REGUL_HIGH_SB);
					}
					else
					{
						ACT_BrakePower((UWORD16)cPOWER_BRAKE_PEP_REGUL_DEFAULT);
					}
				}
				MutexBlower = FALSE;

#ifdef CONFIG_REGUL_O2
				// 启用O2调节时计算目标值并执行阀门控制
				if (VEN_AuthorizationRegulO2 == TRUE)
				{
					ConsQO2 = CMP_O2Consigne();
					// 应用呼气阶段校正
					ConsQO2 = (ConsQO2 * ConsQO2CorrectionExhal) / 100;
					// 启动O2阀门调节
					ACT_O2ValveCmd(cVEN_KPV_VALVE_O2_INSP, cVEN_KIV_VALVE_O2_INSP, ConsQO2);
				}
				// 否则关闭O2阀门
				else
					VANNE_O2_CMD = cVALVEO2_CMD_OFF;
#endif

				break;

				///////////////////////////////////
				//   呼气平台阶段 - 阀门  //
				///////////////////////////////////
				// 如果控制器阶段为呼气平台阶段
			case VEN_EXH_PLAT:

				// 满足条件时初始化鼓风机积分值
				if ((MeasurePatientPressure > AdjustPeep) && (MutexBlower == FALSE) && (ExhalFlowUse == FALSE) && (AdjustPediatricCircuit == FALSE) && (AdjustPeep > 90))
				{
					VEN_IntegralBlower = (SWORD32)cVEN_INTEGRAL_EXH_PLAT_FACTOR * (SWORD32)AdjustPeep;
					VEN_IntegralBlower = VEN_IntegralBlower / 10;
					VEN_IntegralBlower = VEN_IntegralBlower + cVEN_INTEGRAL_EXH_PLAT_STATIC;
					MutexBlower = TRUE;
				}

				// 关闭制动
				ACT_BrakePower(0);

				// 第一周期时打开阀门并关闭球囊
				if (FirstExhalationActive == TRUE)
				{
					// 打开阀门
					VALVE_CMD = cVALVE_CMD_ON;
				}
				// 检测到呼气高压时关闭阀门
				else if (High_Pressure_Exhalation_Detected == TRUE)
				{
					VALVE_CMD = cVALVE_CMD_OFF;
				}
				// 按斜坡计算阀门开度（时间未到）
				else if (VenTeCount <= VEN_TempRiseOpenValve)
				{
					ValveCmd = (UWORD16)VEN_RiseCompute((SWORD32)VenTeCount,
														0,
														cVALVE_CMD_OFF,
														VEN_TempRiseOpenValve,
														VEN_CommandFlow / 10);
					ACT_ValveCmd(ValveCmd);
					ValveBoost = 0;
				}
				// 满足Boost条件时增加阀门开度
				else if ((TIM_ReadDecounterValue(ACT_BOOST_FREQ) == 0) && (VenTeCount > cBOOST_TIMER) && ((SWORD32)MeasureQinsp < (SWORD32)(VEN_TargetFlow)) && (ExhalFlowUse == FALSE) && (AdjustPediatricCircuit == FALSE) && (AdjustPeep > 90))
				{
					ValveBoost = ValveBoost + cVALVE_BOOST;
					if (ValveBoost > cVALVE_BOOST_MAX)
					{
						ValveBoost = cVALVE_BOOST_MAX;
					}
					ValveCmd = (UWORD16)(VEN_CommandFlow / 10) + ValveBoost;
					ACT_ValveCmd(ValveCmd);
					// 启动Boost定时器
					TIM_StartDecounter(ACT_BOOST_FREQ,
									   TIME_BOOST_FREQ);
				}
				else
				{
					// 使用闭环控制计算阀门开度
					ValveCmd = (UWORD16)(VEN_CommandFlow / 10) + ValveBoost;
					ACT_ValveCmd(ValveCmd);
				}

				// 根据PEEP值计算鼓风机调节参数
				Min = VEN_RiseCompute((SWORD32)AdjustPeep,
									  0,
									  KP_B_MIN_PEP_0_8_MIN,
									  80,
									  KP_B_MIN_PEP_0_8_MAX);
				// PEEP≤30时使用特定参数计算最大值
				if (AdjustPeep <= 30)
				{
					Max = VEN_RiseCompute((SWORD32)AdjustPeep,
										  10,
										  KP_B_MAX_PEP_1_3_MIN,
										  30,
										  KP_B_MAX_PEP_1_3_MAX);
				}
				// PEEP>30时使用另一组参数计算最大值
				else
				{
					Max = VEN_RiseCompute((SWORD32)AdjustPeep,
										  40,
										  KP_B_MAX_PEP_4_8_MIN,
										  80,
										  KP_B_MAX_PEP_4_8_MAX);
				}
				// 计算呼气阶段比例增益
				Kp_Exal = VEN_RiseCompute((SWORD32)VenTeCount,
										  0,
										  Max,
										  3000,
										  Min);

				// 根据条件设置积分增益
				if ((ExhalFlowUse == FALSE) && (AdjustPediatricCircuit == FALSE) && (AdjustPeep > 90))
				{
					Ki_Exal = 800;
				}
				else
				{
					Ki_Exal = KI_B;
				}
				// 检测到呼气高压时关闭鼓风机
				if (High_Pressure_Exhalation_Detected == TRUE)
				{
					BLOWER_CMD = cBLOWER_CMD_OFF;
				}
				// PEEP为0时设置基础压力
				else if (AdjustPeep == 0)
				{
					ACT_BlowerCmd(Kp_Exal,
								  Ki_Exal,
								  AdjustPeep + 6,
								  CONTROL_PRESSURE);
				}
				// 否则使用调整后的PEEP值
				else
				{
					ACT_BlowerCmd(Kp_Exal,
								  Ki_Exal,
								  AdjustPeep,
								  CONTROL_PRESSURE);
				}

#ifdef CONFIG_REGUL_O2
				// 启用O2调节时计算目标值并执行阀门控制（同前）
				if (VEN_AuthorizationRegulO2 == TRUE)
				{
					ConsQO2 = CMP_O2Consigne();
					ConsQO2 = (ConsQO2 * ConsQO2CorrectionExhal) / 100;
					ACT_O2ValveCmd(cVEN_KPV_VALVE_O2_INSP, cVEN_KIV_VALVE_O2_INSP, ConsQO2);
				}
				// 否则关闭O2阀门
				else
				{
					VANNE_O2_CMD = cVALVEO2_CMD_OFF;
				}
#endif
				break;

				//////////////////////////////////
				//   吸气上升阶段 - 阀门   //
				//////////////////////////////////
				// 如果控制器阶段为吸气上升阶段
			case VEN_INSP_RISE:

				// 取消第一周期标志
				if (FirstExhalationActive == TRUE)
				{
					FirstExhalationActive = FALSE;
				}

				// 如果是压力控制模式
				if (VEN_ControllerType == CONTROL_PRESSURE)
				{
					// 根据压力差计算积分和比例增益
					Ki_Insp = VEN_RiseCompute((SWORD32)ComputedPiSetPoint -
												  (SWORD32)AdjustPeep,
											  cVEN_DELTA_KI_MIN_INSP,
											  cVEN_KIB_MIN_INSP,
											  cVEN_DELTA_KI_MAX_INSP,
											  cVEN_KIB_MAX_INSP);

					Kp_Insp = VEN_RiseCompute((SWORD32)ComputedPiSetPoint -
												  (SWORD32)AdjustPeep,
											  cVEN_DELTA_KP_MIN_INSP,
											  cVEN_KPB_MIN_INSP,
											  cVEN_DELTA_KP_MAX_INSP,
											  cVEN_KPB_MAX_INSP);

					// 应用比例增益调整（防止溢出）
					Kp_Insp = Kp_Insp + (Kp_Insp * VEN_PerCentRisePI) / 100;
					Ki_Insp = Ki_Insp + (Ki_Insp * VEN_PerCentRisePI) / 100;

					// 调用压力模式控制函数
					ACT_BlowerCmd(Kp_Insp,
								  Ki_Insp,
								  VEN_Rise_Pi_Set_Point,
								  CONTROL_PRESSURE);
				}

				// 流量模式控制
				else
				{
					// 正弦斜坡时固定Kp值
					if (AdjustRamp == RAMP_SINUS)
					{
						Kp_Insp = cVEN_KPB_FLOW_SIN;
						Ki_Insp = cVEN_KIB_FLOW_INSP;
					}
					// 矩形和减速斜坡时计算Kp值
					else
					{
						Kp_Insp = VEN_RiseCompute((SWORD32)AdjustTiControl,
												  cVEN_CMP_KPB_FLOW_TI_MAX,
												  cVEN_KPB_FLOW_INSP_MIN,
												  cVEN_CMP_KPB_FLOW_TI_MIN,
												  cVEN_KPB_FLOW_INSP_MAX);
						Ki_Insp = cVEN_KIB_FLOW_INSP;
						// 应用流量增益调整
						Kp_Insp = Kp_Insp + (Kp_Insp * VEN_PerCentRiseQI) / 100;
						Ki_Insp = Ki_Insp + (Ki_Insp * VEN_PerCentRiseQI) / 100;
					}

					// 调用流量模式控制函数
					ACT_BlowerCmd(Kp_Insp,
								  Ki_Insp,
								  VEN_Qi_Set_Point,
								  CONTROL_FLOW);
				}
				// 打开阀门
				VALVE_CMD = cVALVE_CMD_ON;

				// 关闭制动
				ACT_BrakePower(0);

#ifdef CONFIG_REGUL_O2
				// 启用O2调节时计算目标值并执行阀门控制（吸气阶段校正）
				if (VEN_AuthorizationRegulO2 == TRUE)
				{
					ConsQO2 = CMP_O2Consigne();
					ConsQO2 = (ConsQO2 * ConsQO2CorrectionInspi) / 100;
					ACT_O2ValveCmd(cVEN_KPV_VALVE_O2_INSP, cVEN_KIV_VALVE_O2_INSP, ConsQO2);
				}
				// 否则关闭O2阀门
				else
				{
					VANNE_O2_CMD = cVALVEO2_CMD_OFF;
				}
#endif
				break;

				/////////////////////////////////////
				//   吸气平台阶段 - 阀门   //
				/////////////////////////////////////
				// 如果控制器阶段为吸气平台阶段
			case VEN_INSP_PLAT:

				// 压力控制模式下计算增益
				if (VEN_ControllerType == CONTROL_PRESSURE)
				{
					// 根据压力差计算积分和比例增益
					Ki_Insp = VEN_RiseCompute((SWORD32)ComputedPiSetPoint -
												  (SWORD32)AdjustPeep,
											  cVEN_DELTA_KI_MIN_INSP,
											  cVEN_KIB_MIN_INSP,
											  cVEN_DELTA_KI_MAX_INSP,
											  cVEN_KIB_MAX_INSP);

					Kp_Insp = VEN_RiseCompute((SWORD32)ComputedPiSetPoint -
												  (SWORD32)AdjustPeep,
											  cVEN_DELTA_KP_MIN_INSP,
											  cVEN_KPB_MIN_INSP,
											  cVEN_DELTA_KP_MAX_INSP,
											  cVEN_KPB_MAX_INSP);

					// 调用压力控制函数
					ACT_BlowerCmd(Kp_Insp,
								  Ki_Insp,
								  ComputedPiSetPoint,
								  CONTROL_PRESSURE);
				}

				// 流量控制模式下处理
				else
				{
					// 正弦斜坡时固定Kp值
					if (AdjustRamp == RAMP_SINUS)
					{
						Kp_Insp = cVEN_KPB_FLOW_SIN;
					}
					// 矩形和减速斜坡时计算Kp值
					else
					{
						Kp_Insp = VEN_RiseCompute((SWORD32)AdjustTiControl,
												  cVEN_CMP_KPB_FLOW_TI_MAX,
												  cVEN_KPB_FLOW_INSP_MIN,
												  cVEN_CMP_KPB_FLOW_TI_MIN,
												  cVEN_KPB_FLOW_INSP_MAX);
					}
					// 调用流量调节函数
					ACT_BlowerCmd(Kp_Insp,
								  cVEN_KIB_FLOW_INSP,
								  VEN_Qi_Set_Point,
								  CONTROL_FLOW);
				}

				// 打开阀门
				VALVE_CMD = cVALVE_CMD_ON;
				// 关闭制动
				ACT_BrakePower(0);

#ifdef CONFIG_REGUL_O2
				/*%C 氧气调节功能调用 */
				if (VEN_AuthorizationRegulO2 == TRUE)
				{
					/*%C 计算氧气设定值 */
					ConsQO2 = CMP_O2Consigne();
					/*%C 氧气设定值校正（吸气阶段校正因子125%） */
					ConsQO2 = (ConsQO2 * ConsQO2CorrectionInspi) / 100;

					/*%C 启动氧气阀调节控制（传入比例/积分系数和校正后的设定值） */
					ACT_O2ValveCmd(cVEN_KPV_VALVE_O2_INSP, cVEN_KIV_VALVE_O2_INSP, ConsQO2);
				}
				/*%C 否则关闭氧气阀 */
				else
				{
					VANNE_O2_CMD = cVALVEO2_CMD_OFF; // 设置氧气阀命令为关闭
				}
#endif
				break; // 结束当前控制阶段处理
			}
		}
		else
		{
			VEN_LeakActuators(); // 调用泄漏模式执行器处理函数（阀门未检测到时执行）
		}
	}
	/*%C 校准控制逻辑 */
	else if (CalibFlowExhReq > NO_CALIB)
	{
		if (CalibFlowExhReq == SEGMENT_1)
		{
			/*%C 第一段校准：根据鼓风机速度调整制动力 */
			BLOWER_CMD = cBLOWER_CMD_OFF; // 关闭鼓风机命令
			if (MeasureSpeedBlower > 3000)
			{
				ACT_BrakePower(cPOWER); // 中速制动（速度>3000rpm时）
			}
			else
			{
				ACT_BrakePower(cPOWER_MAX); // 最大制动（速度≤3000rpm时）
			}
		}
		/*%C 后续校准段：无制动激活 */
		else
		{
			ACT_BrakePower(0); // 关闭制动力
		}

		/*%C 鼓风机命令函数调用（维持流量控制模式） */
		ACT_BlowerCmd(cVEN_KPB_MAINT_FLOW,	// 比例系数
					  cVEN_KIB_MAINT_FLOW,	// 积分系数
					  SetupControlSetPoint, // 控制设定点
					  CONTROL_FLOW);		// 控制模式：流量控制
	}
	/*%C 更新上一通风阶段 */
	PreviousControllerPhase = VEN_Controller_Phase;

	/******************************************************************************/
	/*%C 根据设备状态控制氧气阀输出 */
	if (VEN_MutexVanneO2 == FALSE)
	{
		// 设备未运行或存在故障时关闭氧气阀
		if ((VentilAuthorization == FALSE)			  // 通风未授权
			|| (Alarm_Turbine_Overheat >= ALARM_TRUE) // 涡轮过热报警
			|| (CalibFio2Req == TRUE))				  // 氧气浓度校准请求
		{
			CD_VANNE_FIO2 = 0; // 关闭氧气阀输出
		}
		// 设备正常运行时打开氧气阀
		else
		{
			CD_VANNE_FIO2 = 1; // 打开氧气阀输出
		}
	}
	/******************************************************************************/

	PreviousCurrentMode = CurrentMode; // 更新上一工作模式
	``` { insert\_element\_0\_ }
	```c
#ifdef CONFIG_REGUL_O2
		/*%C 氧气调节功能调用 */
		if (VEN_AuthorizationRegulO2 == TRUE)
	{
		/*%C 计算氧气设定值 */
		ConsQO2 = CMP_O2Consigne();
		/*%C 氧气设定值校正（吸气阶段校正因子125%） */
		ConsQO2 = (ConsQO2 * ConsQO2CorrectionInspi) / 100;

		/*%C 启动氧气阀调节控制（传入比例/积分系数和校正后的设定值） */
		ACT_O2ValveCmd(cVEN_KPV_VALVE_O2_INSP, cVEN_KIV_VALVE_O2_INSP, ConsQO2);
	}
	/*%C 否则关闭氧气阀 */
	else
	{
		VANNE_O2_CMD = cVALVEO2_CMD_OFF; // 设置氧气阀命令为关闭
	}
#endif
	break; // 结束当前控制阶段处理
}
}
else
{
	VEN_LeakActuators(); // 调用泄漏模式执行器处理函数（阀门未检测到时执行）
}
}
/*%C 校准控制逻辑 */
else if (CalibFlowExhReq > NO_CALIB)
{
	if (CalibFlowExhReq == SEGMENT_1)
	{
		/*%C 第一段校准：根据鼓风机速度调整制动力 */
		BLOWER_CMD = cBLOWER_CMD_OFF; // 关闭鼓风机命令
		if (MeasureSpeedBlower > 3000)
		{
			ACT_BrakePower(cPOWER); // 中速制动（速度>3000rpm时）
		}
		else
		{
			ACT_BrakePower(cPOWER_MAX); // 最大制动（速度≤3000rpm时）
		}
	}
	/*%C 后续校准段：无制动激活 */
	else
	{
		ACT_BrakePower(0); // 关闭制动力
	}

	/*%C 鼓风机命令函数调用（维持流量控制模式） */
	ACT_BlowerCmd(cVEN_KPB_MAINT_FLOW,	// 比例系数
				  cVEN_KIB_MAINT_FLOW,	// 积分系数
				  SetupControlSetPoint, // 控制设定点
				  CONTROL_FLOW);		// 控制模式：流量控制
}
/*%C 更新上一通风阶段 */
PreviousControllerPhase = VEN_Controller_Phase;

/******************************************************************************/
/*%C 根据设备状态控制氧气阀输出 */
if (VEN_MutexVanneO2 == FALSE)
{
	// 设备未运行或存在故障时关闭氧气阀
	if ((VentilAuthorization == FALSE)			  // 通风未授权
		|| (Alarm_Turbine_Overheat >= ALARM_TRUE) // 涡轮过热报警
		|| (CalibFio2Req == TRUE))				  // 氧气浓度校准请求
	{
		CD_VANNE_FIO2 = 0; // 关闭氧气阀输出
	}
	// 设备正常运行时打开氧气阀
	else
	{
		CD_VANNE_FIO2 = 1; // 打开氧气阀输出
	}
}
/******************************************************************************/

PreviousCurrentMode = CurrentMode; // 更新上一工作模式