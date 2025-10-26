/*
 * Buck8.c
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

#include "Buck8.h"
#include "rtwtypes.h"
#include "Buck8_private.h"
#include <string.h>
#include "rt_nonfinite.h"

/* Block signals (default storage) */
B_Buck8_T Buck8_B;

/* Block states (default storage) */
DW_Buck8_T Buck8_DW;

/* Real-time model */
static RT_MODEL_Buck8_T Buck8_M_;
RT_MODEL_Buck8_T *const Buck8_M = &Buck8_M_;

/* Model step function */
void Buck8_step(void)
{
  real_T rtb_donotdeletethisgain;
  real_T rtb_donotdeletethisgain_j;

  /* S-Function (sfun_spssw_discc): '<S50>/State-Space' incorporates:
   *  Constant: '<S43>/DC'
   *  Constant: '<S52>/SwitchCurrents'
   */

  /* S-Function block: <S50>/State-Space */
  {
    real_T accum;

    /* Circuit has switches */
    int_T *switch_status = (int_T*) Buck8_DW.StateSpace_PWORK.SWITCH_STATUS;
    int_T *switch_status_init = (int_T*)
      Buck8_DW.StateSpace_PWORK.SWITCH_STATUS_INIT;
    int_T *SwitchChange = (int_T*) Buck8_DW.StateSpace_PWORK.SW_CHG;
    int_T *gState = (int_T*) Buck8_DW.StateSpace_PWORK.G_STATE;
    real_T *yswitch = (real_T*)Buck8_DW.StateSpace_PWORK.Y_SWITCH;
    int_T *switchTypes = (int_T*) Buck8_DW.StateSpace_PWORK.SWITCH_TYPES;
    int_T *idxOutSw = (int_T*) Buck8_DW.StateSpace_PWORK.IDX_OUT_SW;
    real_T *DxCol = (real_T*)Buck8_DW.StateSpace_PWORK.DX_COL;
    real_T *tmp2 = (real_T*)Buck8_DW.StateSpace_PWORK.TMP2;
    real_T *BDcol = (real_T*)Buck8_DW.StateSpace_PWORK.BD_COL;
    real_T *tmp1 = (real_T*)Buck8_DW.StateSpace_PWORK.TMP1;
    real_T *uswlast = (real_T*)Buck8_DW.StateSpace_PWORK.USWLAST;
    int_T newState;
    int_T swChanged = 0;
    int loopsToDo = 20;
    real_T temp;

    /* keep an initial copy of switch_status*/
    memcpy(switch_status_init, switch_status, 8 * sizeof(int_T));
    memcpy(uswlast, &Buck8_B.StateSpace_o1[0], 8*sizeof(real_T));
    do {
      if (loopsToDo == 1) {            /* Need to reset some variables: */
        swChanged = 0;

        /* return to the original switch status*/
        {
          int_T i1;
          for (i1=0; i1 < 8; i1++) {
            swChanged = ((SwitchChange[i1] = switch_status_init[i1] -
                          switch_status[i1]) != 0) ? 1 : swChanged;
            switch_status[i1] = switch_status_init[i1];
          }
        }
      } else {
        /*
         * Compute outputs:
         * ---------------
         */
        real_T *Cs = (real_T*)Buck8_DW.StateSpace_PWORK.CS;
        real_T *Ds = (real_T*)Buck8_DW.StateSpace_PWORK.DS;

        {
          int_T i1;
          real_T *y0 = &Buck8_B.StateSpace_o1[0];
          for (i1=0; i1 < 15; i1++) {
            accum = 0.0;
            accum += *(Cs++) * Buck8_DW.StateSpace_DSTATE[0];
            accum += *(Cs++) * Buck8_DW.StateSpace_DSTATE[1];
            accum += *(Cs++) * Buck8_DW.StateSpace_DSTATE[2];
            accum += *(Cs++) * Buck8_DW.StateSpace_DSTATE[3];

            {
              int_T i2;
              const real_T *u0 = &Buck8_P.SwitchCurrents_Value[0];
              for (i2=0; i2 < 8; i2++) {
                accum += *(Ds++) * u0[i2];
              }

              accum += *(Ds++) * Buck8_P.U1_Amplitude;
            }

            y0[i1] = accum;
          }
        }

        swChanged = 0;

        {
          int_T i1;
          real_T *y0 = &Buck8_B.StateSpace_o1[0];
          for (i1=0; i1 < 8; i1++) {
            switch (switchTypes[i1]) {
             case 1 :                  /* Ideal switch */
              newState = gState[i1] > 0 ? 1 : 0;
              break;

             case 3 :                  /* Diodes */
              newState = y0[i1] > 0.0 ? 1 : ((y0[i1] < 0.0) ? 0 :
                switch_status[i1]);
              break;
            }

            swChanged = ((SwitchChange[i1] = newState - switch_status[i1]) != 0)
              ? 1 : swChanged;
            switch_status[i1] = newState;/* Keep new state */
          }
        }
      }

      /*
       * Compute new As, Bs, Cs and Ds matrixes:
       * --------------------------------------
       */
      if (swChanged) {
        real_T *As = (real_T*)Buck8_DW.StateSpace_PWORK.AS;
        real_T *Cs = (real_T*)Buck8_DW.StateSpace_PWORK.CS;
        real_T *Bs = (real_T*)Buck8_DW.StateSpace_PWORK.BS;
        real_T *Ds = (real_T*)Buck8_DW.StateSpace_PWORK.DS;
        real_T a1;

        {
          int_T i1;
          for (i1=0; i1 < 8; i1++) {
            if (SwitchChange[i1] != 0) {
              a1 = yswitch[i1]*SwitchChange[i1];
              temp = 1/(1-Ds[i1*10]*a1);

              {
                int_T i2;
                for (i2=0; i2 < 15; i2++) {
                  DxCol[i2]= Ds[i2 * 9 + i1]*temp*a1;
                }
              }

              DxCol[i1] = temp;
              BDcol[0]= Bs[0 + i1]*a1;
              BDcol[1]= Bs[9 + i1]*a1;
              BDcol[2]= Bs[18 + i1]*a1;
              BDcol[3]= Bs[27 + i1]*a1;

              /* Copy row nSw of Cs into tmp1 and zero it out in Cs */
              memcpy(tmp1, &Cs[i1 * 4], 4 * sizeof(real_T));
              memset(&Cs[i1 * 4], '\0', 4 * sizeof(real_T));

              /* Copy row nSw of Ds into tmp2 and zero it out in Ds */
              memcpy(tmp2, &Ds[i1 * 9], 9 * sizeof(real_T));
              memset(&Ds[i1 * 9], '\0', 9 * sizeof(real_T));

              /* Cs = Cs + DxCol * tmp1, Ds = Ds + DxCol * tmp2 *******************/
              {
                int_T i2;
                for (i2=0; i2 < 15; i2++) {
                  a1 = DxCol[i2];
                  Cs[i2 * 4 + 0] += a1 * tmp1[0];
                  Cs[i2 * 4 + 1] += a1 * tmp1[1];
                  Cs[i2 * 4 + 2] += a1 * tmp1[2];
                  Cs[i2 * 4 + 3] += a1 * tmp1[3];

                  {
                    int_T i3;
                    for (i3=0; i3 < 9; i3++) {
                      Ds[i2 * 9 + i3] += a1 * tmp2[i3];
                    }
                  }
                }
              }

              /* As = As + BdCol*Cs(nSw,:), Bs = Bs + BdCol*Ds(nSw,:) *************/
              a1 = BDcol[0];
              As[0 + 0] += a1 * Cs[i1 * 4 + 0];
              As[0 + 1] += a1 * Cs[i1 * 4 + 1];
              As[0 + 2] += a1 * Cs[i1 * 4 + 2];
              As[0 + 3] += a1 * Cs[i1 * 4 + 3];

              {
                int_T i2;
                for (i2=0; i2 < 9; i2++) {
                  Bs[0 + i2] += a1 * Ds[i1 * 9 + i2];
                }
              }

              a1 = BDcol[1];
              As[4 + 0] += a1 * Cs[i1 * 4 + 0];
              As[4 + 1] += a1 * Cs[i1 * 4 + 1];
              As[4 + 2] += a1 * Cs[i1 * 4 + 2];
              As[4 + 3] += a1 * Cs[i1 * 4 + 3];

              {
                int_T i2;
                for (i2=0; i2 < 9; i2++) {
                  Bs[9 + i2] += a1 * Ds[i1 * 9 + i2];
                }
              }

              a1 = BDcol[2];
              As[8 + 0] += a1 * Cs[i1 * 4 + 0];
              As[8 + 1] += a1 * Cs[i1 * 4 + 1];
              As[8 + 2] += a1 * Cs[i1 * 4 + 2];
              As[8 + 3] += a1 * Cs[i1 * 4 + 3];

              {
                int_T i2;
                for (i2=0; i2 < 9; i2++) {
                  Bs[18 + i2] += a1 * Ds[i1 * 9 + i2];
                }
              }

              a1 = BDcol[3];
              As[12 + 0] += a1 * Cs[i1 * 4 + 0];
              As[12 + 1] += a1 * Cs[i1 * 4 + 1];
              As[12 + 2] += a1 * Cs[i1 * 4 + 2];
              As[12 + 3] += a1 * Cs[i1 * 4 + 3];

              {
                int_T i2;
                for (i2=0; i2 < 9; i2++) {
                  Bs[27 + i2] += a1 * Ds[i1 * 9 + i2];
                }
              }
            }
          }
        }
      }                                /* if (swChanged) */
    } while (swChanged > 0 && --loopsToDo > 0);

    if (loopsToDo == 0) {
      real_T *Cs = (real_T*)Buck8_DW.StateSpace_PWORK.CS;
      real_T *Ds = (real_T*)Buck8_DW.StateSpace_PWORK.DS;

      {
        int_T i1;
        real_T *y0 = &Buck8_B.StateSpace_o1[0];
        for (i1=0; i1 < 15; i1++) {
          accum = 0.0;
          accum += *(Cs++) * Buck8_DW.StateSpace_DSTATE[0];
          accum += *(Cs++) * Buck8_DW.StateSpace_DSTATE[1];
          accum += *(Cs++) * Buck8_DW.StateSpace_DSTATE[2];
          accum += *(Cs++) * Buck8_DW.StateSpace_DSTATE[3];

          {
            int_T i2;
            const real_T *u0 = &Buck8_P.SwitchCurrents_Value[0];
            for (i2=0; i2 < 8; i2++) {
              accum += *(Ds++) * u0[i2];
            }

            accum += *(Ds++) * Buck8_P.U1_Amplitude;
          }

          y0[i1] = accum;
        }
      }
    }

    /* Output new switches states */
    {
      int_T i1;
      real_T *y1 = &Buck8_B.StateSpace_o2[0];
      for (i1=0; i1 < 8; i1++) {
        y1[i1] = (real_T)switch_status[i1];
      }
    }
  }

  /* Gain: '<S1>/do not delete this gain' */
  rtb_donotdeletethisgain = Buck8_P.donotdeletethisgain_Gain *
    Buck8_B.StateSpace_o1[14];

  /* Gain: '<S10>/do not delete this gain' */
  rtb_donotdeletethisgain_j = Buck8_P.donotdeletethisgain_Gain_c *
    Buck8_B.StateSpace_o1[11];

  /* DiscretePulseGenerator: '<Root>/Pulse Generator1' */
  Buck8_B.PulseGenerator1 = (Buck8_DW.clockTickCounter <
    Buck8_P.PulseGenerator1_Duty) && (Buck8_DW.clockTickCounter >= 0) ?
    Buck8_P.PulseGenerator1_Amp : 0.0;

  /* DiscretePulseGenerator: '<Root>/Pulse Generator1' */
  if (Buck8_DW.clockTickCounter >= Buck8_P.PulseGenerator1_Period - 1.0) {
    Buck8_DW.clockTickCounter = 0;
  } else {
    Buck8_DW.clockTickCounter++;
  }

  /* DataTypeConversion: '<S41>/Data Type Conversion' incorporates:
   *  Logic: '<Root>/Logical Operator2'
   */
  Buck8_B.DataTypeConversion = !(Buck8_B.PulseGenerator1 != 0.0);

  /* DiscretePulseGenerator: '<Root>/Pulse Generator2' */
  Buck8_B.PulseGenerator2 = (Buck8_DW.clockTickCounter_m <
    Buck8_P.PulseGenerator2_Duty) && (Buck8_DW.clockTickCounter_m >= 0) ?
    Buck8_P.PulseGenerator2_Amp : 0.0;

  /* DiscretePulseGenerator: '<Root>/Pulse Generator2' */
  if (Buck8_DW.clockTickCounter_m >= Buck8_P.PulseGenerator2_Period - 1.0) {
    Buck8_DW.clockTickCounter_m = 0;
  } else {
    Buck8_DW.clockTickCounter_m++;
  }

  /* DataTypeConversion: '<S34>/Data Type Conversion' incorporates:
   *  Logic: '<Root>/Logical Operator4'
   */
  Buck8_B.DataTypeConversion_j = !(Buck8_B.PulseGenerator2 != 0.0);

  /* Gain: '<S9>/do not delete this gain' */
  rtb_donotdeletethisgain_j = Buck8_P.donotdeletethisgain_Gain_m *
    Buck8_B.StateSpace_o1[10];

  /* Gain: '<S7>/do not delete this gain' */
  rtb_donotdeletethisgain_j = Buck8_P.donotdeletethisgain_Gain_d *
    Buck8_B.StateSpace_o1[8];

  /* Gain: '<S8>/do not delete this gain' */
  rtb_donotdeletethisgain_j = Buck8_P.donotdeletethisgain_Gain_b *
    Buck8_B.StateSpace_o1[9];

  /* Gain: '<S12>/do not delete this gain' */
  rtb_donotdeletethisgain_j = Buck8_P.donotdeletethisgain_Gain_h *
    Buck8_B.StateSpace_o1[13];

  /* Update for S-Function (sfun_spssw_discc): '<S50>/State-Space' incorporates:
   *  Constant: '<S43>/DC'
   *  Constant: '<S52>/SwitchCurrents'
   */

  /* S-Function block: <S50>/State-Space */
  {
    const real_T *As = (real_T*)Buck8_DW.StateSpace_PWORK.AS;
    const real_T *Bs = (real_T*)Buck8_DW.StateSpace_PWORK.BS;
    real_T *xtmp = (real_T*)Buck8_DW.StateSpace_PWORK.XTMP;
    real_T accum;

    /* Calculate new states... */
    accum = 0.0;
    accum += *(As++) * Buck8_DW.StateSpace_DSTATE[0];
    accum += *(As++) * Buck8_DW.StateSpace_DSTATE[1];
    accum += *(As++) * Buck8_DW.StateSpace_DSTATE[2];
    accum += *(As++) * Buck8_DW.StateSpace_DSTATE[3];

    {
      int_T i1;
      const real_T *u0 = &Buck8_P.SwitchCurrents_Value[0];
      for (i1=0; i1 < 8; i1++) {
        accum += *(Bs++) * u0[i1];
      }

      accum += *(Bs++) * Buck8_P.U1_Amplitude;
    }

    xtmp[0] = accum;
    accum = 0.0;
    accum += *(As++) * Buck8_DW.StateSpace_DSTATE[0];
    accum += *(As++) * Buck8_DW.StateSpace_DSTATE[1];
    accum += *(As++) * Buck8_DW.StateSpace_DSTATE[2];
    accum += *(As++) * Buck8_DW.StateSpace_DSTATE[3];

    {
      int_T i1;
      const real_T *u0 = &Buck8_P.SwitchCurrents_Value[0];
      for (i1=0; i1 < 8; i1++) {
        accum += *(Bs++) * u0[i1];
      }

      accum += *(Bs++) * Buck8_P.U1_Amplitude;
    }

    xtmp[1] = accum;
    accum = 0.0;
    accum += *(As++) * Buck8_DW.StateSpace_DSTATE[0];
    accum += *(As++) * Buck8_DW.StateSpace_DSTATE[1];
    accum += *(As++) * Buck8_DW.StateSpace_DSTATE[2];
    accum += *(As++) * Buck8_DW.StateSpace_DSTATE[3];

    {
      int_T i1;
      const real_T *u0 = &Buck8_P.SwitchCurrents_Value[0];
      for (i1=0; i1 < 8; i1++) {
        accum += *(Bs++) * u0[i1];
      }

      accum += *(Bs++) * Buck8_P.U1_Amplitude;
    }

    xtmp[2] = accum;
    accum = 0.0;
    accum += *(As++) * Buck8_DW.StateSpace_DSTATE[0];
    accum += *(As++) * Buck8_DW.StateSpace_DSTATE[1];
    accum += *(As++) * Buck8_DW.StateSpace_DSTATE[2];
    accum += *(As++) * Buck8_DW.StateSpace_DSTATE[3];

    {
      int_T i1;
      const real_T *u0 = &Buck8_P.SwitchCurrents_Value[0];
      for (i1=0; i1 < 8; i1++) {
        accum += *(Bs++) * u0[i1];
      }

      accum += *(Bs++) * Buck8_P.U1_Amplitude;
    }

    xtmp[3] = accum;
    Buck8_DW.StateSpace_DSTATE[0] = xtmp[0];
    Buck8_DW.StateSpace_DSTATE[1] = xtmp[1];
    Buck8_DW.StateSpace_DSTATE[2] = xtmp[2];
    Buck8_DW.StateSpace_DSTATE[3] = xtmp[3];

    {
      int_T *gState = (int_T*)Buck8_DW.StateSpace_PWORK.G_STATE;

      /* Store switch gates values for next step */
      *(gState++) = (int_T) Buck8_B.PulseGenerator1;
      *(gState++) = (int_T) Buck8_B.PulseGenerator2;
      *(gState++) = (int_T) Buck8_B.DataTypeConversion_j;
      *(gState++) = (int_T) Buck8_B.DataTypeConversion;
      *(gState++) = (int_T) 0.0;
      *(gState++) = (int_T) 0.0;
      *(gState++) = (int_T) 0.0;
      *(gState++) = (int_T) 0.0;
    }
  }

  /* Matfile logging */
  rt_UpdateTXYLogVars(Buck8_M->rtwLogInfo, (&Buck8_M->Timing.taskTime0));

  /* signal main to stop simulation */
  {                            /* Sample time: [2.0000000000000002E-7s, 0.0s] */
    if ((rtmGetTFinal(Buck8_M)!=-1) &&
        !((rtmGetTFinal(Buck8_M)-Buck8_M->Timing.taskTime0) >
          Buck8_M->Timing.taskTime0 * (DBL_EPSILON))) {
      rtmSetErrorStatus(Buck8_M, "Simulation finished");
    }
  }

  /* Update absolute time for base rate */
  /* The "clockTick0" counts the number of times the code of this task has
   * been executed. The absolute time is the multiplication of "clockTick0"
   * and "Timing.stepSize0". Size of "clockTick0" ensures timer will not
   * overflow during the application lifespan selected.
   * Timer of this task consists of two 32 bit unsigned integers.
   * The two integers represent the low bits Timing.clockTick0 and the high bits
   * Timing.clockTickH0. When the low bit overflows to 0, the high bits increment.
   */
  if (!(++Buck8_M->Timing.clockTick0)) {
    ++Buck8_M->Timing.clockTickH0;
  }

  Buck8_M->Timing.taskTime0 = Buck8_M->Timing.clockTick0 *
    Buck8_M->Timing.stepSize0 + Buck8_M->Timing.clockTickH0 *
    Buck8_M->Timing.stepSize0 * 4294967296.0;
}

/* Model initialize function */
void Buck8_initialize(void)
{
  /* Registration code */

  /* initialize non-finites */
  rt_InitInfAndNaN(sizeof(real_T));

  /* initialize real-time model */
  (void) memset((void *)Buck8_M, 0,
                sizeof(RT_MODEL_Buck8_T));
  rtmSetTFinal(Buck8_M, 5.0);
  Buck8_M->Timing.stepSize0 = 2.0000000000000002E-7;

  /* Setup for data logging */
  {
    static RTWLogInfo rt_DataLoggingInfo;
    rt_DataLoggingInfo.loggingInterval = (NULL);
    Buck8_M->rtwLogInfo = &rt_DataLoggingInfo;
  }

  /* Setup for data logging */
  {
    rtliSetLogXSignalInfo(Buck8_M->rtwLogInfo, (NULL));
    rtliSetLogXSignalPtrs(Buck8_M->rtwLogInfo, (NULL));
    rtliSetLogT(Buck8_M->rtwLogInfo, "tout");
    rtliSetLogX(Buck8_M->rtwLogInfo, "");
    rtliSetLogXFinal(Buck8_M->rtwLogInfo, "");
    rtliSetLogVarNameModifier(Buck8_M->rtwLogInfo, "rt_");
    rtliSetLogFormat(Buck8_M->rtwLogInfo, 4);
    rtliSetLogMaxRows(Buck8_M->rtwLogInfo, 0);
    rtliSetLogDecimation(Buck8_M->rtwLogInfo, 1);
    rtliSetLogY(Buck8_M->rtwLogInfo, "");
    rtliSetLogYSignalInfo(Buck8_M->rtwLogInfo, (NULL));
    rtliSetLogYSignalPtrs(Buck8_M->rtwLogInfo, (NULL));
  }

  /* block I/O */
  (void) memset(((void *) &Buck8_B), 0,
                sizeof(B_Buck8_T));

  /* states (dwork) */
  (void) memset((void *)&Buck8_DW, 0,
                sizeof(DW_Buck8_T));

  /* Matfile logging */
  rt_StartDataLoggingWithStartTime(Buck8_M->rtwLogInfo, 0.0, rtmGetTFinal
    (Buck8_M), Buck8_M->Timing.stepSize0, (&rtmGetErrorStatus(Buck8_M)));

  /* Start for S-Function (sfun_spssw_discc): '<S50>/State-Space' incorporates:
   *  Constant: '<S43>/DC'
   *  Constant: '<S52>/SwitchCurrents'
   */

  /* S-Function block: <S50>/State-Space */
  {
    Buck8_DW.StateSpace_PWORK.AS = (real_T*)calloc(4 * 4, sizeof(real_T));
    Buck8_DW.StateSpace_PWORK.BS = (real_T*)calloc(4 * 9, sizeof(real_T));
    Buck8_DW.StateSpace_PWORK.CS = (real_T*)calloc(15 * 4, sizeof(real_T));
    Buck8_DW.StateSpace_PWORK.DS = (real_T*)calloc(15 * 9, sizeof(real_T));
    Buck8_DW.StateSpace_PWORK.DX_COL = (real_T*)calloc(15, sizeof(real_T));
    Buck8_DW.StateSpace_PWORK.TMP2 = (real_T*)calloc(9, sizeof(real_T));
    Buck8_DW.StateSpace_PWORK.BD_COL = (real_T*)calloc(4, sizeof(real_T));
    Buck8_DW.StateSpace_PWORK.TMP1 = (real_T*)calloc(4, sizeof(real_T));
    Buck8_DW.StateSpace_PWORK.XTMP = (real_T*)calloc(4, sizeof(real_T));
    Buck8_DW.StateSpace_PWORK.SWITCH_STATUS = (int_T*)calloc(8, sizeof(int_T));
    Buck8_DW.StateSpace_PWORK.SW_CHG = (int_T*)calloc(8, sizeof(int_T));
    Buck8_DW.StateSpace_PWORK.G_STATE = (int_T*)calloc(8, sizeof(int_T));
    Buck8_DW.StateSpace_PWORK.Y_SWITCH = (real_T*)calloc(8, sizeof(real_T));
    Buck8_DW.StateSpace_PWORK.SWITCH_TYPES = (int_T*)calloc(8, sizeof(int_T));
    Buck8_DW.StateSpace_PWORK.IDX_OUT_SW = (int_T*)calloc(8, sizeof(int_T));
    Buck8_DW.StateSpace_PWORK.SWITCH_STATUS_INIT = (int_T*)calloc(8, sizeof
      (int_T));
    Buck8_DW.StateSpace_PWORK.USWLAST = (real_T*)calloc(8, sizeof(real_T));
  }

  /* Start for DiscretePulseGenerator: '<Root>/Pulse Generator1' */
  Buck8_DW.clockTickCounter = 0;

  /* Start for DiscretePulseGenerator: '<Root>/Pulse Generator2' */
  Buck8_DW.clockTickCounter_m = -899999999;

  /* InitializeConditions for S-Function (sfun_spssw_discc): '<S50>/State-Space' incorporates:
   *  Constant: '<S43>/DC'
   *  Constant: '<S52>/SwitchCurrents'
   */
  {
    int32_T i, j;
    real_T *As = (real_T*)Buck8_DW.StateSpace_PWORK.AS;
    real_T *Bs = (real_T*)Buck8_DW.StateSpace_PWORK.BS;
    real_T *Cs = (real_T*)Buck8_DW.StateSpace_PWORK.CS;
    real_T *Ds = (real_T*)Buck8_DW.StateSpace_PWORK.DS;
    real_T *X0 = (real_T*)&Buck8_DW.StateSpace_DSTATE[0];
    for (i = 0; i < 4; i++) {
      X0[i] = (Buck8_P.StateSpace_X0_param[i]);
    }

    /* Copy and transpose A and B */
    for (i=0; i<4; i++) {
      for (j=0; j<4; j++)
        As[i*4 + j] = (Buck8_P.StateSpace_AS_param[i + j*4]);
      for (j=0; j<9; j++)
        Bs[i*9 + j] = (Buck8_P.StateSpace_BS_param[i + j*4]);
    }

    /* Copy and transpose C */
    for (i=0; i<15; i++) {
      for (j=0; j<4; j++)
        Cs[i*4 + j] = (Buck8_P.StateSpace_CS_param[i + j*15]);
    }

    /* Copy and transpose D */
    for (i=0; i<15; i++) {
      for (j=0; j<9; j++)
        Ds[i*9 + j] = (Buck8_P.StateSpace_DS_param[i + j*15]);
    }

    {
      /* Switches work vectors */
      int_T *switch_status = (int_T*) Buck8_DW.StateSpace_PWORK.SWITCH_STATUS;
      int_T *gState = (int_T*)Buck8_DW.StateSpace_PWORK.G_STATE;
      real_T *yswitch = (real_T*)Buck8_DW.StateSpace_PWORK.Y_SWITCH;
      int_T *switchTypes = (int_T*)Buck8_DW.StateSpace_PWORK.SWITCH_TYPES;
      int_T *idxOutSw = (int_T*)Buck8_DW.StateSpace_PWORK.IDX_OUT_SW;
      int_T *switch_status_init = (int_T*)
        Buck8_DW.StateSpace_PWORK.SWITCH_STATUS_INIT;

      /* Initialize work vectors */
      switch_status[0] = 0;
      switch_status_init[0] = 0;
      gState[0] = (int_T) 0.0;
      yswitch[0] = 1/0.1;
      switchTypes[0] = (int_T)1.0;
      idxOutSw[0] = ((int_T)0.0) - 1;
      switch_status[1] = 0;
      switch_status_init[1] = 0;
      gState[1] = (int_T) 0.0;
      yswitch[1] = 1/0.1;
      switchTypes[1] = (int_T)1.0;
      idxOutSw[1] = ((int_T)0.0) - 1;
      switch_status[2] = 0;
      switch_status_init[2] = 0;
      gState[2] = (int_T) 0.0;
      yswitch[2] = 1/0.1;
      switchTypes[2] = (int_T)1.0;
      idxOutSw[2] = ((int_T)0.0) - 1;
      switch_status[3] = 0;
      switch_status_init[3] = 0;
      gState[3] = (int_T) 0.0;
      yswitch[3] = 1/0.1;
      switchTypes[3] = (int_T)1.0;
      idxOutSw[3] = ((int_T)0.0) - 1;
      switch_status[4] = 0;
      switch_status_init[4] = 0;
      gState[4] = (int_T) 0.0;
      yswitch[4] = 1/0.01;
      switchTypes[4] = (int_T)3.0;
      idxOutSw[4] = ((int_T)0.0) - 1;
      switch_status[5] = 0;
      switch_status_init[5] = 0;
      gState[5] = (int_T) 0.0;
      yswitch[5] = 1/0.01;
      switchTypes[5] = (int_T)3.0;
      idxOutSw[5] = ((int_T)0.0) - 1;
      switch_status[6] = 0;
      switch_status_init[6] = 0;
      gState[6] = (int_T) 0.0;
      yswitch[6] = 1/0.01;
      switchTypes[6] = (int_T)3.0;
      idxOutSw[6] = ((int_T)0.0) - 1;
      switch_status[7] = 0;
      switch_status_init[7] = 0;
      gState[7] = (int_T) 0.0;
      yswitch[7] = 1/0.01;
      switchTypes[7] = (int_T)3.0;
      idxOutSw[7] = ((int_T)0.0) - 1;
    }
  }
}

/* Model terminate function */
void Buck8_terminate(void)
{
  /* Terminate for S-Function (sfun_spssw_discc): '<S50>/State-Space' incorporates:
   *  Constant: '<S43>/DC'
   *  Constant: '<S52>/SwitchCurrents'
   */

  /* S-Function block: <S50>/State-Space */
  {
    /* Free memory */
    free(Buck8_DW.StateSpace_PWORK.AS);
    free(Buck8_DW.StateSpace_PWORK.BS);
    free(Buck8_DW.StateSpace_PWORK.CS);
    free(Buck8_DW.StateSpace_PWORK.DS);
    free(Buck8_DW.StateSpace_PWORK.DX_COL);
    free(Buck8_DW.StateSpace_PWORK.TMP2);
    free(Buck8_DW.StateSpace_PWORK.BD_COL);
    free(Buck8_DW.StateSpace_PWORK.TMP1);
    free(Buck8_DW.StateSpace_PWORK.XTMP);

    /*
     * Circuit has switches*/
    free(Buck8_DW.StateSpace_PWORK.G_STATE);
    free(Buck8_DW.StateSpace_PWORK.SWITCH_STATUS);
    free(Buck8_DW.StateSpace_PWORK.SW_CHG);
    free(Buck8_DW.StateSpace_PWORK.SWITCH_STATUS_INIT);
  }
}
