/******************************************************************************/
/*                                                                            */
/* 项目编号  :  RB0505                                                        */
/*                                                                            */
/*----------------------------------------------------------------------------*/
/*                                                                            */
/* 文件名    : Ventilation_Datas.h                                            */
/* 功能      : 通风控制数据声明头文件（定义通风系统相关常量、结构体及全局变量）    */
/*                                                                            */
/*----------------------------------------------------------------------------*/


/******************************************************************************/
/*%C                     功能描述 :                                            */
/*%C  声明通风控制功能所需的数据（常量、结构体、全局变量及外部变量）             */
/*                                                                            */
/*%I 输入参数 : 无                                                           */
/*%IO 输入/输出参数 : 无                                                     */
/*%O 输出参数 : 无                                                           */
/******************************************************************************/


#ifndef VENTILATION_DATAS_H         // 防止头文件重复包含的保护宏
#define VENTILATION_DATAS_H         // 定义头文件名称

#include "enum.h"                  // 包含自定义枚举类型头文件（用于控制器类型、阶段等枚举定义）


/******************************************************************************/
/*                           常量定义区                                        */
/******************************************************************************/
#define cPVALVE_MEASURE_NUMBER           10         // 阀门压力测量数据的存储次数（数组长度）
#define cFLEAK_MEASURE_NUMBER            10         // 泄漏流量测量数据的存储次数（数组长度）
#define cPEP_MEASURE_NUMBER               10         // 呼气末正压（PEP）测量数据的存储次数（数组长度）
#define cPERIOD_OF_VEN_COMPUTE_CALL        10UL       // 通风计算模块的调用周期（单位：毫秒或系统时间单位）

#define cVEN_COMMAND_QLEAK_DB_DEF         9800UL     // 泄漏流量数据库默认命令值（可能用于初始化或默认配置）
#define cVEN_COMMAND_QLEAK_SB_DEF        10700UL     // 泄漏流量设置默认命令值（不同场景下的默认配置）
#define cVEN_COMMAND_VALVE_DEF           2000UL     // 阀门控制默认命令值（初始控制信号）
#define cPLATEAU_TABLES_LENGHT            70         // 平台期数据表格长度（用于存储压力/流量等波形数据）
#define cSTABILITY_CONDITION_POS          5          // 稳定性条件正阈值（用于判断系统状态是否稳定）
#define cSTABILITY_CONDITION_NEG          -5         // 稳定性条件负阈值（用于判断系统状态是否稳定）


/******************************************************************************/
/*                           结构体声明区                                      */
/******************************************************************************/

// 吸气/呼气时间计数值结构体
typedef struct
{
    UWORD16 TiValCount;            // 吸气时间计数值（无符号16位整数，可能用于周期计算）
    UWORD16 TeValCount;            // 呼气时间计数值（无符号16位整数，可能用于周期计算）
} t_VEN_TiTeValueMesured;

// 通风测量值汇总结构体（包含累计值、峰值及数组存储的测量数据）
typedef struct
{
    SWORD32 CumulVti;              // 累计吸气潮气量（有符号32位整数，单位：mL）
    SWORD32 CumulVte;              // 累计呼气潮气量（有符号32位整数，单位：mL）
    SWORD32 CumulVteInsp;          // 吸气阶段累计呼气量（可能用于泄漏检测或流量分析）
    SWORD32 CumulVtiExh;           // 呼气阶段累计吸气量（可能用于异常检测）
    SWORD16 PiMax;                 // 最大吸气压力（有符号16位整数，单位：cmH?O或Pa）
    SWORD16 LpfPiMax;              // 低通滤波后的最大吸气压力（平滑处理后的值）
    SWORD32 CumulPi;               // 累计吸气压力（用于积分计算或趋势分析）
    SWORD16 MesurePep[cPEP_MEASURE_NUMBER];  // 呼气末正压测量值数组（存储最近多次测量值）
    SWORD16 MeasurePvalve[cPVALVE_MEASURE_NUMBER]; // 阀门压力测量值数组
    SWORD16 MeasureFlowLeak[cFLEAK_MEASURE_NUMBER]; // 泄漏流量测量值数组
    SWORD32 CumulVtWob;            // 累计呼吸功（用于评估患者呼吸努力程度）
    SWORD16 PValveMax;             // 阀门压力最大值（记录历史峰值）
    SWORD32 CumulValveCurrent;     // 累计阀门电流（用于功耗分析或硬件监控）
} t_VEN_MeasuredValues;

// SIMV模式压力支持结束条件结构体（存储结束类型和定时器ID）
typedef struct
{
    UWORD16 EndType;               // 结束类型（如时间触发、流量触发等，通过枚举值定义）
    UWORD16 TimerId;               // 定时器ID（关联到具体的计时模块）
} t_VEN_SIMV_PS_End;

#ifdef DECLARATION_VENTILATION_DATAS  // 当定义此宏时，进行变量定义（用于当前文件实现）

/******************************************************************************/
/*                           变量定义区                                        */
/******************************************************************************/
UWORD16 VEN_CptCumulValveCurrent = 0;        // 阀门电流累计计数器（无符号16位整数）
SWORD32 VEN_IntegralBlower = 0;              // 鼓风机积分控制值（有符号32位整数，用于闭环控制）
SWORD32 VEN_IntegralValve = 0;               // 阀门积分控制值（有符号32位整数，用于闭环控制）

e_VEN_ControllerType VEN_ControllerType = CONTROL_PRESSURE;  // 控制器类型（默认压力控制模式）

UWORD16 AdjustMode = PRES;                    // 调节模式（默认压力模式，PRES为压力模式枚举值）
UWORD16 ChangeMode = FALSE;                   // 模式切换标志（FALSE表示未切换）
UWORD16 VentilAuthorization = FALSE;          // 通风授权标志（控制功能是否启用）
UWORD16 AdjustApnea = 0;                      // 呼吸暂停调节参数（初始值为0）

e_VEN_SIMVCycle VEN_SIMVCycle = CAV_Cycle;     // SIMV循环类型（默认容量控制-辅助通气模式）

/* 吸气/呼气时间计算计数器（初始值均为1000，可能代表时间计数单位） */
t_VEN_TiTeValueMesured VEN_TiTeValueMesured = {1000, 1000};

/* 初始化最大压力值（10单位，加2 mbar防止首次呼气末正压为零） */
t_VEN_MeasuredValues VEN_MeasuredValues = {100,0,0,0,0,0,0,{0},{},{},0,0};

e_VEN_Controller_Phase VEN_Controller_Phase = VEN_EXH_PLAT;  // 当前控制阶段（默认呼气平台期）

/* 吸气上升自适应参数（比例积分控制参数Kp、Ki的百分比表示） */
SWORD32 VEN_PerCentRisePI = 0;               // 比例参数百分比
SWORD32 VEN_PerCentRiseQI = 0;               // 积分参数百分比

/* 冲洗流量闭环控制命令（目标流量及当前命令值，带饱和限制） */
SWORD32 VEN_CommandFlow = 0;                 // 当前流量控制命令
SWORD32 VEN_TargetFlow = 0;                  // 目标流量值
UWORD16 VEN_ValveCurrentSat = 0;             // 阀门电流饱和值（无符号16位整数）
UWORD16 VEN_FlowNegSat = 0;                  // 负流量饱和值（无符号16位整数）

/* 泄漏测量相关变量（平均泄漏系数、样本大小、测量值及校正值） */
double VEN_LeakFlowFactorAverage = 0;         // 平均泄漏流量系数（用于潮气量校正）
UWORD16 VEN_Qee_SampleSize = 0;              // 呼气末流量样本大小（无符号16位整数）
SWORD16 VEN_FleakMeasured = 0;               // 实测泄漏流量（有符号16位整数，单位：mL/s）
SWORD16 VEN_MemoFleakMeasured = 0;           // 记忆泄漏流量（前一次测量值）
double VEN_LeakVtiCorrection = 0;            // 吸气潮气量泄漏校正值（双精度）
double VEN_LeakVteCorrection = 0;            // 呼气潮气量泄漏校正值（双精度）

/* 自适应测量变量（最大呼气流量、阀门打开时间临时值） */
SWORD16 VEN_ExhalFlowMaxMeasured = 0;        // 实测最大呼气流量（有符号16位整数）
SWORD32 VEN_TempRiseOpenValve = 0;           // 阀门打开上升时间临时值（有符号32位整数）

// 信号分析变量（上升/下降沿检测标志、互斥锁标志）
UWORD16 VEN_TRiseIncrem = FALSE;             // 上升沿递增标志（判断信号上升沿）
UWORD16 VEN_TRiseDecrem = FALSE;             // 下降沿递减标志（判断信号下降沿）
UWORD16 VEN_MutexSignal1 = FALSE;            // 信号互斥锁1（防止竞态条件）
UWORD16 VEN_MutexSignal2 = FALSE;            // 信号互斥锁2
UWORD16 VEN_MutexSignal3 = FALSE;            // 信号互斥锁3

/* 最小呼气末正压测量值（初始值1000，对应100 cmH?O，单位转换因子10） */
SWORD16 VEN_PeMin = 1000;                    // 最小PEEP值（有符号16位整数）
UWORD16 VEN_TRise_Rebond = 0;                // 上升反弹计数器（无符号16位整数）

/* 吸气流量测量值（在流量控制模块中更新，单位：mL） */
SWORD16 VEN_Vti = 500;                       // 实测吸气潮气量（有符号16位整数）

/* 吸气上升压力设定点（单位：cmH?O或系统压力单位，默认150） */
UWORD16 VEN_Rise_Pi_Set_Point = 150;         // 上升压力设定点（无符号16位整数）

/* 实测呼气末正压（实时测量的PEP值，单位：cmH?O） */
SWORD16 VEN_PepMeasured = 0;                 // 实测PEP值（有符号16位整数）

/* 吸气流量设定点（目标吸气流量，单位：mL/s，默认200） */
UWORD16 VEN_Qi_Set_Point = 200;              // 吸气流量设定点（无符号16位整数）

/* 呼吸周期标志（前三次循环标志，用于初始化或特殊处理） */
UWORD16 VEN_FirstCycle = FALSE;              // 第一周期标志
UWORD16 VEN_SecondCycle = FALSE;             // 第二周期标志
UWORD16 VEN_ThirdCycle = FALSE;              // 第三周期标志

/* 非自愿停止标志（设备或患者导致的意外停止） */
UWORD16 VEN_UnvolontaryStop = FALSE;        // 非自愿停止标志（FALSE表示未停止）

UWORD16 VEN_TeFall = 0;                      // 呼气下降时间（无符号16位整数，用于时间控制）

UWORD16 VEN_PressureUpStep = cMIN_STEP;      // 压力上升步长（最小步长，来自宏定义）
UWORD16 VEN_PressureDownStep = cMIN_STEP;    // 压力下降步长（最小步长，来自宏定义）

// 最大吸气压力（单位：cmH?O，初始值100，防止过高压力）
SWORD16 VEN_PMax = 100;                     // 最大吸气压力（有符号16位整数）

/* 非自愿停止后蜂鸣器启动标志（默认启动，提示用户异常） */
UWORD16 VEN_StartBip = TRUE;                 // 启动蜂鸣标志（TRUE表示启用）

/* 叹息检测标志（检测到患者深呼吸或设备强制叹息） */
UWORD16 VEN_SighDetected = FALSE;            // 叹息检测标志（FALSE表示未检测到）

/* 氧气调节授权标志（控制氧气浓度调节功能是否启用） */
UWORD16 VEN_AuthorizationRegulO2 = FALSE;     // 氧气调节授权（FALSE表示未授权）
UWORD16 VEN_LaunchCalibO2 = FALSE;           // 启动氧气校准（FALSE表示未启动）
SWORD32 VEN_IntegralValveO2 = 0;             // 氧气阀门积分控制值（有符号32位整数）

UWORD16 VEN_TrigExpDetected = FALSE;         // 呼气触发检测标志（FALSE表示未检测到）
UWORD16 VEN_InitValve = FALSE;               // 阀门初始化标志（FALSE表示未初始化）
UWORD16 VEN_CpapFirstCycle = FALSE;          // CPAP模式第一周期标志（用于初始配置）

/* 流量测量极值（最小/最大流量，临时值用于动态调整） */
SWORD32 VEN_MeasureQinspMin = 0;            // 实测最小吸气流量（有符号32位整数）
SWORD32 VEN_MeasureQinspMax = 0;            // 实测最大吸气流量（有符号32位整数）
SWORD32 VEN_TemporaryMeasureQinspMin = 2000; // 临时最小吸气流量（初始高阈值）
SWORD32 VEN_TemporaryMeasureQinspMax = -300; // 临时最大吸气流量（初始低阈值）
SWORD16 VEN_MutexReadjust = FALSE;           // 重新调整互斥锁（防止并发调整）

/* CPAP模式累计流量（用于持续气道正压通气的累计潮气量计算） */
SWORD32 VEN_CumulVtiCpap = 0;               // CPAP累计吸气潮气量（有符号32位整数）
UWORD16 VEN_CumulFlowCounter = 0;           // 流量累计计数器（无符号16位整数）

SWORD32 VEN_PreviousAverageFlow = 5;         // 前一次平均流量（用于趋势分析）
SWORD32 VEN_PreviousMeasureQinsp = 0;        // 前一次实测吸气流量（用于差值计算）
UWORD16 VEN_PtrMesureFlowPress = 0;          // 流量压力测量指针（数组索引）
UWORD16 VEN_PtrLeakFlowFactor = 0;           // 泄漏流量系数指针（数组索引）
UWORD16 VEN_LeakFactorCptValues = 0;         // 泄漏系数计数次数（无符号16位整数）

UWORD16 VEN_Mutex_High_Pressure = FALSE;     // 高压互斥锁（防止高压状态下的误操作）
UWORD16 VEN_MutexTimerReadjust = FALSE;      // 定时器重新调整互斥锁

/* SIMV循环历史记录（存储最近6次循环的结束条件和定时器ID） */
UWORD16 VEN_SIMV_Cycle_History[6];           // SIMV循环历史数组
t_VEN_SIMV_PS_End VEN_SIMV_PS_End[6] = {      // SIMV结束条件数组初始化
    {0, VEN_END_COUNT0},                      // 第一个元素：结束类型0，定时器ID0
    {0, VEN_END_COUNT1},                      // 第二个元素：结束类型0，定时器ID1
    {0, VEN_END_COUNT2},                      // 后续元素类似，初始化默认结束条件
    {0, VEN_END_COUNT3},
    {0, VEN_END_COUNT4},
    {0, VEN_END_COUNT5}
};
SWORD32 VEN_MesureFlowQinsp[cPLATEAU_TABLES_LENGHT];  // 平台期吸气流量测量数组
SWORD32 VEN_MesureFlowQexh[cPLATEAU_TABLES_LENGHT];   // 平台期呼气流量测量数组
SWORD32 VEN_MesurePressure[cPLATEAU_TABLES_LENGHT];    // 平台期压力测量数组

UWORD16 VEN_Disconnexion_Flag = FALSE;       // 电路断开标志（FALSE表示连接正常）

UWORD16 VEN_VentilationStart = FALSE;        // 通风启动标志（FALSE表示未启动）
UWORD16 VEN_MutexVanneO2 = FALSE;            // 氧气阀门互斥锁（防止多线程冲突）
UWORD16 VEN_Synchro_Reset_Alarms = FALSE;    // 报警同步复位标志（FALSE表示未复位）

// 存储电路断开的低压限值（用于检测患者回路是否断开）
SWORD32 VEN_CircuitDisconnectLowPressLimit = 0;  // 低压限值（有符号32位整数）

// 患者努力检测变量（负流量计数器及检测标志）
UWORD16 VEN_NegativeFlowCounter = 0;        // 负流量计数器（达到MAX时触发检测）
UWORD16 VEN_DetectedNegativeFlow = FALSE;    // 负流量检测标志（TRUE表示检测到患者吸气努力）
const UWORD16 MAX_NEGATIVE_FLOW_COUNTER = 5;  // 最大负流量计数（代表50ms，单位时间计数）

// 确保呼气潮气量数据已更新的标志（用于SEC_CheckValve函数）
UWORD16 VEN_IsVtiExhUpdated = FALSE;         // 呼气潮气量更新标志（FALSE表示未更新）

#else  // 未定义DECLARATION_VENTILATION_DATAS时，进行外部变量声明（供其他文件使用）

/******************************************************************************/
/*                       外部变量声明区                                        */
/******************************************************************************/
extern UWORD16 VEN_CptCumulValveCurrent;      // 阀门电流累计计数器（外部声明）
extern SWORD32 VEN_IntegralBlower;            // 鼓风机积分控制值（外部声明）
extern SWORD32 VEN_IntegralValve;             // 阀门积分控制值（外部声明）

extern e_VEN_SIMVCycle VEN_SIMVCycle;         // SIMV循环类型（外部声明）

extern UWORD16 AdjustMode;                    // 调节模式（外部声明）
extern UWORD16 ChangeMode;                    // 模式切换标志（外部声明）
extern UWORD16 VentilAuthorization;           // 通风授权标志（外部声明）
extern UWORD16 AdjustApnea;                   // 呼吸暂停调节参数（外部声明）

// 当前循环呼气下降时间（外部声明，法语注释翻译：当前循环呼气下降时间）
extern UWORD16 VEN_TeFall;                   

// 当前控制阶段（外部声明，法语注释翻译：当前调节阶段）
extern e_VEN_Controller_Phase VEN_Controller_Phase;

// 调节步长（外部声明，法语注释翻译：调节指令）
extern UWORD16 VEN_PressureUpStep;            // 压力上升步长
extern UWORD16 VEN_PressureDownStep;          // 压力下降步长

// 最大吸气压力（外部声明，法语注释翻译：吸气最大压力）
extern SWORD16 VEN_PMax;                      

// 冲洗流量开环命令（外部声明，法语注释翻译：冲洗流量开环命令）
extern SWORD32 VEN_CommandFlow;               // 当前流量控制命令
extern SWORD32 VEN_TargetFlow;                // 目标流量值
extern UWORD16 VEN_ValveCurrentSat;           // 阀门电流饱和值
extern UWORD16 VEN_FlowNegSat;                // 负流量饱和值

/* 吸气上升自适应参数（外部声明，法语注释翻译：吸气上升自适应参数（Kp, Ki） */
extern SWORD32 VEN_PerCentRisePI;             
extern SWORD32 VEN_PerCentRiseQI;             

// 测量值结构体（外部声明，法语注释翻译：测量值（累计Vti, 累计Vte, PiMax, MesurePep, MeasurePvalve））
extern t_VEN_MeasuredValues VEN_MeasuredValues;

// 控制器类型（外部声明，法语注释翻译：生成的调节类型（压力或流量））
extern e_VEN_ControllerType VEN_ControllerType;

// 吸气/呼气时间计数值（外部声明）
extern t_VEN_TiTeValueMesured VEN_TiTeValueMesured;

/* 泄漏测量相关变量（外部声明） */
extern double VEN_LeakFlowFactorAverage;      
extern UWORD16 VEN_Qee_SampleSize;             
extern SWORD16 VEN_FleakMeasured;             
extern SWORD16 VEN_MemoFleakMeasured;         
extern double VEN_LeakVtiCorrection;          
extern double VEN_LeakVteCorrection;          

/* 自适应测量变量（外部声明） */
extern SWORD16 VEN_ExhalFlowMaxMeasured;       
extern SWORD32 VEN_TempRiseOpenValve;         

/* 信号分析变量（外部声明） */
extern UWORD16 VEN_TRiseIncrem;              
extern UWORD16 VEN_TRiseDecrem;              
extern UWORD16 VEN_MutexSignal1;             
extern UWORD16 VEN_MutexSignal2;             
extern UWORD16 VEN_MutexSignal3;             

/* 最小PEEP及相关变量（外部声明） */
extern SWORD16 VEN_PeMin;                     
extern UWORD16 VEN_TRise_Rebond;              

/* 吸气相关测量值和设定点（外部声明） */
extern SWORD16 VEN_Vti;                       
extern UWORD16 VEN_Rise_Pi_Set_Point;         
extern SWORD16 VEN_PepMeasured;               
extern UWORD16 VEN_Qi_Set_Point;              

/* 周期标志及停止标志（外部声明） */
extern UWORD16 VEN_FirstCycle;               
extern UWORD16 VEN_SecondCycle;              
extern UWORD16 VEN_ThirdCycle;               
extern UWORD16 VEN_UnvolontaryStop;          

/* 报警和状态标志（外部声明） */
extern UWORD16 VEN_StartBip;                 
extern UWORD16 VEN_SighDetected;             
extern UWORD16 VEN_AuthorizationRegulO2;      
extern UWORD16 VEN_LaunchCalibO2;             
extern SWORD32 VEN_IntegralValveO2;           

extern UWORD16 VEN_TrigExpDetected;          
extern UWORD16 VEN_InitValve;                
extern UWORD16 VEN_CpapFirstCycle;           

/* 流量极值和控制变量（外部声明） */
extern SWORD32 VEN_MeasureQinspMin;           
extern SWORD32 VEN_MeasureQinspMax;           
extern SWORD32 VEN_TemporaryMeasureQinspMin;  
extern SWORD32 VEN_TemporaryMeasureQinspMax;  
extern SWORD16 VEN_MutexReadjust;             

/* CPAP模式累计变量（外部声明） */
extern SWORD32 VEN_CumulVtiCpap;              
extern UWORD16 VEN_CumulFlowCounter;         

extern SWORD32 VEN_PreviousAverageFlow;       
extern SWORD32 VEN_PreviousMeasureQinsp;      
extern UWORD16 VEN_PtrMesureFlowPress;        
extern UWORD16 VEN_PtrLeakFlowFactor;         
extern UWORD16 VEN_LeakFactorCptValues;       

extern UWORD16 VEN_MutexTimerReadjust;        
extern UWORD16 VEN_Mutex_High_Pressure;       

/* SIMV历史记录和平台期数据（外部声明） */
extern UWORD16 VEN_SIMV_Cycle_History[6];     
extern t_VEN_SIMV_PS_End VEN_SIMV_PS_End[6]; 
extern SWORD32 VEN_MesureFlowQinsp[];         
extern SWORD32 VEN_MesureFlowQexh[];          
extern SWORD32 VEN_MesurePressure[];          

extern UWORD16 VEN_Disconnexion_Flag;         
extern UWORD16 VEN_VentilationStart;          
extern UWORD16 VEN_MutexVanneO2;              
extern UWORD16 VEN_Synchro_Reset_Alarms;      

// 电路断开低压限值（外部声明）
extern SWORD32 VEN_CircuitDisconnectLowPressLimit;  

// 患者努力检测变量（外部声明）
extern UWORD16 VEN_DetectedNegativeFlow;       
extern UWORD16 VEN_NegativeFlowCounter;       
extern const UWORD16 MAX_NEGATIVE_FLOW_COUNTER;  

// 呼气潮气量更新标志（外部声明）
extern UWORD16 VEN_IsVtiExhUpdated;           

#endif  // 结束条件编译

#endif  // 结束头文件保护符