/*
 * Buck8.h
 *
 * Code generation for model "Buck8".
 *
 * Model version              : 5.10
 * Simulink Coder version : 9.8 (R2022b) 13-May-2022
 * C source code generated on : Sun Aug 11 18:09:18 2024
 *
 * Target selection: grt.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Intel->x86-64 (Windows64)
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef RTW_HEADER_Buck8_h_
#define RTW_HEADER_Buck8_h_
#ifndef Buck8_COMMON_INCLUDES_
#define Buck8_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rtw_continuous.h"
#include "rtw_solver.h"
#include "rt_logging.h"
#endif                                 /* Buck8_COMMON_INCLUDES_ */

#include "Buck8_types.h"
#include <float.h>
#include <string.h>
#include <stddef.h>
#include "rt_nonfinite.h"

/* Macros for accessing real-time model data structure */
#ifndef rtmGetFinalTime
#define rtmGetFinalTime(rtm)           ((rtm)->Timing.tFinal)
#endif

#ifndef rtmGetRTWLogInfo
#define rtmGetRTWLogInfo(rtm)          ((rtm)->rtwLogInfo)
#endif

#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

#ifndef rtmGetStopRequested
#define rtmGetStopRequested(rtm)       ((rtm)->Timing.stopRequestedFlag)
#endif

#ifndef rtmSetStopRequested
#define rtmSetStopRequested(rtm, val)  ((rtm)->Timing.stopRequestedFlag = (val))
#endif

#ifndef rtmGetStopRequestedPtr
#define rtmGetStopRequestedPtr(rtm)    (&((rtm)->Timing.stopRequestedFlag))
#endif

#ifndef rtmGetT
#define rtmGetT(rtm)                   ((rtm)->Timing.taskTime0)
#endif

#ifndef rtmGetTFinal
#define rtmGetTFinal(rtm)              ((rtm)->Timing.tFinal)
#endif

#ifndef rtmGetTPtr
#define rtmGetTPtr(rtm)                (&(rtm)->Timing.taskTime0)
#endif

/* Block signals (default storage) */
typedef struct {
  real_T StateSpace_o1[15];            /* '<S50>/State-Space' */
  real_T StateSpace_o2[8];             /* '<S50>/State-Space' */
  real_T PulseGenerator1;              /* '<Root>/Pulse Generator1' */
  real_T DataTypeConversion;           /* '<S41>/Data Type Conversion' */
  real_T PulseGenerator2;              /* '<Root>/Pulse Generator2' */
  real_T DataTypeConversion_j;         /* '<S34>/Data Type Conversion' */
} B_Buck8_T;

/* Block states (default storage) for system '<Root>' */
typedef struct {
  real_T StateSpace_DSTATE[4];         /* '<S50>/State-Space' */
  struct {
    void *AS;
    void *BS;
    void *CS;
    void *DS;
    void *DX_COL;
    void *BD_COL;
    void *TMP1;
    void *TMP2;
    void *XTMP;
    void *SWITCH_STATUS;
    void *SWITCH_STATUS_INIT;
    void *SW_CHG;
    void *G_STATE;
    void *USWLAST;
    void *XKM12;
    void *XKP12;
    void *XLAST;
    void *ULAST;
    void *IDX_SW_CHG;
    void *Y_SWITCH;
    void *SWITCH_TYPES;
    void *IDX_OUT_SW;
    void *SWITCH_TOPO_SAVED_IDX;
    void *SWITCH_MAP;
  } StateSpace_PWORK;                  /* '<S50>/State-Space' */

  int32_T clockTickCounter;            /* '<Root>/Pulse Generator1' */
  int32_T clockTickCounter_m;          /* '<Root>/Pulse Generator2' */
  int_T StateSpace_IWORK[11];          /* '<S50>/State-Space' */
} DW_Buck8_T;

/* Parameters (default storage) */
struct P_Buck8_T_ {
  real_T U1_Amplitude;                 /* Mask Parameter: U1_Amplitude
                                        * Referenced by: '<S43>/DC'
                                        */
  real_T SwitchCurrents_Value[8];      /* Expression: zeros(8,1)
                                        * Referenced by: '<S52>/SwitchCurrents'
                                        */
  real_T StateSpace_AS_param[16];      /* Expression: S.A
                                        * Referenced by: '<S50>/State-Space'
                                        */
  real_T StateSpace_BS_param[36];      /* Expression: S.B
                                        * Referenced by: '<S50>/State-Space'
                                        */
  real_T StateSpace_CS_param[60];      /* Expression: S.C
                                        * Referenced by: '<S50>/State-Space'
                                        */
  real_T StateSpace_DS_param[135];     /* Expression: S.D
                                        * Referenced by: '<S50>/State-Space'
                                        */
  real_T StateSpace_X0_param[4];       /* Expression: S.x0
                                        * Referenced by: '<S50>/State-Space'
                                        */
  real_T donotdeletethisgain_Gain;     /* Expression: 1
                                        * Referenced by: '<S1>/do not delete this gain'
                                        */
  real_T donotdeletethisgain_Gain_c;   /* Expression: 1
                                        * Referenced by: '<S10>/do not delete this gain'
                                        */
  real_T PulseGenerator1_Amp;          /* Expression: 1
                                        * Referenced by: '<Root>/Pulse Generator1'
                                        */
  real_T PulseGenerator1_Period;   /* Computed Parameter: PulseGenerator1_Period
                                    * Referenced by: '<Root>/Pulse Generator1'
                                    */
  real_T PulseGenerator1_Duty;       /* Computed Parameter: PulseGenerator1_Duty
                                      * Referenced by: '<Root>/Pulse Generator1'
                                      */
  real_T PulseGenerator1_PhaseDelay;   /* Expression: 0
                                        * Referenced by: '<Root>/Pulse Generator1'
                                        */
  real_T PulseGenerator2_Amp;          /* Expression: 1
                                        * Referenced by: '<Root>/Pulse Generator2'
                                        */
  real_T PulseGenerator2_Period;   /* Computed Parameter: PulseGenerator2_Period
                                    * Referenced by: '<Root>/Pulse Generator2'
                                    */
  real_T PulseGenerator2_Duty;       /* Computed Parameter: PulseGenerator2_Duty
                                      * Referenced by: '<Root>/Pulse Generator2'
                                      */
  real_T PulseGenerator2_PhaseDelay;   /* Expression: 180
                                        * Referenced by: '<Root>/Pulse Generator2'
                                        */
  real_T donotdeletethisgain_Gain_m;   /* Expression: 1
                                        * Referenced by: '<S9>/do not delete this gain'
                                        */
  real_T donotdeletethisgain_Gain_d;   /* Expression: 1
                                        * Referenced by: '<S7>/do not delete this gain'
                                        */
  real_T donotdeletethisgain_Gain_b;   /* Expression: 1
                                        * Referenced by: '<S8>/do not delete this gain'
                                        */
  real_T donotdeletethisgain_Gain_h;   /* Expression: 1
                                        * Referenced by: '<S12>/do not delete this gain'
                                        */
};

/* Real-time Model Data Structure */
struct tag_RTM_Buck8_T {
  const char_T *errorStatus;
  RTWLogInfo *rtwLogInfo;

  /*
   * Timing:
   * The following substructure contains information regarding
   * the timing information for the model.
   */
  struct {
    time_T taskTime0;
    uint32_T clockTick0;
    uint32_T clockTickH0;
    time_T stepSize0;
    time_T tFinal;
    boolean_T stopRequestedFlag;
  } Timing;
};

/* Block parameters (default storage) */
extern P_Buck8_T Buck8_P;

/* Block signals (default storage) */
extern B_Buck8_T Buck8_B;

/* Block states (default storage) */
extern DW_Buck8_T Buck8_DW;

/* Model entry point functions */
extern void Buck8_initialize(void);
extern void Buck8_step(void);
extern void Buck8_terminate(void);

/* Real-time Model object */
extern RT_MODEL_Buck8_T *const Buck8_M;

/*-
 * The generated code includes comments that allow you to trace directly
 * back to the appropriate location in the model.  The basic format
 * is <system>/block_name, where system is the system number (uniquely
 * assigned by Simulink) and block_name is the name of the block.
 *
 * Use the MATLAB hilite_system command to trace the generated code back
 * to the model.  For example,
 *
 * hilite_system('<S3>')    - opens system 3
 * hilite_system('<S3>/Kp') - opens and selects block Kp which resides in S3
 *
 * Here is the system hierarchy for this model
 *
 * '<Root>' : 'Buck8'
 * '<S1>'   : 'Buck8/Current Measurement'
 * '<S2>'   : 'Buck8/Mosfet'
 * '<S3>'   : 'Buck8/Mosfet1'
 * '<S4>'   : 'Buck8/Mosfet2'
 * '<S5>'   : 'Buck8/Mosfet3'
 * '<S6>'   : 'Buck8/U1'
 * '<S7>'   : 'Buck8/Voltage Measurement1'
 * '<S8>'   : 'Buck8/Voltage Measurement2'
 * '<S9>'   : 'Buck8/Voltage Measurement3'
 * '<S10>'  : 'Buck8/Voltage Measurement4'
 * '<S11>'  : 'Buck8/Voltage Measurement5'
 * '<S12>'  : 'Buck8/Voltage Measurement7'
 * '<S13>'  : 'Buck8/powergui'
 * '<S14>'  : 'Buck8/Current Measurement/Model'
 * '<S15>'  : 'Buck8/Mosfet/Diode'
 * '<S16>'  : 'Buck8/Mosfet/Ideal Switch'
 * '<S17>'  : 'Buck8/Mosfet/Measurement list'
 * '<S18>'  : 'Buck8/Mosfet/Diode/Model'
 * '<S19>'  : 'Buck8/Mosfet/Diode/Model/Measurement list'
 * '<S20>'  : 'Buck8/Mosfet/Ideal Switch/Model'
 * '<S21>'  : 'Buck8/Mosfet/Ideal Switch/Model/Measurement list'
 * '<S22>'  : 'Buck8/Mosfet1/Diode'
 * '<S23>'  : 'Buck8/Mosfet1/Ideal Switch'
 * '<S24>'  : 'Buck8/Mosfet1/Measurement list'
 * '<S25>'  : 'Buck8/Mosfet1/Diode/Model'
 * '<S26>'  : 'Buck8/Mosfet1/Diode/Model/Measurement list'
 * '<S27>'  : 'Buck8/Mosfet1/Ideal Switch/Model'
 * '<S28>'  : 'Buck8/Mosfet1/Ideal Switch/Model/Measurement list'
 * '<S29>'  : 'Buck8/Mosfet2/Diode'
 * '<S30>'  : 'Buck8/Mosfet2/Ideal Switch'
 * '<S31>'  : 'Buck8/Mosfet2/Measurement list'
 * '<S32>'  : 'Buck8/Mosfet2/Diode/Model'
 * '<S33>'  : 'Buck8/Mosfet2/Diode/Model/Measurement list'
 * '<S34>'  : 'Buck8/Mosfet2/Ideal Switch/Model'
 * '<S35>'  : 'Buck8/Mosfet2/Ideal Switch/Model/Measurement list'
 * '<S36>'  : 'Buck8/Mosfet3/Diode'
 * '<S37>'  : 'Buck8/Mosfet3/Ideal Switch'
 * '<S38>'  : 'Buck8/Mosfet3/Measurement list'
 * '<S39>'  : 'Buck8/Mosfet3/Diode/Model'
 * '<S40>'  : 'Buck8/Mosfet3/Diode/Model/Measurement list'
 * '<S41>'  : 'Buck8/Mosfet3/Ideal Switch/Model'
 * '<S42>'  : 'Buck8/Mosfet3/Ideal Switch/Model/Measurement list'
 * '<S43>'  : 'Buck8/U1/Model'
 * '<S44>'  : 'Buck8/Voltage Measurement1/Model'
 * '<S45>'  : 'Buck8/Voltage Measurement2/Model'
 * '<S46>'  : 'Buck8/Voltage Measurement3/Model'
 * '<S47>'  : 'Buck8/Voltage Measurement4/Model'
 * '<S48>'  : 'Buck8/Voltage Measurement5/Model'
 * '<S49>'  : 'Buck8/Voltage Measurement7/Model'
 * '<S50>'  : 'Buck8/powergui/EquivalentModel1'
 * '<S51>'  : 'Buck8/powergui/EquivalentModel1/Gates'
 * '<S52>'  : 'Buck8/powergui/EquivalentModel1/Sources'
 * '<S53>'  : 'Buck8/powergui/EquivalentModel1/Status'
 * '<S54>'  : 'Buck8/powergui/EquivalentModel1/Yout'
 */
#endif                                 /* RTW_HEADER_Buck8_h_ */
