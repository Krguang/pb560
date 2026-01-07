/******************************************************************************/
/*                                                                            */
/* ????  :  RB0505                                                      */
/*                                                                            */
/*----------------------------------------------------------------------------*/
/*                                                                            */
/* ???  : CYC_CpapCyclesMngt.c 														*/
/*                                                                            */
/*----------------------------------------------------------------------------*/

/*----------------------------------------------------------------------------*/


/******************************************************************************/
/*%C                     ???? :                            */
/*%C           ?????????CPAP??????????? 			            */
/*                                                                            */
/******************************************************************************/
/*%I ???? :  ?                                                  */
/*%IO ??/?? :    ?	                                                */
/*%O ???? : e_InspDetectType InspirationType????????                      */
/******************************************************************************/

/******************************************************************************/
/*                              ????		                           */
/******************************************************************************/

#include "typedef.h"
#include "enum.h"
#include "DB_Control.h"
#include "Ventilation_Datas.h"
#include "Ventilation_Cycles_Datas.h"
#include "CYC_CpapCyclesMngt.h"

/******************************************************************************/
/*                            ????                                   */
/******************************************************************************/
// ??????CPAP???????????
e_InspDetectType CYC_CpapCyclesMngt(void)
{
    // ????????????0
    UWORD16 TiMaxAuto = 0;
    // ???????????
    e_InspDetectType InspirationType = NO_INSP;
    // ????????????
    t_CYC_TiLimit Ti={0,0};

    /*%C ???????????????  */
    UWORD16 High_Pressure_Detected = DB_ControlRead(HIGH_PRESSURE_DETECTED_U16);

    // ??CPAP?????????????
    switch (CYC_ActiveModeState.Cpap)
    {
        /******************************************************************************/
        /*                          ????												*/
        /******************************************************************************/
        /*%C ? "CYC_ActiveModeState.Cpap" ????????     */
        /*%C ?????????? */
        case ACTIVATED :
            /*%C 		? "CYC_TeExpired" ? "CYC_TiExpired" ????????*/
            /*%C 		CYC_TiExpired = TRUE */
            /*%C 		CYC_TeExpired = FALSE  */
            CYC_TeExpired = FALSE;
            CYC_TiExpired = TRUE;
            /*%C  ???? "??" ?? */
            CYC_ActiveModeState.Cpap = CPAP_EXHALATION;
            /*%C  ?? "????" ???? */
            TIM_StartCounter(VEN_TE_COUNT);
            /*%C ??????? */
            CYC_Qmax = 0;
            break;


        /******************************************************************************/
        /*                         CPAP????										*/
        /******************************************************************************/
        /*%C ? "CYC_ActiveModeState.Cpap" ??CPAP??????     				*/
        case CPAP_EXHALATION :
            /*%C  ??????????????  					*/
            if (CYC_TriggerIDetection() == TRUE) 
            {
                /*%C 		??????????? */
                InspirationType =	TRIGGERED;
                /*%C 		? "CYC_TeExpired" ? "CYC_TiExpired" ????????*/
                /*%C 		CYC_TeExpired = TRUE */
                /*%C 		CYC_TiExpired = FALSE  */
                CYC_TeExpired = TRUE;
                CYC_TiExpired = FALSE;
                /*%C 		???? "PSV??" ?? */
                CYC_ActiveModeState.Cpap = CPAP_INSPIRATION;
            }
            else
            {
                /*%C 		???????????? */
                InspirationType = NO_INSP;
            }

            /*%C  ???????? */
            /*%C  ?? CYC_TeExpired == TRUE??  */
            if (CYC_TeExpired == TRUE)
            {										  
                /*%C  	?????????????????????????*/
                VEN_TiTeValueMesured.TeValCount = TIM_ReadCounterValue(VEN_TE_COUNT);
                /*%C 		?? "????" ???? */
                TIM_StartCounter(VEN_TI_COUNT);
                /*%C 		???????????????????? */
                DB_CopyMngt();
            }
            /*%C  ??????? */
            CYC_Qmax = 0;
            break;

        /******************************************************************************/
        /*                        CPAP????	   		   					*/
        /******************************************************************************/
        /*%C ? "CYC_ActiveModeState.Cpap" ??PSV??????     				*/
        case CPAP_INSPIRATION :

            /*%C  ?????????*/
            /*%C  ?? CYC_TiLimitsCompute ?????????????????? */
            Ti = CYC_TiLimitsCompute();
            /*%C  ???????????????? */
            /*%C  ?????????????*/
            /*%C  ?????????? */
            if (((CYC_TriggerEDetection() == TRUE)
            && (TIM_ReadCounterValue(VEN_TI_COUNT) >= Ti.TiMin))
            || (High_Pressure_Detected >= TRUE))
            {
                InspirationType = NO_INSP;
                /*%C 		?????????????????????????*/
                VEN_TiTeValueMesured.TiValCount = TIM_ReadCounterValue(VEN_TI_COUNT);
                /*%C 		?? "????" ???? */
                TIM_StartCounter(VEN_TE_COUNT);
                /*%C 		???????????? */
                InspirationType = NO_INSP;
                /*%C 		? "CYC_TeExpired" ? "CYC_TiExpired" ????????*/
                /*%C 		CYC_TiExpired = TRUE */
                /*%C 		CYC_TeExpired = FALSE  */
                CYC_TiExpired = TRUE;
                CYC_TeExpired = FALSE;
                /*%C 		???? "??" ?? */
                CYC_ActiveModeState.Cpap  = CPAP_EXHALATION;
            }
            break;


        /******************************************************************************/
        /*                         ????											*/
        /******************************************************************************/
        default:
            /*%C  ???? "CPAP??" ?? */
            CYC_ActiveModeState.Cpap  = CPAP_EXHALATION;
            /*%C  ???????????? */
            InspirationType = NO_INSP;
            /*%C  ??????? */
            CYC_Qmax = 0;
            break;
    }

    // ????????
    return (InspirationType);
}