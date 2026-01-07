/******************************************************************************/
/*																										*/
/* Project Number	: 	RB0505     			     		                       	  		*/
/*																										*/
/*----------------------------------------------------------------------------*/
/*                                                                 			  	*/
/* Filename	: enum.h	 	   				   					               		*/
/*                                                           				  		*/
/*----------------------------------------------------------------------------*/

/*----------------------------------------------------------------------------*/


/******************************************************************************/
/*%C Functionnal description : 	enum file declaration								*/
/*                                                            				  		*/
/******************************************************************************/
/*%I 	Input Parameter : 			None		       			                  	*/
/*%IO Input/Output Parameter :   None                                		  	*/
/*%O 	Output Parameter : 			None     	                				  		*/
/******************************************************************************/

#ifndef ENUM_H
#define ENUM_H

/******************************************************************************/
/*                                INCLUDE FILES		                          	*/
/******************************************************************************/

#include "Product.h"

/******************************************************************************/
/*                     ENUM DECLARATION    				                     	*/
/******************************************************************************/

typedef enum 
{
	LOGO_LEGENDAIR = 0,					// 传奇标志符号
	KEY_WHITE,							// 白色按键符号
	BAT,								// 电池符号
	BLACK_SQUARES,						// 黑色方块符号
	FREE_SQUARE,						// 空心方块符号
	KEY,								// 按键符号
	LOS,								// 锁定符号（可能表示锁定状态）
	BLACK_LOS,							// 黑色锁定符号
	LESS_OR_MORE,						// 加减符号（表示增加/减少）
	RAMPE1,								// 斜坡1符号（可能用于波形选择）
	RAMPE2,								// 斜坡2符号
	RISETIME1,							// 上升时间1符号
	RISETIME2,							// 上升时间2符号
	RISETIME3,							// 上升时间3符号
	RISETIME4,							// 上升时间4符号
	TRIGGER,							// 触发符号
	TRIGGERINV,							// 反向触发符号
	VENTIL,								// 通风符号（表示通风模式）
	LOCKS,								// 锁符号（多重锁定状态）
	PAUSE,								// 暂停符号
	VALVE_BLACK,						// 黑色阀门符号
	VALVE_WHITE,						// 白色阀门符号
	CADRE_WHITE_BG,						// 白色背景边框
	CADRE_WHITE_HD,						// 白色标题边框
	CADRE_BLACK_BG,						// 黑色背景边框
	CADRE_BLACK_HD,						// 黑色标题边框
	TRIANGLE_BLACK,						// 黑色三角形符号
	TRIANGLE_WHITE,						// 白色三角形符号
	FLECHE_GRAPH_HAUT,					// 图形向上箭头（用于图表导航）
	FLECHE_GRAPH_DROITE,				// 图形向右箭头
	CADRE_WHITE_HG,						// 白色左上边框
	CADRE_WHITE_BD,						// 白色右下边框
	CADRE_BLACK_HG,						// 黑色左上边框
	CADRE_BLACK_BD,						// 黑色右下边框
	BAT_INV,							// 反向电池符号（可能表示电池故障）
	CADRE_BLACK_BGw,					// 黑色背景窄边框（宽度调整）
	CADRE_BLACK_BDw,					// 黑色右下窄边框
	CADRE_BLACK_HGw,					// 黑色左上窄边框
	CADRE_BLACK_HDw,					// 黑色标题窄边框
	CADRE_WHITE_HGw,					// 白色左上窄边框
	CADRE_WHITE_HDw,					// 白色标题窄边框
	CADRE_WHITE_BDw,					// 白色右下窄边框
	CADRE_WHITE_BGw,					// 白色背景窄边框
	BELL_BLACK,							// 黑色铃铛符号（报警提示）
	ALARM_TRIANGLE_BLACK,				// 黑色报警三角形符号
	EQUAL,								// 等号符号
  	HEART,								// 心形符号（可能表示心率或生命体征）
	CADRE_WHITE_ALARM_HGw,				// 白色报警左上窄边框
	CADRE_WHITE_ALARM_HDw,				// 白色报警标题窄边框
	CADRE_WHITE_ALARM_BDw,				// 白色报警右下窄边框
	CADRE_WHITE_ALARM_BGw,				// 白色报警背景窄边框
	HEART_INVERSE_VIDEO,				// 反显心形符号（高亮显示）
	ALARM_TRIANGLE_BLACK_DOT,			// 带点的黑色报警三角形
	RAMPE3,								// 斜坡3符号
   LOGO_M2,							// M2型号标志
   LOGO_XL2,							// XL2型号标志
   LOGO_S2,							// S2型号标志
   LOGO_XL2_US,						// 美国版XL2型号标志
    /* ATTENTION - NE RIEN RAJOUTER AVANT CET ENUM 					*/
    /* SINON PLUS D'AFFICHAGE DE VERSION DANS LE SOFT DE TEST 	*/
	CHART_VERSION = 58,					// 图表版本号（固定值58）
	TRADEMARK,							// 商标符号
	COMPANY,							// 公司标志符号
	WHITE_SQUARE,						// 白色方块符号
  	WHITE_LOCK,							// 白色锁符号（解锁状态）
	NO									// 无符号（默认状态）
} e_SYMBOL;

/* Mettre à jour cette enum selon le nombre de langues sélectionnées
   ATTENTION :
   1- Le define NB_LANGUAGE (define.h) doit être cohérent avec l'enum ci-dessus !
   2- L'ordre de l'enum ci-dessus doit respecter l'ordre des tables dans HMI_Message.cpp !
*/
typedef enum
{
   HMI_LANG_CHINESE = 0,				// 中文
   HMI_LANG_DANISH,					// 丹麦语
   HMI_LANG_GERMAN,					// 德语
   HMI_LANG_ENGLISH,					// 英语
   HMI_LANG_ENGLISH_US,				// 美式英语
   HMI_LANG_SPANISH,					// 西班牙语
   HMI_LANG_FRENCH,					// 法语
   HMI_LANG_GREEK,					// 希腊语
   HMI_LANG_ITALIAN,					// 意大利语
   HMI_LANG_JAPANESE,				// 日语
   HMI_LANG_KOREAN,					// 韩语
   HMI_LANG_DUTCH,					// 荷兰语
   HMI_LANG_NORWISH,					// 挪威语
   HMI_LANG_POLISH,					// 波兰语
   HMI_LANG_PORTUGUESE,				// 葡萄牙语
   HMI_LANG_RUSSIAN,					// 俄语
   HMI_LANG_FINNISH,					// 芬兰语
   HMI_LANG_SWEDISH,					// 瑞典语
   HMI_LANG_TURKISH					// 土耳其语
} e_HMI_LANG;

#define HMI_LANG_LAST HMI_LANG_TURKISH	// 最后一个语言类型（土耳其语）

typedef enum
{
	TIMIN = 0,							// 最小吸气时间
	TIMAX,								// 最大吸气时间
	end_of_e_TI						// 吸气时间枚举结束标志
} e_TI;

typedef enum 
{
	ACTIVATED = 0,						// 激活状态（基础状态）
	// Etats des modes VC, VAC, VPC et VPAC
	EXHALATION,							// 呼气状态（适用于VC、VAC、VPC、VPAC模式）
	INSPIRATION,						// 吸气状态
	// Etats des modes AI et AI FR
	PSV_EXHALATION,						// PSV模式呼气状态（适用于AI和AI FR模式）	
	PSV_INSPIRATION, 					// PSV模式吸气状态
	CC_EXHALATION,						// 控制模式呼气状态（CC模式）	  
	CC_INSPIRATION,						// 控制模式吸气状态
	// Etats du mode VSIMV
	SIMV_VSIMV_EXHALATION, 				// VSIMV模式呼气状态
	SIMV_CAV_INSPIRATION,				// CAV模式吸气状态（VSIMV子模式）
	SIMV_PSV_INSPIRATION,				// PSV模式吸气状态（VSIMV子模式）
	SIMV_CV_EXHALATION,					// CV模式呼气状态（VSIMV子模式）
	SIMV_CV_INSPIRATION,				// CV模式吸气状态（VSIMV子模式）
	SIMV_VSIMV_EXHALATION_APNEA,		// VSIMV模式呼气暂停状态（呼吸暂停）
	SIMV_CV_INSPIRATION_APNEA,			// CV模式吸气暂停状态（呼吸暂停）
	// Etats du mode PSIMV
	SIMV_PSIMV_EXHALATION,				// PSIMV模式呼气状态
	SIMV_CAP_INSPIRATION,				// CAP模式吸气状态（PSIMV子模式）
	SIMV_CP_EXHALATION,					// CP模式呼气状态（PSIMV子模式）
	SIMV_CP_INSPIRATION,				// CP模式吸气状态（PSIMV子模式）
	SIMV_PSIMV_EXHALATION_APNEA,		// PSIMV模式呼气暂停状态（呼吸暂停）
	SIMV_CP_INSPIRATION_APNEA,			// CP模式吸气暂停状态（呼吸暂停）
 	// Etats du mode PPC  //****
	CPAP_EXHALATION,					// CPAP模式呼气状态（持续气道正压）		 //****
	CPAP_INSPIRATION					// CPAP模式吸气状态		 //****
} e_ActiveModeState;

/* Alarm priority */
typedef enum 
{
    /* (Technical) */
    /*%C Message technique, Pas de buzzer, Pas de led (VLP), Sans Néon */
    /*%C 技术信息，无蜂鸣器，无LED（VLP），无背光 */
	TEC = 0, 							// 技术信息（最低优先级）		
    /* (Without Priority) */   
    /*%C Pas de message, Pas de buzzer, Pas de led, Sans Néon */
    /*%C 无信息，无蜂鸣器，无LED，无背光 */
	WP,  								// 无优先级			
    /* (Very Low Priority) */
    /*%C Message, Pas de buzzer, Pas de Led, Sans Néon */
    /*%C 有信息，无蜂鸣器，无LED，无背光 */
	VLP, 								// 极低优先级			
    /* (Low Priority) */
    /*%C Message, Pas Buzzer, Led orange continue, Sans Néon */
    /*%C 有信息，无蜂鸣器，橙色常亮LED，无背光 */
	LP,   								// 低优先级		
    /* (Medium Priority) */
    /*%C Message, Buzzer moyen, Led orange clignotante, Avec Néon */    
    /*%C 有信息，中等蜂鸣器，橙色闪烁LED，有背光 */
   MPR,  								// 中等优先级		
    /* (High Priority) */
    /*%C Message, Buzzer rapide ,Led rouge clignotante ,Avec Néon */
    /*%C 有信息，快速蜂鸣器，红色闪烁LED，有背光 */
	HP,   								// 高优先级		
    /* (Very High Priority) */ 
    /*%C Message, Buzzer continu, Led rouge continue, Avec Néon */
    /*%C 有信息，持续蜂鸣器，红色常亮LED，有背光	*/
	VHP,								// 极高优先级			
    /* (Ultimate Alarm) */
    /*%C Pas de Message, Buzzer continu, Pas de Led rouge continue(Hard) */
    /*%C 无信息，持续蜂鸣器，无红色常亮LED（硬件级） */
	UA, 								// 终极报警			
    /* (Inhibited Alarm) */
    /*%C Message, Buzzer inhibe, led allumée en fonction du niveau d'alarme */
    /*%C 有信息，蜂鸣器禁用，LED根据报警级别点亮 */
	IA 								// 抑制报警			
} e_DB_ALARM_LEVEL_PRIORITY;

/* Alarm error*/
typedef enum
{
	NO_ERR_AL = 0,						// 无报警错误
	ERR_AL_DISCONNECTION,				// 断开连接错误
	ERR_AL_HIGH_PRESSURE,				// 高压报警
	ERR_AL_APNEA,						// 呼吸暂停报警
	ERR_AL_HIGH_VTI,					// 高吸气潮气量报警
	ERR_AL_LOW_VTI,						// 低吸气潮气量报警				 	
	ERR_AL_LOW_VTE,						// 低呼气潮气量报警
	ERR_AL_HIGH_VTE,					// 高呼气潮气量报警
	ERR_AL_HIGH_VM,						// 高分钟通气量报警
	ERR_AL_LOW_VM,						// 低分钟通气量报警
	ERR_AL_LOW_RATE,					// 低呼吸频率报警
	ERR_AL_HIGH_RATE,					// 高呼吸频率报警
	ERR_AL_POWER_SUPPLY_LOSS,			// 电源丢失报警
	ERR_AL_AC_POWER_FAIL,				// 交流电源故障
	ERR_AL_DC_POWER_FAIL,				// 直流电源故障
	ERR_AL_CHECK_SUPPLY,				// 检查电源报警
	ERR_AL_PERIODICAL_SIGNAL,			// 周期性信号错误
	ERR_AL_LOW_BATTERY,					// 电池电量低报警
	ERR_AL_END_OF_BATTERY,				// 电池耗尽报警
	ERR_AL_CHECK_BATTERY,				// 检查电池报警
	ERR_AL_NO_BATTERY,					// 无电池报警
	ERR_AL_CHECK_BUZZER,				// 检查蜂鸣器报警
	ERR_AL_BUZZER_BATTERY_LOW, 			// 蜂鸣器电池电量低故障 
 	ERR_AL_BUZZER_BATTERY_FAILURE, 		// 蜂鸣器电池故障 
 	ERR_AL_BUZZER_BATTERY_CHARGE_FAILURE, // 蜂鸣器电池充电故障 
	ERR_AL_TECHNICAL_PROBLEM,			// 技术问题报警
	ERR_AL_EEPROM_OUT_OF_RANGE,			// EEPROM超出范围错误
	ERR_AL_EEPROM_LOOSING_PARAM,		// EEPROM参数丢失错误
	ERR_AL_NEW_VERSION,					// 新版本可用报警
	ERR_AL_ERROR_VERSION,				// 版本错误报警
	ERR_AL_REVERSED_IE,					// 吸呼比反转错误
	ERR_AL_CHECK_PRESSURE,				// 检查压力报警
	ERR_AL_CHECK_PROXIMAL,				// 检查近端传感器报警
	ERR_AL_PROXI_DISCONNECTION,			// 近端传感器断开连接报警
	ERR_AL_NO_PROXIMAL,					// 无近端传感器报警
	ERR_AL_NO_VALVE_DETECTION,			// 无阀门检测报警
	ERR_AL_CHECK_VALVE,					// 检查阀门报警
	ERR_AL_CHECK_VOLUME,				// 检查容积报警
	ERR_AL_VALVE_LEAKAGE,				// 阀门泄漏报警
	ERR_AL_CHECK_REMOTE_ALARM,			// 检查远程报警
	ERR_AL_UNKNOW_BATTERY,				// 未知电池类型报警
	ERR_AL_CHECK_BATTERY_CHARGE,		// 检查电池充电报警
	ERR_AL_COOLING_FAN,					// 冷却风扇故障报警
	ERR_AL_AMBIENT_TEMP,				// 环境温度异常报警
	ERR_AL_BAT_TEMP,					// 电池温度异常报警
	ERR_AL_FAILURE_24V,					// 24V电源故障报警
	ERR_AL_SUPPLY_MEASURE,				// 电源测量错误报警
	ERR_AL_TURBINE_OVERHEAT,			// 涡轮过热报警
	ERR_AL_OCCLUSION,					// 堵塞报警
	ERR_AL_CPU_REFERENCE,				// CPU参考错误报警
	ERR_AL_CONTROLLED_CYCLES,			// 控制周期错误报警
	ERR_AL_CHECK_VALVE_PRESSURE,		// 检查阀门压力报警
	ERR_AL_CHECK_PIPE,					// 检查管道报警
	ERR_AL_LEAKAGE,						// 泄漏报警
	ERR_AL_CHECK_FIO2,					// 检查吸氧浓度报警
	ERR_AL_LOW_FIO2,					// 低吸氧浓度报警
	ERR_AL_HIGH_FIO2,					// 高吸氧浓度报警
	ERR_AL_NO_FIO2_SENSOR,				// 无FIO2传感器报警
	ERR_AL_CHECK_O2_SUPPLY,				// 检查氧气供应报警
	ERR_AL_MISSING_O2_SUPPLY,			// 氧气供应缺失报警
	ERR_AL_CHECK_O2,					// 检查氧气报警
	ERR_AL_O2_LEAKAGE,					// 氧气泄漏报警
	ERR_AL_BREATH_TIME_CYCLED,			// 呼吸时间循环错误报警
	ERR_AL_INSP_FLOW_FAILURE,			// 吸气流量故障报警
	ERR_AL_LEAK_OCCLUSION,				// 泄漏或堵塞报警
	ERR_AL_VOLUNTARY_STOP,				// 主动停止报警
	ERR_AL_NEEDED_FIO2_CALIB,			// 需要FIO2校准报警
	end_of_error_alarm_table				// 错误报警枚举结束标志
} e_ALARM_ERROR;

/* Alarm state */
typedef enum
{
	ALARM_FALSE = 0,					// 无报警状态
	ALARM_DETECTED,						// 报警检测到状态
	ALARM_TRUE,							// 报警激活状态
	ALARM_DISPLAYED,					// 报警显示状态
	ALARM_CANCELED,						// 报警取消状态
	end_of_alarms_state_table			// 报警状态枚举结束标志
} e_DB_ALARMS_STATE;

/* Alarm Indication state */
typedef enum
{
	ALARM_FALSE_STATE = 0,				// 无报警指示状态
	ALARM_DETECTED_STATE,				// 报警检测指示状态
   ALARM_INHIBITED_STATE,				// 报警抑制指示状态
	end_of_alarms_indication_state_table// 报警指示状态枚举结束标志
} e_DB_ALARMS_INDICATION_STATE;

/* Version base */
/* Do not modify the enum order */
typedef enum 
{
	VERSION_NUMBER_0 = 0,				// 版本号0
	VERSION_NUMBER_1,					// 版本号1
	VERSION_NUMBER_2,					// 版本号2
	VERSION_NUMBER_3,					// 版本号3
	SERIAL_NUMBER_1,					// 序列号第1部分
	SERIAL_NUMBER_2,					// 序列号第2部分
	SERIAL_NUMBER_3,					// 序列号第3部分
	SERIAL_NUMBER_4,					// 序列号第4部分
	SERIAL_NUMBER_5,					// 序列号第5部分
	SERIAL_NUMBER_6,					// 序列号第6部分
	end_of_db_version_table				// 数据库版本枚举结束标志
} e_DB_VERSION;

/* Trend base */
typedef enum
{
   DB_TREND_VENTIL_HOUR = 0,			// 每小时通风趋势
   DB_TREND_VENTIL_MIN,				// 每分钟通风趋势
   DB_TREND_AVG_VTI,					// 平均吸气潮气量趋势
   DB_TREND_AVG_VTE,					// 平均呼气潮气量趋势
   DB_TREND_AVG_VM,					// 平均分钟通气量趋势
   DB_TREND_AVG_FR,					// 平均呼吸频率趋势
   DB_TREND_LEAK_MODE,					// 泄漏模式趋势      
   DB_TREND_AVG_LEAK,					// 平均泄漏量趋势
   DB_TREND_AVG_PI,					// 平均吸气压力趋势
   DB_TREND_IA,						// 吸气时间趋势
   DB_TREND_APNEA,						// 呼吸暂停趋势
   DB_TREND_PERCENT_CONTROLLED,		// 控制通气百分比趋势
   DB_TREND_PERCENT_TRIGGERED,			// 触发通气百分比趋势
   DB_TREND_SAVE_RTC_DAY,				// 保存RTC日期趋势
   DB_TREND_SAVE_RTC_MONTH,			// 保存RTC月份趋势
   DB_TREND_SAVE_RTC_YEAR,				// 保存RTC年份趋势
   DB_TREND_SAVE_PC_HOUR,				// 保存PC小时趋势
   DB_TREND_SAVE_PC_MIN,				// 保存PC分钟趋势
   DB_TREND_NB_APNEA,					// 呼吸暂停次数趋势
   DB_TREND_APNEA_TIME,				// 呼吸暂停时间趋势
   DB_TREND_NB_CYCLE_COUNTER_MSB,		// 循环计数器MSB趋势
   DB_TREND_NB_CYCLE_COUNTER_LSB,		// 循环计数器LSB趋势
   DB_TREND_NB_CYCLE_TRIGERRED_MSB,	// 触发循环次数MSB趋势
   DB_TREND_NB_CYCLE_TRIGERRED_LSB,	// 触发循环次数LSB趋势
   DB_TREND_NB_CYCLE_CONTROLLED_MSB,	// 控制循环次数MSB趋势
   DB_TREND_NB_CYCLE_CONTROLLED_LSB,	// 控制循环次数LSB趋势
   DB_TREND_VENTIL_REPORT_UPD,			// 通风报告更新趋势
   DB_TREND_IHM_VENTIL_HOUR,			// HMI每小时通风趋势
   DB_TREND_IHM_VENTIL_MIN,			// HMI每分钟通风趋势
   DB_TREND_IHM_AVG_VTI,				// HMI平均吸气潮气量趋势
   DB_TREND_IHM_AVG_VTE,				// HMI平均呼气潮气量趋势
   DB_TREND_IHM_AVG_VM,				// HMI平均分钟通气量趋势
   DB_TREND_IHM_AVG_FR,				// HMI平均呼吸频率趋势
   DB_TREND_IHM_LEAK_MODE,			// HMI泄漏模式趋势      
   DB_TREND_IHM_AVG_LEAK,				// HMI平均泄漏量趋势
   DB_TREND_IHM_AVG_PI,				// HMI平均吸气压力趋势
   DB_TREND_IHM_IA,					// HMI吸气时间趋势
   DB_TREND_IHM_APNEA,				// HMI呼吸暂停趋势
   DB_TREND_IHM_PERCENT_CONTROLLED,	// HMI控制通气百分比趋势
   DB_TREND_IHM_PERCENT_TRIGGERED,		// HMI触发通气百分比趋势
   DB_TREND_IHM_SAVE_RTC_DAY,			// HMI保存RTC日期趋势
   DB_TREND_IHM_SAVE_RTC_MONTH,		// HMI保存RTC月份趋势
   DB_TREND_IHM_SAVE_RTC_YEAR,			// HMI保存RTC年份趋势
   end_of_db_trend_table				// 数据库趋势枚举结束标志
} e_DB_Trend;

/* Database list*/
typedef enum 
{
	ADJUST = 0,							// 调整数据库
	CONTROL,							// 控制数据库
	COMPUTE,							// 计算数据库
	VERSION,							// 版本数据库
	CONFIG,								// 配置数据库
	RTC,								// RTC（实时时钟）数据库
	ALARMS,							// 报警数据库
	POWER_SUPPLY,						// 电源数据库
	KEYBOARD,							// 键盘数据库
    USB,								// USB数据库
  	TREND,								// 趋势数据库
	CURRENT,							// 当前状态数据库
	REVISION,							// 修订数据库
	end_of_type_of_db_target			// 数据库类型枚举结束标志
} e_TYPE_OF_DB_TARGET;

/* Database operation */
typedef enum 
{
	READ = 0,							// 读取操作
	WRITE,								// 写入操作
	DECREASE,							// 递减操作
	INCREASE,							// 递增操作
    MIN,								// 获取最小值操作
    MAX,								// 获取最大值操作
    STEP,								// 步进操作
    READ_INFO,							// 读取信息操作
    WRITE_INFO							// 写入信息操作
} e_DATA_OPERATION;

/* Ventilation Modes */
typedef enum 
{
	VOL = 0,							// 容积控制模式
	PRES,								// 压力控制模式
	PSVT,								// 压力支持时间模式
	VSIMV,								// 容量控制SIMV模式
	PSIMV,								// 压力控制SIMV模式
	CPAP,								// 持续气道正压模式
  	nb_of_mode							// 模式数量（枚举结束标志）
} e_MODE_TYPES;

typedef enum
{
    TRIGGER_LEVEL_OFF = 0,				// 触发级别关闭
    TRIGGER_LEVEL_0P,					// 触发级别0P
    TRIGGER_LEVEL_1P,					// 触发级别1P
    TRIGGER_LEVEL_2,					// 触发级别2
    TRIGGER_LEVEL_3,					// 触发级别3
    TRIGGER_LEVEL_4,					// 触发级别4
    TRIGGER_LEVEL_5,					// 触发级别5
    nb_of_trigger_levels				// 触发级别数量（枚举结束标志）
} e_TRIGGER_LEVELS;

typedef enum
{
    TEST_STATE_NOT_RUN = 0,				// 测试未运行状态
    TEST_STATE_RUNNING,					// 测试运行中状态
    TEST_STATE_ABORTED,					// 测试中止状态
    TEST_STATE_PASS,					// 测试通过状态
    TEST_STATE_FAIL,					// 测试失败状态
    nb_of_test_states					// 测试状态数量（枚举结束标志）
} e_TEST_STATES;

/* SIMV States */
typedef enum 
{
	CAV_Cycle = 0,						// CAV循环（SIMV子模式）  
	CV_Cycle,							// CV循环（容量控制循环）		
	PSV_Cycle,							// PSV循环（压力支持循环）		
	CAP_Cycle,							// CAP循环（压力控制辅助循环）		
	CP_Cycle							// CP循环（持续压力循环）		
} e_VEN_SIMVCycle;

/* Supply States */
typedef enum 
{
	NONE = 0,							// 无电源
	AC,									// 交流电源
	DC,									// 直流电源
	BATTERY								// 电池电源
} e_SupplyInfo;  						// 电源信息枚举

/* RTC States */
typedef enum 
{
	NO_REQUEST = 0,						// 无RTC操作请求
	ADJUST_DATE,						// 调整日期请求
	ADJUST_HOUR							// 调整时间请求
} e_RTC_OPERATION;						// RTC操作枚举

/* Erase states */
typedef enum 
{
	ERASE_OK = 0,						// 擦除成功状态
	BAD_TOTAL_ERASE						// 完全擦除失败状态
} e_BadEraseState;						// 擦除状态枚举

/* Ramp states */
typedef enum 
{
	RAMP_DECELERATED = 0,				// 减速斜坡类型
	RAMP_RECTANGLE,						// 矩形斜坡类型
    RAMP_SINUS,							// 正弦斜坡类型
    nb_of_ramps							// 斜坡类型数量（枚举结束标志）
} e_RampType;							// 斜坡类型枚举

/* Control States */
typedef enum 
{
	NO_CONTROL = 0,						// 无控制状态
	CONTROL_SPEED,						// 速度控制状态
	CONTROL_PRESSURE,					// 压力控制状态
	CONTROL_PRESSURE_VALVE,				// 阀门压力控制状态
	CONTROL_PRESSURE_MAINT,				// 压力维持控制状态
	CONTROL_FLOW,						// 流量控制状态
	CONTROL_FLOW_EXH,					// 呼气流量控制状态
	CONTROL_FLOW_O2,					// 氧气流量控制状态
	CONTROL_FLOW_O2_MANUEL,				// 手动氧气流量控制状态
	CONTROL_PRESSURE_O2					// 氧气压力控制状态
} e_VEN_ControllerType;				// 通风控制器类型枚举

typedef enum 
{
	VEN_EXH_PLAT = 0,					// 呼气平台阶段
	VEN_INSP_RISE,						// 吸气上升阶段
	VEN_INSP_PLAT,						// 吸气平台阶段
	VEN_EXH_FALL						// 呼气下降阶段
} e_VEN_Controller_Phase;				// 通风控制器阶段枚举

/* Calibration States */
typedef enum 
{
	NO_CALIB = 0,						// 无校准状态
	SEGMENT_1,							// 校准段1        
	SEGMENT_2,							// 校准段2                                                             
	SEGMENT_3,							// 校准段3                                                               
	SEGMENT_4,							// 校准段4                                                                
	SEGMENT_5,							// 校准段5                                                                
	SEGMENT_6,							// 校准段6       
	SEGMENT_7,							// 校准段7
	SEGMENT_8,							// 校准段8  
	TEST_LIMITES_REQUEST,				// 测试极限请求状态 
	TEST_LIMITES_OK,					// 测试极限通过状态
	TEST_LIMITES_FALSE,					// 测试极限失败状态       
	AUTOCALIB_SEG_1,					// 自动校准段1    
	AUTOCALIB_SEG_2,					// 自动校准段2  
	AUTOCALIB_SEG_3,					// 自动校准段3  
	AUTOCALIB_SEG_4,					// 自动校准段4
	AUTOCALIB_SEG_5,					// 自动校准段5
	AUTOCALIB_SEG_6,					// 自动校准段6
	AUTOCALIB_SEG_7,					// 自动校准段7
	AUTOCALIB_SEG_8,					// 自动校准段8
	END_AUTOCALIB						// 自动校准结束状态
} e_CalibrationCommand;				// 校准命令枚举

// Types de calibration
typedef enum 
{
	SYS_PATIENT_PRESS_CALIB = 0,		// 患者压力系统校准
	SYS_VALVE_PRESS_CALIB,				// 阀门压力系统校准
	SYS_INSP_FLOW_CALIB,				// 吸气流量系统校准
	SYS_EXH_FLOW_CALIB,					// 呼气流量系统校准
	SYS_EXH_FLOW_VERIF,					// 呼气流量验证
	SYS_FIO2_CALIB,						// FIO2（吸氧浓度）系统校准
	SYS_O2_FLOW_CALIB,					// 氧气流量系统校准
	SYS_O2_PRESSURE_CALIB,				// 氧气压力系统校准
   end_of_sys_calib					// 系统校准类型结束标志
} e_CalibrationType;					// 校准类型枚举

/* States ventilation */
typedef enum 
{
	VEN_EXHALATION = 251,				// 呼气状态（固定值251）
	VEN_INSPIRATION_CONTROLED,			// 控制吸气状态
	VEN_INSPIRATION_TRIGGERED,			// 触发吸气状态
	VEN_VENTIL_DISABLE					// 通风禁用状态
} e_Ventil{insert\_element\_0\_}
以下是添加了中文注释的 `enum.h` 文件：

```c
/******************************************************************************/
/*																										*/
/* Project Number	: 	RB0505     			     		                       	  		*/
/*																										*/
/*----------------------------------------------------------------------------*/
/*                                                                 			  	*/
/* Filename	: enum.h	 	   				   					               		*/
/*                                                           				  		*/
/*----------------------------------------------------------------------------*/

/*----------------------------------------------------------------------------*/


/******************************************************************************/
/*%C Functionnal description : 	enum file declaration								*/
/*                                                            				  		*/
/******************************************************************************/
/*%I 	Input Parameter : 			None		       			                  	*/
/*%IO Input/Output Parameter :   None                                		  	*/
/*%O 	Output Parameter : 			None     	                				  		*/
/******************************************************************************/

#ifndef ENUM_H
#define ENUM_H

/******************************************************************************/
/*                                INCLUDE FILES		                          	*/
/******************************************************************************/

#include "Product.h"

/******************************************************************************/
/*                     ENUM DECLARATION    				                     	*/
/******************************************************************************/

typedef enum 
{
	LOGO_LEGENDAIR = 0,					// 传奇标志符号
	KEY_WHITE,							// 白色按键符号
	BAT,								// 电池符号
	BLACK_SQUARES,						// 黑色方块符号
	FREE_SQUARE,						// 空心方块符号
	KEY,								// 按键符号
	LOS,								// 锁定符号（可能表示锁定状态）
	BLACK_LOS,							// 黑色锁定符号
	LESS_OR_MORE,						// 加减符号（表示增加/减少）
	RAMPE1,								// 斜坡1符号（可能用于波形选择）
	RAMPE2,								// 斜坡2符号
	RISETIME1,							// 上升时间1符号
	RISETIME2,							// 上升时间2符号
	RISETIME3,							// 上升时间3符号
	RISETIME4,							// 上升时间4符号
	TRIGGER,							// 触发符号
	TRIGGERINV,							// 反向触发符号
	VENTIL,								// 通风符号（表示通风模式）
	LOCKS,								// 锁符号（多重锁定状态）
	PAUSE,								// 暂停符号
	VALVE_BLACK,						// 黑色阀门符号
	VALVE_WHITE,						// 白色阀门符号
	CADRE_WHITE_BG,						// 白色背景边框
	CADRE_WHITE_HD,						// 白色标题边框
	CADRE_BLACK_BG,						// 黑色背景边框
	CADRE_BLACK_HD,						// 黑色标题边框
	TRIANGLE_BLACK,						// 黑色三角形符号
	TRIANGLE_WHITE,						// 白色三角形符号
	FLECHE_GRAPH_HAUT,					// 图形向上箭头（用于图表导航）
	FLECHE_GRAPH_DROITE,				// 图形向右箭头
	CADRE_WHITE_HG,						// 白色左上边框
	CADRE_WHITE_BD,						// 白色右下边框
	CADRE_BLACK_HG,						// 黑色左上边框
	CADRE_BLACK_BD,						// 黑色右下边框
	BAT_INV,							// 反向电池符号（可能表示电池故障）
	CADRE_BLACK_BGw,					// 黑色背景窄边框（宽度调整）
	CADRE_BLACK_BDw,					// 黑色右下窄边框
	CADRE_BLACK_HGw,					// 黑色左上窄边框
	CADRE_BLACK_HDw,					// 黑色标题窄边框
	CADRE_WHITE_HGw,					// 白色左上窄边框
	CADRE_WHITE_HDw,					// 白色标题窄边框
	CADRE_WHITE_BDw,					// 白色右下窄边框
	CADRE_WHITE_BGw,					// 白色背景窄边框
	BELL_BLACK,							// 黑色铃铛符号（报警提示）
	ALARM_TRIANGLE_BLACK,				// 黑色报警三角形符号
	EQUAL,								// 等号符号
  	HEART,								// 心形符号（可能表示心率或生命体征）
	CADRE_WHITE_ALARM_HGw,				// 白色报警左上窄边框
	CADRE_WHITE_ALARM_HDw,				// 白色报警标题窄边框
	CADRE_WHITE_ALARM_BDw,				// 白色报警右下窄边框
	CADRE_WHITE_ALARM_BGw,				// 白色报警背景窄边框
	HEART_INVERSE_VIDEO,				// 反显心形符号（高亮显示）
	ALARM_TRIANGLE_BLACK_DOT,			// 带点的黑色报警三角形
	RAMPE3,								// 斜坡3符号
   LOGO_M2,							// M2型号标志
   LOGO_XL2,							// XL2型号标志
   LOGO_S2,							// S2型号标志
   LOGO_XL2_US,						// 美国版XL2型号标志
    /* ATTENTION - NE RIEN RAJOUTER AVANT CET ENUM 					*/
    /* SINON PLUS D'AFFICHAGE DE VERSION DANS LE SOFT DE TEST 	*/
	CHART_VERSION = 58,					// 图表版本号（固定值58）
	TRADEMARK,							// 商标符号
	COMPANY,							// 公司标志符号
	WHITE_SQUARE,						// 白色方块符号
  	WHITE_LOCK,							// 白色锁符号（解锁状态）
	NO									// 无符号（默认状态）
} e_SYMBOL;

/* Mettre à jour cette enum selon le nombre de langues sélectionnées
   ATTENTION :
   1- Le define NB_LANGUAGE (define.h) doit être cohérent avec l'enum ci-dessus !
   2- L'ordre de l'enum ci-dessus doit respecter l'ordre des tables dans HMI_Message.cpp !
*/
typedef enum
{
   HMI_LANG_CHINESE = 0,				// 中文
   HMI_LANG_DANISH,					// 丹麦语
   HMI_LANG_GERMAN,					// 德语
   HMI_LANG_ENGLISH,					// 英语
   HMI_LANG_ENGLISH_US,				// 美式英语
   HMI_LANG_SPANISH,					// 西班牙语
   HMI_LANG_FRENCH,					// 法语
   HMI_LANG_GREEK,					// 希腊语
   HMI_LANG_ITALIAN,					// 意大利语
   HMI_LANG_JAPANESE,				// 日语
   HMI_LANG_KOREAN,					// 韩语
   HMI_LANG_DUTCH,					// 荷兰语
   HMI_LANG_NORWISH,					// 挪威语
   HMI_LANG_POLISH,					// 波兰语
   HMI_LANG_PORTUGUESE,				// 葡萄牙语
   HMI_LANG_RUSSIAN,					// 俄语
   HMI_LANG_FINNISH,					// 芬兰语
   HMI_LANG_SWEDISH,					// 瑞典语
   HMI_LANG_TURKISH					// 土耳其语
} e_HMI_LANG;

#define HMI_LANG_LAST HMI_LANG_TURKISH	// 最后一个语言类型（土耳其语）

typedef enum
{
	TIMIN = 0,							// 最小吸气时间
	TIMAX,								// 最大吸气时间
	end_of_e_TI						// 吸气时间枚举结束标志
} e_TI;

typedef enum 
{
	ACTIVATED = 0,						// 激活状态（基础状态）
	// Etats des modes VC, VAC, VPC et VPAC
	EXHALATION,							// 呼气状态（适用于VC、VAC、VPC、VPAC模式）
	INSPIRATION,						// 吸气状态
	// Etats des modes AI et AI FR
	PSV_EXHALATION,						// PSV模式呼气状态（适用于AI和AI FR模式）	
	PSV_INSPIRATION, 					// PSV模式吸气状态
	CC_EXHALATION,						// 控制模式呼气状态（CC模式）	  
	CC_INSPIRATION,						// 控制模式吸气状态
	// Etats du mode VSIMV
	SIMV_VSIMV_EXHALATION, 				// VSIMV模式呼气状态
	SIMV_CAV_INSPIRATION,				// CAV模式吸气状态（VSIMV子模式）
	SIMV_PSV_INSPIRATION,				// PSV模式吸气状态（VSIMV子模式）
	SIMV_CV_EXHALATION,					// CV模式呼气状态（VSIMV子模式）
	SIMV_CV_INSPIRATION,				// CV模式吸气状态（VSIMV子模式）
	SIMV_VSIMV_EXHALATION_APNEA,		// VSIMV模式呼气暂停状态（呼吸暂停）
	SIMV_CV_INSPIRATION_APNEA,			// CV模式吸气暂停状态（呼吸暂停）
	// Etats du mode PSIMV
	SIMV_PSIMV_EXHALATION,				// PSIMV模式呼气状态
	SIMV_CAP_INSPIRATION,				// CAP模式吸气状态（PSIMV子模式）
	SIMV_CP_EXHALATION,					// CP模式呼气状态（PSIMV子模式）
	SIMV_CP_INSPIRATION,				// CP模式吸气状态（PSIMV子模式）
	SIMV_PSIMV_EXHALATION_APNEA,		// PSIMV模式呼气暂停状态（呼吸暂停）
	SIMV_CP_INSPIRATION_APNEA,			// CP模式吸气暂停状态（呼吸暂停）
 	// Etats du mode PPC  //****
	CPAP_EXHALATION,					// CPAP模式呼气状态（持续气道正压）		 //****
	CPAP_INSPIRATION					// CPAP模式吸气状态		 //****
} e_ActiveModeState;

/* Alarm priority */
typedef enum 
{
    /* (Technical) */
    /*%C Message technique, Pas de buzzer, Pas de led (VLP), Sans Néon */
    /*%C 技术信息，无蜂鸣器，无LED（VLP），无背光 */
	TEC = 0, 							// 技术信息（最低优先级）		
    /* (Without Priority) */   
    /*%C Pas de message, Pas de buzzer, Pas de led, Sans Néon */
    /*%C 无信息，无蜂鸣器，无LED，无背光 */
	WP,  								// 无优先级			
    /* (Very Low Priority) */
    /*%C Message, Pas de buzzer, Pas de Led, Sans Néon */
    /*%C 有信息，无蜂鸣器，无LED，无背光 */
	VLP, 								// 极低优先级			
    /* (Low Priority) */
    /*%C Message, Pas Buzzer, Led orange continue, Sans Néon */
    /*%C 有信息，无蜂鸣器，橙色常亮LED，无背光 */
	LP,   								// 低优先级		
    /* (Medium Priority) */
    /*%C Message, Buzzer moyen, Led orange clignotante, Avec Néon */    
    /*%C 有信息，中等蜂鸣器，橙色闪烁LED，有背光 */
   MPR,  								// 中等优先级		
    /* (High Priority) */
    /*%C Message, Buzzer rapide ,Led rouge clignotante ,Avec Néon */
    /*%C 有信息，快速蜂鸣器，红色闪烁LED，有背光 */
	HP,   								// 高优先级		
    /* (Very High Priority) */ 
    /*%C Message, Buzzer continu, Led rouge continue, Avec Néon */
    /*%C 有信息，持续蜂鸣器，红色常亮LED，有背光	*/
	VHP,								// 极高优先级			
    /* (Ultimate Alarm) */
    /*%C Pas de Message, Buzzer continu, Pas de Led rouge continue(Hard) */
    /*%C 无信息，持续蜂鸣器，无红色常亮LED（硬件级） */
	UA, 								// 终极报警			
    /* (Inhibited Alarm) */
    /*%C Message, Buzzer inhibe, led allumée en fonction du niveau d'alarme */
    /*%C 有信息，蜂鸣器禁用，LED根据报警级别点亮 */
	IA 								// 抑制报警			
} e_DB_ALARM_LEVEL_PRIORITY;

/* Alarm error*/
typedef enum
{
	NO_ERR_AL = 0,						// 无报警错误
	ERR_AL_DISCONNECTION,				// 断开连接错误
	ERR_AL_HIGH_PRESSURE,				// 高压报警
	ERR_AL_APNEA,						// 呼吸暂停报警
	ERR_AL_HIGH_VTI,					// 高吸气潮气量报警
	ERR_AL_LOW_VTI,						// 低吸气潮气量报警				 	
	ERR_AL_LOW_VTE,						// 低呼气潮气量报警
	ERR_AL_HIGH_VTE,					// 高呼气潮气量报警
	ERR_AL_HIGH_VM,						// 高分钟通气量报警
	ERR_AL_LOW_VM,						// 低分钟通气量报警
	ERR_AL_LOW_RATE,					// 低呼吸频率报警
	ERR_AL_HIGH_RATE,					// 高呼吸频率报警
	ERR_AL_POWER_SUPPLY_LOSS,			// 电源丢失报警
	ERR_AL_AC_POWER_FAIL,				// 交流电源故障
	ERR_AL_DC_POWER_FAIL,				// 直流电源故障
	ERR_AL_CHECK_SUPPLY,				// 检查电源报警
	ERR_AL_PERIODICAL_SIGNAL,			// 周期性信号错误
	ERR_AL_LOW_BATTERY,					// 电池电量低报警
	ERR_AL_END_OF_BATTERY,				// 电池耗尽报警
	ERR_AL_CHECK_BATTERY,				// 检查电池报警
	ERR_AL_NO_BATTERY,					// 无电池报警
	ERR_AL_CHECK_BUZZER,				// 检查蜂鸣器报警
	ERR_AL_BUZZER_BATTERY_LOW, 			// 蜂鸣器电池电量低故障 
 	ERR_AL_BUZZER_BATTERY_FAILURE, 		// 蜂鸣器电池故障 
 	ERR_AL_BUZZER_BATTERY_CHARGE_FAILURE, // 蜂鸣器电池充电故障 
	ERR_AL_TECHNICAL_PROBLEM,			// 技术问题报警
	ERR_AL_EEPROM_OUT_OF_RANGE,			// EEPROM超出范围错误
	ERR_AL_EEPROM_LOOSING_PARAM,		// EEPROM参数丢失错误
	ERR_AL_NEW_VERSION,					// 新版本可用报警
	ERR_AL_ERROR_VERSION,				// 版本错误报警
	ERR_AL_REVERSED_IE,					// 吸呼比反转错误
	ERR_AL_CHECK_PRESSURE,				// 检查压力报警
	ERR_AL_CHECK_PROXIMAL,				// 检查近端传感器报警
	ERR_AL_PROXI_DISCONNECTION,			// 近端传感器断开连接报警
	ERR_AL_NO_PROXIMAL,					// 无近端传感器报警
	ERR_AL_NO_VALVE_DETECTION,			// 无阀门检测报警
	ERR_AL_CHECK_VALVE,					// 检查阀门报警
	ERR_AL_CHECK_VOLUME,				// 检查容积报警
	ERR_AL_VALVE_LEAKAGE,				// 阀门泄漏报警
	ERR_AL_CHECK_REMOTE_ALARM,			// 检查远程报警
	ERR_AL_UNKNOW_BATTERY,				// 未知电池类型报警
	ERR_AL_CHECK_BATTERY_CHARGE,		// 检查电池充电报警
	ERR_AL_COOLING_FAN,					// 冷却风扇故障报警
	ERR_AL_AMBIENT_TEMP,				// 环境温度异常报警
	ERR_AL_BAT_TEMP,					// 电池温度异常报警
	ERR_AL_FAILURE_24V,					// 24V电源故障报警
	ERR_AL_SUPPLY_MEASURE,				// 电源测量错误报警
	ERR_AL_TURBINE_OVERHEAT,			// 涡轮过热报警
	ERR_AL_OCCLUSION,					// 堵塞报警
	ERR_AL_CPU_REFERENCE,				// CPU参考错误报警
	ERR_AL_CONTROLLED_CYCLES,			// 控制周期错误报警
	ERR_AL_CHECK_VALVE_PRESSURE,		// 检查阀门压力报警
	ERR_AL_CHECK_PIPE,					// 检查管道报警
	ERR_AL_LEAKAGE,						// 泄漏报警
	ERR_AL_CHECK_FIO2,					// 检查吸氧浓度报警
	ERR_AL_LOW_FIO2,					// 低吸氧浓度报警
	ERR_AL_HIGH_FIO2,					// 高吸氧浓度报警
	ERR_AL_NO_FIO2_SENSOR,				// 无FIO2传感器报警
	ERR_AL_CHECK_O2_SUPPLY,				// 检查氧气供应报警
	ERR_AL_MISSING_O2_SUPPLY,			// 氧气供应缺失报警
	ERR_AL_CHECK_O2,					// 检查氧气报警
	ERR_AL_O2_LEAKAGE,					// 氧气泄漏报警
	ERR_AL_BREATH_TIME_CYCLED,			// 呼吸时间循环错误报警
	ERR_AL_INSP_FLOW_FAILURE,			// 吸气流量故障报警
	ERR_AL_LEAK_OCCLUSION,				// 泄漏或堵塞报警
	ERR_AL_VOLUNTARY_STOP,				// 主动停止报警
	ERR_AL_NEEDED_FIO2_CALIB,			// 需要FIO2校准报警
	end_of_error_alarm_table				// 错误报警枚举结束标志
} e_ALARM_ERROR;

/* Alarm state */
typedef enum
{
	ALARM_FALSE = 0,					// 无报警状态
	ALARM_DETECTED,						// 报警检测到状态
	ALARM_TRUE,							// 报警激活状态
	ALARM_DISPLAYED,					// 报警显示状态
	ALARM_CANCELED,						// 报警取消状态
	end_of_alarms_state_table			// 报警状态枚举结束标志
} e_DB_ALARMS_STATE;

/* Alarm Indication state */
typedef enum
{
	ALARM_FALSE_STATE = 0,				// 无报警指示状态
	ALARM_DETECTED_STATE,				// 报警检测指示状态
   ALARM_INHIBITED_STATE,				// 报警抑制指示状态
	end_of_alarms_indication_state_table// 报警指示状态枚举结束标志
} e_DB_ALARMS_INDICATION_STATE;

/* Version base */
/* Do not modify the enum order */
typedef enum 
{
	VERSION_NUMBER_0 = 0,				// 版本号0
	VERSION_NUMBER_1,					// 版本号1
	VERSION_NUMBER_2,					// 版本号2
	VERSION_NUMBER_3,					// 版本号3
	SERIAL_NUMBER_1,					// 序列号第1部分
	SERIAL_NUMBER_2,					// 序列号第2部分
	SERIAL_NUMBER_3,					// 序列号第3部分
	SERIAL_NUMBER_4,					// 序列号第4部分
	SERIAL_NUMBER_5,					// 序列号第5部分
	SERIAL_NUMBER_6,					// 序列号第6部分
	end_of_db_version_table				// 数据库版本枚举结束标志
} e_DB_VERSION;

/* Trend base */
typedef enum
{
   DB_TREND_VENTIL_HOUR = 0,			// 每小时通风趋势
   DB_TREND_VENTIL_MIN,				// 每分钟通风趋势
   DB_TREND_AVG_VTI,					// 平均吸气潮气量趋势
   DB_TREND_AVG_VTE,					// 平均呼气潮气量趋势
   DB_TREND_AVG_VM,					// 平均分钟通气量趋势
   DB_TREND_AVG_FR,					// 平均呼吸频率趋势
   DB_TREND_LEAK_MODE,					// 泄漏模式趋势      
   DB_TREND_AVG_LEAK,					// 平均泄漏量趋势
   DB_TREND_AVG_PI,					// 平均吸气压力趋势
   DB_TREND_IA,						// 吸气时间趋势
   DB_TREND_APNEA,						// 呼吸暂停趋势
   DB_TREND_PERCENT_CONTROLLED,		// 控制通气百分比趋势
   DB_TREND_PERCENT_TRIGGERED,			// 触发通气百分比趋势
   DB_TREND_SAVE_RTC_DAY,				// 保存RTC日期趋势
   DB_TREND_SAVE_RTC_MONTH,			// 保存RTC月份趋势
   DB_TREND_SAVE_RTC_YEAR,				// 保存RTC年份趋势
   DB_TREND_SAVE_PC_HOUR,				// 保存PC小时趋势
   DB_TREND_SAVE_PC_MIN,				// 保存PC分钟趋势
   DB_TREND_NB_APNEA,					// 呼吸暂停次数趋势
   DB_TREND_APNEA_TIME,				// 呼吸暂停时间趋势
   DB_TREND_NB_CYCLE_COUNTER_MSB,		// 循环计数器MSB趋势
   DB_TREND_NB_CYCLE_COUNTER_LSB,		// 循环计数器LSB趋势
   DB_TREND_NB_CYCLE_TRIGERRED_MSB,	// 触发循环次数MSB趋势
   DB_TREND_NB_CYCLE_TRIGERRED_LSB,	// 触发循环次数LSB趋势
   DB_TREND_NB_CYCLE_CONTROLLED_MSB,	// 控制循环次数MSB趋势
   DB_TREND_NB_CYCLE_CONTROLLED_LSB,	// 控制循环次数LSB趋势
   DB_TREND_VENTIL_REPORT_UPD,			// 通风报告更新趋势
   DB_TREND_IHM_VENTIL_HOUR,			// HMI每小时通风趋势
   DB_TREND_IHM_VENTIL_MIN,			// HMI每分钟通风趋势
   DB_TREND_IHM_AVG_VTI,				// HMI平均吸气潮气量趋势
   DB_TREND_IHM_AVG_VTE,				// HMI平均呼气潮气量趋势
   DB_TREND_IHM_AVG_VM,				// HMI平均分钟通气量趋势
   DB_TREND_IHM_AVG_FR,				// HMI平均呼吸频率趋势
   DB_TREND_IHM_LEAK_MODE,			// HMI泄漏模式趋势      
   DB_TREND_IHM_AVG_LEAK,				// HMI平均泄漏量趋势
   DB_TREND_IHM_AVG_PI,				// HMI平均吸气压力趋势
   DB_TREND_IHM_IA,					// HMI吸气时间趋势
   DB_TREND_IHM_APNEA,				// HMI呼吸暂停趋势
   DB_TREND_IHM_PERCENT_CONTROLLED,	// HMI控制通气百分比趋势
   DB_TREND_IHM_PERCENT_TRIGGERED,		// HMI触发通气百分比趋势
   DB_TREND_IHM_SAVE_RTC_DAY,			// HMI保存RTC日期趋势
   DB_TREND_IHM_SAVE_RTC_MONTH,		// HMI保存RTC月份趋势
   DB_TREND_IHM_SAVE_RTC_YEAR,			// HMI保存RTC年份趋势
   end_of_db_trend_table				// 数据库趋势枚举结束标志
} e_DB_Trend;

/* Database list*/
typedef enum 
{
	ADJUST = 0,							// 调整数据库
	CONTROL,							// 控制数据库
	COMPUTE,							// 计算数据库
	VERSION,							// 版本数据库
	CONFIG,								// 配置数据库
	RTC,								// RTC（实时时钟）数据库
	ALARMS,							// 报警数据库
	POWER_SUPPLY,						// 电源数据库
	KEYBOARD,							// 键盘数据库
    USB,								// USB数据库
  	TREND,								// 趋势数据库
	CURRENT,							// 当前状态数据库
	REVISION,							// 修订数据库
	end_of_type_of_db_target			// 数据库类型枚举结束标志
} e_TYPE_OF_DB_TARGET;

/* Database operation */
typedef enum 
{
	READ = 0,							// 读取操作
	WRITE,								// 写入操作
	DECREASE,							// 递减操作
	INCREASE,							// 递增操作
    MIN,								// 获取最小值操作
    MAX,								// 获取最大值操作
    STEP,								// 步进操作
    READ_INFO,							// 读取信息操作
    WRITE_INFO							// 写入信息操作
} e_DATA_OPERATION;

/* Ventilation Modes */
typedef enum 
{
	VOL = 0,							// 容积控制模式
	PRES,								// 压力控制模式
	PSVT,								// 压力支持时间模式
	VSIMV,								// 容量控制SIMV模式
	PSIMV,								// 压力控制SIMV模式
	CPAP,								// 持续气道正压模式
  	nb_of_mode							// 模式数量（枚举结束标志）
} e_MODE_TYPES;

typedef enum
{
    TRIGGER_LEVEL_OFF = 0,				// 触发级别关闭
    TRIGGER_LEVEL_0P,					// 触发级别0P
    TRIGGER_LEVEL_1P,					// 触发级别1P
    TRIGGER_LEVEL_2,					// 触发级别2
    TRIGGER_LEVEL_3,					// 触发级别3
    TRIGGER_LEVEL_4,					// 触发级别4
    TRIGGER_LEVEL_5,					// 触发级别5
    nb_of_trigger_levels				// 触发级别数量（枚举结束标志）
} e_TRIGGER_LEVELS;

typedef enum
{
    TEST_STATE_NOT_RUN = 0,				// 测试未运行状态
    TEST_STATE_RUNNING,					// 测试运行中状态
    TEST_STATE_ABORTED,					// 测试中止状态
    TEST_STATE_PASS,					// 测试通过状态
    TEST_STATE_FAIL,					// 测试失败状态
    nb_of_test_states					// 测试状态数量（枚举结束标志）
} e_TEST_STATES;

/* SIMV States */
typedef enum 
{
	CAV_Cycle = 0,						// CAV循环（SIMV子模式）  
	CV_Cycle,							// CV循环（容量控制循环）		
	PSV_Cycle,							// PSV循环（压力支持循环）		
	CAP_Cycle,							// CAP循环（压力控制辅助循环）		
	CP_Cycle							// CP循环（持续压力循环）		
} e_VEN_SIMVCycle;

/* Supply States */
typedef enum 
{
	NONE = 0,							// 无电源
	AC,									// 交流电源
	DC,									// 直流电源
	BATTERY								// 电池电源
} e_SupplyInfo;  						// 电源信息枚举

/* RTC States */
typedef enum 
{
	NO_REQUEST = 0,						// 无RTC操作请求
	ADJUST_DATE,						// 调整日期请求
	ADJUST_HOUR							// 调整时间请求
} e_RTC_OPERATION;						// RTC操作枚举

/* Erase states */
typedef enum 
{
	ERASE_OK = 0,						// 擦除成功状态
	BAD_TOTAL_ERASE						// 完全擦除失败状态
} e_BadEraseState;						// 擦除状态枚举

/* Ramp states */
typedef enum 
{
	RAMP_DECELERATED = 0,				// 减速斜坡类型
	RAMP_RECTANGLE,						// 矩形斜坡类型
    RAMP_SINUS,							// 正弦斜坡类型
    nb_of_ramps							// 斜坡类型数量（枚举结束标志）
} e_RampType;							// 斜坡类型枚举

/* Control States */
typedef enum 
{
	NO_CONTROL = 0,						// 无控制状态
	CONTROL_SPEED,						// 速度控制状态
	CONTROL_PRESSURE,					// 压力控制状态
	CONTROL_PRESSURE_VALVE,				// 阀门压力控制状态
	CONTROL_PRESSURE_MAINT,				// 压力维持控制状态
	CONTROL_FLOW,						// 流量控制状态
	CONTROL_FLOW_EXH,					// 呼气流量控制状态
	CONTROL_FLOW_O2,					// 氧气流量控制状态
	CONTROL_FLOW_O2_MANUEL,				// 手动氧气流量控制状态
	CONTROL_PRESSURE_O2					// 氧气压力控制状态
} e_VEN_ControllerType;				// 通风控制器类型枚举

typedef enum 
{
	VEN_EXH_PLAT = 0,					// 呼气平台阶段
	VEN_INSP_RISE,						// 吸气上升阶段
	VEN_INSP_PLAT,						// 吸气平台阶段
	VEN_EXH_FALL						// 呼气下降阶段
} e_VEN_Controller_Phase;				// 通风控制器阶段枚举

/* Calibration States */
typedef enum 
{
	NO_CALIB = 0,						// 无校准状态
	SEGMENT_1,							// 校准段1        
	SEGMENT_2,							// 校准段2                                                             
	SEGMENT_3,							// 校准段3                                                               
	SEGMENT_4,							// 校准段4                                                                
	SEGMENT_5,							// 校准段5                                                                
	SEGMENT_6,							// 校准段6       
	SEGMENT_7,							// 校准段7
	SEGMENT_8,							// 校准段8  
	TEST_LIMITES_REQUEST,				// 测试极限请求状态 
	TEST_LIMITES_OK,					// 测试极限通过状态
	TEST_LIMITES_FALSE,					// 测试极限失败状态       
	AUTOCALIB_SEG_1,					// 自动校准段1    
	AUTOCALIB_SEG_2,					// 自动校准段2  
	AUTOCALIB_SEG_3,					// 自动校准段3  
	AUTOCALIB_SEG_4,					// 自动校准段4
	AUTOCALIB_SEG_5,					// 自动校准段5
	AUTOCALIB_SEG_6,					// 自动校准段6
	AUTOCALIB_SEG_7,					// 自动校准段7
	AUTOCALIB_SEG_8,					// 自动校准段8
	END_AUTOCALIB						// 自动校准结束状态
} e_CalibrationCommand;				// 校准命令枚举

// Types de calibration
typedef enum 
{
	SYS_PATIENT_PRESS_CALIB = 0,		// 患者压力系统校准
	SYS_VALVE_PRESS_CALIB,				// 阀门压力系统校准
	SYS_INSP_FLOW_CALIB,				// 吸气流量系统校准
	SYS_EXH_FLOW_CALIB,					// 呼气流量系统校准
	SYS_EXH_FLOW_VERIF,					// 呼气流量验证
	SYS_FIO2_CALIB,						// FIO2（吸氧浓度）系统校准
	SYS_O2_FLOW_CALIB,					// 氧气流量系统校准
	SYS_O2_PRESSURE_CALIB,				// 氧气压力系统校准
   end_of_sys_calib					// 系统校准类型结束标志
} e_CalibrationType;					// 校准类型枚举

/* States ventilation */
typedef enum 
{
	VEN_EXHALATION = 251,				// 呼气状态（固定值251）
	VEN_INSPIRATION_CONTROLED,			// 控制吸气状态
	VEN_INSPIRATION_TRIGGERED,			// 触发吸气状态
	VEN_VENTIL_DISABLE					// 通风禁用状态
} e_Ventil