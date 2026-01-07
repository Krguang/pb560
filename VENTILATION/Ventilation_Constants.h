/******************************************************************************/
/*                                                                            */
/* Project N°  :  RB0505                                                      */
/*                                                                            */
/*----------------------------------------------------------------------------*/
/*                                                                            */
/* Filename  : Ventilation_Constants.h                                        */
/*                                                                            */
/*----------------------------------------------------------------------------*/

/*----------------------------------------------------------------------------*/


/******************************************************************************/
/*%C                     功能描述 :                                            */
/*%C   通气功能相关的常量定义                                                  */
/*                                                                            */
/******************************************************************************/
/*%I 输入参数 : 无                                                           */
/*%IO 输入/输出参数 : 无                                                     */
/*%O 输出参数 : 无                                                            */
/******************************************************************************/



#ifndef VENTILATION_CONSTANTS_H
#define VENTILATION_CONSTANTS_H

/******************************************************************************/
/*                           常量定义                                         */
/******************************************************************************/

#define  cVEN_SLOPE_1  200u					// 与斜率1相关的周期（毫秒）
#define  cVEN_SLOPE_2  400u 					// 与斜率2相关的周期（毫秒）
#define  cVEN_SLOPE_3  600u					// 与斜率3相关的周期（毫秒）
#define  cVEN_SLOPE_4  800u					// 与斜率4相关的周期（毫秒）

#define  cDELTA_PI  99u						// 吸气压力变化量
#define  cDELTA_QINSP  90u					// 吸气流量变化量
#define  cDELTA_PE 10u						// 呼气末压力变化量

#define  cTRANSITION_TIMEOUT 50u				// 过渡超时时间（毫秒）
#define  cINSP_RISE_TIMEOUT 500u				// 吸气上升超时时间（毫秒）
#define  cEXH_FALL_TIMEOUT 2000u				// 呼气下降超时时间（毫秒）
// 目标潮气量（Vt）的步进值
#define  cMIN_STEP 5u							// 最小步进值
#define  cMAX_STEP 20u						// 最大步进值

// 流量闭环控制的步进值
#define  cOFFSETQINSP 40u						// 流量偏移量
#define  cDELTA_MINI 100u						// 最小变化量
#define  cDELTA_MAXI 100u						// 最大变化量
#define  cQ_STEP_MIN 95u						// 流量步进最小值
#define  cQ_STEP_MAX 105u						// 流量步进最大值

/* 测试时需达到的鼓风机速度*/
#define cSPEED_BLOWER_TEST  13000U				// 鼓风机测试速度（单位：转/分钟或其他相关单位）

#define  cT_RISE_MIN 150UL						// 上升时间最小值（微秒或其他相关单位）
#define  cT_RISE_MAX 350UL						// 上升时间最大值（微秒或其他相关单位）

#define  cVEN_3S 3000u		 // 计算呼吸暂停最大值的3秒常数（毫秒）
#define  cVEN_TRIGGER_DELAY 700u // 触发检测延迟700毫秒

#define  cBLOWER_CMD_OFF 	4097        // PWM最大值的2个点，确保鼓风机命令为零（PWM控制值）
#define  cVALVE_CMD_ON		0U				// 阀门开启命令（阀门打开）
#define  cVALVE_CMD_OFF		2672u			// 阀门关闭命令（阀门关闭）
#define  cVALVEO2_CMD_OFF 	2670U			// 氧气阀门关闭命令（氧气阀门关闭）
#define  cPOWER_MAX			100U			// 最大制动功率
#define  cPOWER				45U				// 空闲状态下的制动功率
#define  BRAKE_PERIOD 		65369U	   	// T0REL = 65535 - （PWM周期 / 400ns），15KHz PWM对应的T0REL值
#define  NB_TIMER0_VALUE 	166u				// 65535 - BRAKE_PERIOD对应的定时器采样次数
#define  cVALVE_BOOST		3					// 阀门增压初始值
#define  cVALVE_BOOST_MAX	25				// 阀门增压最大值
#define  cBOOST_TIMER	    2500				// 增压定时器时间（毫秒）

#define  cVEN_INTEGRAL_MAX 	30000L			// 涡轮积分最大值（*10）
#define  cVEN_INTEGRAL_MIN 	0L				// 涡轮积分最小值
#define  cVEN_INTEGRAL_VALVE_MAX 26720UL 	// 阀门积分最大值（*10）
#define  cVEN_INTEGRAL_VALVE_MIN 0UL 		// 阀门积分最小值
#define  cVEN_INTEGRAL_EXH_FACTOR 20u		// 呼气积分因子
#define  cVEN_INTEGRAL_EXH_FALL_FACTOR 443u	// 呼气下降积分因子
#define  cVEN_INTEGRAL_EXH_PLAT_FACTOR 400u	// 呼气平台积分因子
#define  cVEN_INTEGRAL_EXH_FALL_STATIC 1500u	// 呼气下降静态积分值
#define  cVEN_INTEGRAL_EXH_PLAT_STATIC 0u		// 呼气平台静态积分值

#define  VT_COEF_PEDIA_DBRANCH  	6UL	// 儿科双分支的潮气量（Vt）补偿系数
#define  VT_COEF_ADULT_DBRANCH	12		// 成人双分支的潮气量（Vt）补偿系数
#define  VT_COEF_PEDIA_SBRANCH	3UL	// 儿科单分支的潮气量（Vt）补偿系数
#define  VT_COEF_ADULT_SBRANCH  	6UL	// 成人单分支的潮气量（Vt）补偿系数

/*----------------------------------------------------------------*/
/* 				吸气流量阀门调节参数									*/
/*----------------------------------------------------------------*/

// 涡轮积分调节常数（吸气平台阶段）
#define  cVEN_KIB_FLOW_INSP 1000UL			// 积分常数
#define  cVEN_KPB_FLOW_INSP_MIN 50000UL		// 比例常数最小值
#define  cVEN_KPB_FLOW_INSP_MAX 8000UL		// 比例常数最大值
#define  cVEN_CMP_KPB_FLOW_TI_MAX 0UL			// 比例常数比较最大值（时间相关）
#define  cVEN_CMP_KPB_FLOW_TI_MIN 3000UL		// 比例常数比较最小值（时间相关）
#define  cVEN_KPB_FLOW_SIN  10000UL			// 正弦波比例常数

#define  cVEN_PER_CENT_RISE_FLOW_DEF 0L          // 流量上升默认百分比（防超调）

/*----------------------------------------------------------------*/
/* 				吸气压力阀门调节参数									*/
/*----------------------------------------------------------------*/
#define  cVEN_KPB_MIN_INSP 90000UL			// 吸气比例常数最小值
#define  cVEN_KPB_MAX_INSP 120000UL			// 吸气比例常数最大值
#define  cVEN_DELTA_KP_MIN_INSP 100UL  			// 比例常数最小变化量
#define  cVEN_DELTA_KP_MAX_INSP 200UL 			// 比例常数最大变化量

#define  cVEN_KIB_MIN_INSP 1200UL			// 吸气积分常数最小值
#define  cVEN_KIB_MAX_INSP 500UL			// 吸气积分常数最大值
#define  cVEN_DELTA_KI_MIN_INSP 50UL  			// 积分常数最小变化量
#define  cVEN_DELTA_KI_MAX_INSP 400UL 			// 积分常数最大变化量

// 上升阶段默认调节参数（防超调：-30%）
#define  cVEN_PER_CENT_RISE_PRESS_DEF  -30L         

/*----------------------------------------------------------------*/
/* 				呼气阀门调节参数										*/
/*----------------------------------------------------------------*/
#define  KI_B  2000L 							// 呼气积分常数
#define  KP_B_MIN_PEP_0_8_MIN 200000UL   		// PEP 0.8 最小比例常数最小值
#define  KP_B_MIN_PEP_0_8_MAX 40000UL    		// PEP 0.8 最小比例常数最大值
#define  KP_B_MAX_PEP_1_3_MIN 600000UL       	// PEP 1.3 最大比例常数最小值
#define  KP_B_MAX_PEP_1_3_MAX 400000UL     		// PEP 1.3 最大比例常数最大值
#define  KP_B_MAX_PEP_4_8_MIN 400000UL     		// PEP 4.8 最大比例常数最小值
#define  KP_B_MAX_PEP_4_8_MAX 200000UL     		// PEP 4.8 最大比例常数最大值


#define  cPOWER_BRAKE_PEP_REGUL_HIGH_SB 40UL		// 高SB模式下PEP调节制动功率
#define  cPOWER_BRAKE_PEP_REGUL_DEFAULT 30UL		// 默认PEP调节制动功率

/*----------------------------------------------------------------*/
/* 				CPAP模式下吸气/呼气调节参数							*/
/*----------------------------------------------------------------*/
/*%C CPA常数 */
#define  cVEN_KP_PPC_HIGH 50000UL 				// 高CPAP比例常数
#define  cVEN_KP_PPC_LOW 30000UL				// 低CPAP比例常数
#define  cVEN_KI_PPC 300UL						// CPAP积分常数

/*----------------------------------------------------------------*/
/* 				吸气泄漏调节参数										*/
/*----------------------------------------------------------------*/
#define  cVEN_KPB_MIN_LEAK_INSP 150000UL			// 吸气泄漏比例常数最小值
#define  cVEN_KPB_MAX_LEAK_INSP 700000UL			// 吸气泄漏比例常数最大值
#define  cVEN_DELTA_KP_MIN_LEAK_INSP 130UL  		// 泄漏比例常数最小变化量
#define  cVEN_DELTA_KP_MAX_LEAK_INSP 300UL 		// 泄漏比例常数最大变化量

#define  cVEN_KIB_MIN_LEAK_INSP 500UL			// 吸气泄漏积分常数最小值
#define  cVEN_KIB_MAX_LEAK_INSP 1500UL			// 吸气泄漏积分常数最大值
#define  cVEN_DELTA_KI_MIN_LEAK_INSP 20UL  		// 泄漏积分常数最小变化量
#define  cVEN_DELTA_KI_MAX_LEAK_INSP 150UL 		// 泄漏积分常数最大变化量

/*----------------------------------------------------------------*/
/* 				呼气泄漏调节参数										*/
/*----------------------------------------------------------------*/
#define  cVEN_LEAK_EXH_PLATEAU_RAMP_KP_TIME 500UL	// 呼气平台斜坡比例常数时间
#define  cVEN_KPB_LEAK_EXH_PLATEAU_START 700000UL	// 呼气平台起始比例常数
#define  cVEN_KPB_LEAK_EXH_PLATEAU_END 250000UL		// 呼气平台结束比例常数

// 涡轮积分调节常数（呼气平台阶段）
#define  cVEN_KIB_LEAK_EXH_PLATEAU 500UL		// 呼气平台泄漏积分常数

// 强PEP调节持续时间
#define  cTIME_END_BRAKE 2000u  				// 制动结束时间（毫秒）


/*----------------------------------------------------------------------*/
/* 		涡轮初始化调节参数												*/
/*----------------------------------------------------------------------*/

/*%C 初始化积分常数 */
#define  cVEN_KPB_INIT 2000L					// 初始化比例常数
/*%C 初始化比例常数 */
#define  cVEN_KIB_INIT 50L						// 初始化积分常数

/*----------------------------------------------------------------------*/
/* 		氧气调节参数													*/
/*----------------------------------------------------------------------*/
#define 	cVEN_KPV_VALVE_O2_INSP 		10000			// 氧气阀门吸气比例常数
#define 	cVEN_KIV_VALVE_O2_INSP 		1000			// 氧气阀门吸气积分常数
#define 	cVEN_INTEGRAL_VALVEO2_MAX	26700 			// 氧气阀门积分最大值
#define 	cVEN_INTEGRAL_VALVEO2_MIN 	0 				// 氧气阀门积分最小值
#define 	cADJUST_FIO2 					21				// 调整后的吸氧浓度（%）

/* 维护模式下的积分常数 */
#define cVEN_KPVO2_MAINT_FLOW_O2 2000			// 氧气流量维护模式比例常数
/* 维护模式下的比例常数 */
#define cVEN_KIVO2_MAINT_FLOW_O2 200			// 氧气流量维护模式积分常数

/* 氧气阀门开启命令 */
#define cVALVEO2_CMD_ON 0						// 氧气阀门打开（命令值）

/* FAS阀门参数校正 */
#define cREF_VALVE_COMMAND_COEFF			252			// 参考阀门命令系数
#define cTEMP_CORRECTION_FACTOR_OFFSET		280			// 温度校正因子偏移量

#endif