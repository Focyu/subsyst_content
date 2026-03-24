/*
 * subsystem_content.h
 *
 * Trial License - for use to evaluate programs for possible purchase as
 * an end-user only.
 *
 * Code generation for model "subsystem_content".
 *
 * Model version              : 1.1
 * Simulink Coder version : 25.2 (R2025b) 28-Jul-2025
 * C source code generated on : Tue Mar 24 15:23:59 2026
 *
 * Target selection: grt.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Intel->x86-64 (Windows64)
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef subsystem_content_h_
#define subsystem_content_h_
#ifndef subsystem_content_COMMON_INCLUDES_
#define subsystem_content_COMMON_INCLUDES_
#include <stdlib.h>
#include "rtwtypes.h"
#include "rtw_continuous.h"
#include "rtw_solver.h"
#include "rt_logging.h"
#include "rt_nonfinite.h"
#include "math.h"
#include "slros2_initialize.h"
#endif                                 /* subsystem_content_COMMON_INCLUDES_ */

#include "subsystem_content_types.h"
#include <stddef.h>
#include <string.h>
#include "rtGetInf.h"
#include "rtGetNaN.h"
#include <float.h>
#include "zero_crossing_types.h"

/* Macros for accessing real-time model data structure */
#ifndef rtmGetContStateDisabled
#define rtmGetContStateDisabled(rtm)   ((rtm)->contStateDisabled)
#endif

#ifndef rtmSetContStateDisabled
#define rtmSetContStateDisabled(rtm, val) ((rtm)->contStateDisabled = (val))
#endif

#ifndef rtmGetContStates
#define rtmGetContStates(rtm)          ((rtm)->contStates)
#endif

#ifndef rtmSetContStates
#define rtmSetContStates(rtm, val)     ((rtm)->contStates = (val))
#endif

#ifndef rtmGetContTimeOutputInconsistentWithStateAtMajorStepFlag
#define rtmGetContTimeOutputInconsistentWithStateAtMajorStepFlag(rtm) ((rtm)->CTOutputIncnstWithState)
#endif

#ifndef rtmSetContTimeOutputInconsistentWithStateAtMajorStepFlag
#define rtmSetContTimeOutputInconsistentWithStateAtMajorStepFlag(rtm, val) ((rtm)->CTOutputIncnstWithState = (val))
#endif

#ifndef rtmGetDerivCacheNeedsReset
#define rtmGetDerivCacheNeedsReset(rtm) ((rtm)->derivCacheNeedsReset)
#endif

#ifndef rtmSetDerivCacheNeedsReset
#define rtmSetDerivCacheNeedsReset(rtm, val) ((rtm)->derivCacheNeedsReset = (val))
#endif

#ifndef rtmGetFinalTime
#define rtmGetFinalTime(rtm)           ((rtm)->Timing.tFinal)
#endif

#ifndef rtmGetIntgData
#define rtmGetIntgData(rtm)            ((rtm)->intgData)
#endif

#ifndef rtmSetIntgData
#define rtmSetIntgData(rtm, val)       ((rtm)->intgData = (val))
#endif

#ifndef rtmGetOdeF
#define rtmGetOdeF(rtm)                ((rtm)->odeF)
#endif

#ifndef rtmSetOdeF
#define rtmSetOdeF(rtm, val)           ((rtm)->odeF = (val))
#endif

#ifndef rtmGetOdeY
#define rtmGetOdeY(rtm)                ((rtm)->odeY)
#endif

#ifndef rtmSetOdeY
#define rtmSetOdeY(rtm, val)           ((rtm)->odeY = (val))
#endif

#ifndef rtmGetPeriodicContStateIndices
#define rtmGetPeriodicContStateIndices(rtm) ((rtm)->periodicContStateIndices)
#endif

#ifndef rtmSetPeriodicContStateIndices
#define rtmSetPeriodicContStateIndices(rtm, val) ((rtm)->periodicContStateIndices = (val))
#endif

#ifndef rtmGetPeriodicContStateRanges
#define rtmGetPeriodicContStateRanges(rtm) ((rtm)->periodicContStateRanges)
#endif

#ifndef rtmSetPeriodicContStateRanges
#define rtmSetPeriodicContStateRanges(rtm, val) ((rtm)->periodicContStateRanges = (val))
#endif

#ifndef rtmGetRTWLogInfo
#define rtmGetRTWLogInfo(rtm)          ((rtm)->rtwLogInfo)
#endif

#ifndef rtmGetZCCacheNeedsReset
#define rtmGetZCCacheNeedsReset(rtm)   ((rtm)->zCCacheNeedsReset)
#endif

#ifndef rtmSetZCCacheNeedsReset
#define rtmSetZCCacheNeedsReset(rtm, val) ((rtm)->zCCacheNeedsReset = (val))
#endif

#ifndef rtmGetdX
#define rtmGetdX(rtm)                  ((rtm)->derivs)
#endif

#ifndef rtmSetdX
#define rtmSetdX(rtm, val)             ((rtm)->derivs = (val))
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
#define rtmGetT(rtm)                   (rtmGetTPtr((rtm))[0])
#endif

#ifndef rtmGetTFinal
#define rtmGetTFinal(rtm)              ((rtm)->Timing.tFinal)
#endif

#ifndef rtmGetTPtr
#define rtmGetTPtr(rtm)                ((rtm)->Timing.t)
#endif

#ifndef rtmGetTStart
#define rtmGetTStart(rtm)              ((rtm)->Timing.tStart)
#endif

/* Block signals for system '<S5>/Enabled Subsystem' */
typedef struct {
  SL_Bus_std_msgs_Bool In1;            /* '<S48>/In1' */
} B_EnabledSubsystem_subsystem__T;

/* Block signals for system '<S7>/Enabled Subsystem' */
typedef struct {
  SL_Bus_std_msgs_Float64 In1;         /* '<S50>/In1' */
} B_EnabledSubsystem_subsyste_g_T;

/* Block signals (default storage) */
typedef struct {
  real_T x[12];                        /* '<Root>/Integrator' */
  real_T Memory[3];                    /* '<Root>/Memory' */
  real_T Memory1[3];                   /* '<Root>/Memory1' */
  real_T Power;                        /* '<Root>/Product2' */
  real_T Gain3;                        /* '<Root>/Gain3' */
  real_T EnergykWh;                    /* '<Root>/Gain1' */
  real_T powerdemand;                  /* '<Root>/Divide' */
  real_T motorspeed;                   /* '<Root>/Gain2' */
  real_T loadtorque;                   /* '<Root>/Divide1' */
  real_T Output;                       /* '<S1>/Output' */
  real_T UnitConversion;               /* '<S9>/Unit Conversion' */
  real_T UnitConversion_h;             /* '<S47>/Unit Conversion' */
  real_T sigma_wg;                     /* '<S28>/sigma_wg ' */
  real_T PreLookUpIndexSearchprobofexcee;
                         /* '<S27>/PreLook-Up Index Search  (prob of exceed)' */
  real_T Product[4];                   /* '<S20>/Product' */
  real_T UnitConversion_e;             /* '<S13>/Unit Conversion' */
  real_T Sum[3];                       /* '<Root>/Sum' */
  real_T Sum1[3];                      /* '<Root>/Sum1' */
  real_T XDOT[40];                     /* '<Root>/MATLAB Function' */
  real_T w[2];                         /* '<S26>/w' */
  real_T sqrt_f;                       /* '<S26>/sqrt' */
  real_T LwgV1[2];                     /* '<S26>/Lwg//V 1' */
  real_T w_m[2];                       /* '<S26>/w ' */
  real_T w_h[2];                       /* '<S25>/w' */
  real_T w_l[2];                       /* '<S25>/w ' */
  real_T w1[2];                        /* '<S25>/w 1' */
  real_T w_a[2];                       /* '<S24>/w' */
  real_T w1_c[2];                      /* '<S24>/w1' */
  real_T w_i[2];                       /* '<S23>/w' */
  real_T w_i2[2];                      /* '<S22>/w' */
  real_T UnaryMinus[2];                /* '<S22>/Unary Minus' */
  real_T w4;                           /* '<S21>/w4' */
  real_T u16;                          /* '<S21>/u^1//6' */
  real_T sigma_w[2];                   /* '<S21>/sigma_w' */
  real_T w_k[2];                       /* '<S21>/w' */
  uint32_T PreLookUpIndexSearchprobofexc_p;
                         /* '<S27>/PreLook-Up Index Search  (prob of exceed)' */
  boolean_T Compare;                   /* '<S2>/Compare' */
  boolean_T SourceBlock_o1;            /* '<S8>/SourceBlock' */
  boolean_T SourceBlock_o1_g;          /* '<S7>/SourceBlock' */
  boolean_T SourceBlock_o1_g4;         /* '<S6>/SourceBlock' */
  boolean_T SourceBlock_o1_gp;         /* '<S5>/SourceBlock' */
  B_EnabledSubsystem_subsyste_g_T EnabledSubsystem_k;/* '<S8>/Enabled Subsystem' */
  B_EnabledSubsystem_subsyste_g_T EnabledSubsystem_o;/* '<S7>/Enabled Subsystem' */
  B_EnabledSubsystem_subsystem__T EnabledSubsystem_p;/* '<S6>/Enabled Subsystem' */
  B_EnabledSubsystem_subsystem__T EnabledSubsystem;/* '<S5>/Enabled Subsystem' */
} B_subsystem_content_T;

/* Block states (default storage) for system '<Root>' */
typedef struct {
  ros_slros2_internal_block_Sub_T obj; /* '<S8>/SourceBlock' */
  ros_slros2_internal_block_Sub_T obj_c;/* '<S7>/SourceBlock' */
  ros_slros2_internal_block_Sub_T obj_m;/* '<S6>/SourceBlock' */
  ros_slros2_internal_block_Sub_T obj_f;/* '<S5>/SourceBlock' */
  real_T Memory_PreviousInput[3];      /* '<Root>/Memory' */
  real_T Memory1_PreviousInput[3];     /* '<Root>/Memory1' */
  real_T NextOutput;                   /* '<S1>/White Noise' */
  real_T NextOutput_g[4];              /* '<S20>/White Noise' */
  struct {
    void *LoggedData;
  } ToWorkspace_PWORK;                 /* '<Root>/To Workspace' */

  struct {
    void *LoggedData;
  } ToWorkspace1_PWORK;                /* '<Root>/To Workspace1' */

  struct {
    void *LoggedData;
  } ToWorkspace10_PWORK;               /* '<Root>/To Workspace10' */

  struct {
    void *LoggedData;
  } ToWorkspace11_PWORK;               /* '<Root>/To Workspace11' */

  struct {
    void *LoggedData;
  } ToWorkspace12_PWORK;               /* '<Root>/To Workspace12' */

  struct {
    void *LoggedData;
  } ToWorkspace13_PWORK;               /* '<Root>/To Workspace13' */

  struct {
    void *LoggedData;
  } ToWorkspace14_PWORK;               /* '<Root>/To Workspace14' */

  struct {
    void *LoggedData;
  } ToWorkspace15_PWORK;               /* '<Root>/To Workspace15' */

  struct {
    void *LoggedData;
  } ToWorkspace16_PWORK;               /* '<Root>/To Workspace16' */

  struct {
    void *LoggedData;
  } ToWorkspace17_PWORK;               /* '<Root>/To Workspace17' */

  struct {
    void *LoggedData;
  } ToWorkspace18_PWORK;               /* '<Root>/To Workspace18' */

  struct {
    void *LoggedData;
  } ToWorkspace19_PWORK;               /* '<Root>/To Workspace19' */

  struct {
    void *LoggedData;
  } ToWorkspace2_PWORK;                /* '<Root>/To Workspace2' */

  struct {
    void *LoggedData;
  } ToWorkspace20_PWORK;               /* '<Root>/To Workspace20' */

  struct {
    void *LoggedData;
  } ToWorkspace21_PWORK;               /* '<Root>/To Workspace21' */

  struct {
    void *LoggedData;
  } ToWorkspace22_PWORK;               /* '<Root>/To Workspace22' */

  struct {
    void *LoggedData;
  } ToWorkspace23_PWORK;               /* '<Root>/To Workspace23' */

  struct {
    void *LoggedData;
  } ToWorkspace24_PWORK;               /* '<Root>/To Workspace24' */

  struct {
    void *LoggedData;
  } ToWorkspace25_PWORK;               /* '<Root>/To Workspace25' */

  struct {
    void *LoggedData;
  } ToWorkspace26_PWORK;               /* '<Root>/To Workspace26' */

  struct {
    void *LoggedData;
  } ToWorkspace27_PWORK;               /* '<Root>/To Workspace27' */

  struct {
    void *LoggedData;
  } ToWorkspace28_PWORK;               /* '<Root>/To Workspace28' */

  struct {
    void *LoggedData;
  } ToWorkspace29_PWORK;               /* '<Root>/To Workspace29' */

  struct {
    void *LoggedData;
  } ToWorkspace3_PWORK;                /* '<Root>/To Workspace3' */

  struct {
    void *LoggedData;
  } ToWorkspace30_PWORK;               /* '<Root>/To Workspace30' */

  struct {
    void *LoggedData;
  } ToWorkspace31_PWORK;               /* '<Root>/To Workspace31' */

  struct {
    void *LoggedData;
  } ToWorkspace32_PWORK;               /* '<Root>/To Workspace32' */

  struct {
    void *LoggedData;
  } ToWorkspace33_PWORK;               /* '<Root>/To Workspace33' */

  struct {
    void *LoggedData;
  } ToWorkspace4_PWORK;                /* '<Root>/To Workspace4' */

  struct {
    void *LoggedData;
  } ToWorkspace5_PWORK;                /* '<Root>/To Workspace5' */

  struct {
    void *LoggedData;
  } ToWorkspace6_PWORK;                /* '<Root>/To Workspace6' */

  struct {
    void *LoggedData;
  } ToWorkspace7_PWORK;                /* '<Root>/To Workspace7' */

  struct {
    void *LoggedData;
  } ToWorkspace8_PWORK;                /* '<Root>/To Workspace8' */

  struct {
    void *LoggedData;
  } ToWorkspace9_PWORK;                /* '<Root>/To Workspace9' */

  uint32_T RandSeed;                   /* '<S1>/White Noise' */
  uint32_T PreLookUpIndexSearchaltitude_DW;
                               /* '<S27>/PreLook-Up Index Search  (altitude)' */
  uint32_T PreLookUpIndexSearchprobofexcee;
                         /* '<S27>/PreLook-Up Index Search  (prob of exceed)' */
  uint32_T RandSeed_a[4];              /* '<S20>/White Noise' */
  int8_T ifHeightMaxlowaltitudeelseifHei;
  /* '<S15>/if Height < Max low altitude  elseif Height > Min isotropic altitude ' */
  int8_T ifHeightMaxlowaltitudeelseifH_b;
  /* '<S16>/if Height < Max low altitude  elseif Height > Min isotropic altitude ' */
  boolean_T objisempty;                /* '<S8>/SourceBlock' */
  boolean_T objisempty_a;              /* '<S7>/SourceBlock' */
  boolean_T objisempty_k;              /* '<S6>/SourceBlock' */
  boolean_T objisempty_l;              /* '<S5>/SourceBlock' */
  boolean_T Hwgws_MODE;                /* '<S11>/Hwgw(s)' */
  boolean_T Hvgws_MODE;                /* '<S11>/Hvgw(s)' */
  boolean_T Hugws_MODE;                /* '<S11>/Hugw(s)' */
  boolean_T Hrgw_MODE;                 /* '<S10>/Hrgw' */
  boolean_T Hqgw_MODE;                 /* '<S10>/Hqgw' */
  boolean_T Hpgw_MODE;                 /* '<S10>/Hpgw' */
} DW_subsystem_content_T;

/* Continuous states (default storage) */
typedef struct {
  real_T Integrator_CSTATE[12];        /* '<Root>/Integrator' */
  real_T Integrator1_CSTATE;           /* '<Root>/Integrator1' */
  real_T TransferFcn_CSTATE[2];        /* '<Root>/Transfer Fcn' */
  real_T TransferFcn1_CSTATE;          /* '<Root>/Transfer Fcn1' */
  real_T wg_p1_CSTATE[2];              /* '<S26>/wg_p1' */
  real_T wg_p2_CSTATE[2];              /* '<S26>/wg_p2' */
  real_T vg_p1_CSTATE[2];              /* '<S25>/vg_p1' */
  real_T vgw_p2_CSTATE[2];             /* '<S25>/vgw_p2' */
  real_T ug_p_CSTATE[2];               /* '<S24>/ug_p' */
  real_T rgw_p_CSTATE[2];              /* '<S23>/rgw_p' */
  real_T qgw_p_CSTATE[2];              /* '<S22>/qgw_p' */
  real_T pgw_p_CSTATE[2];              /* '<S21>/pgw_p' */
} X_subsystem_content_T;

/* State derivatives (default storage) */
typedef struct {
  real_T Integrator_CSTATE[12];        /* '<Root>/Integrator' */
  real_T Integrator1_CSTATE;           /* '<Root>/Integrator1' */
  real_T TransferFcn_CSTATE[2];        /* '<Root>/Transfer Fcn' */
  real_T TransferFcn1_CSTATE;          /* '<Root>/Transfer Fcn1' */
  real_T wg_p1_CSTATE[2];              /* '<S26>/wg_p1' */
  real_T wg_p2_CSTATE[2];              /* '<S26>/wg_p2' */
  real_T vg_p1_CSTATE[2];              /* '<S25>/vg_p1' */
  real_T vgw_p2_CSTATE[2];             /* '<S25>/vgw_p2' */
  real_T ug_p_CSTATE[2];               /* '<S24>/ug_p' */
  real_T rgw_p_CSTATE[2];              /* '<S23>/rgw_p' */
  real_T qgw_p_CSTATE[2];              /* '<S22>/qgw_p' */
  real_T pgw_p_CSTATE[2];              /* '<S21>/pgw_p' */
} XDot_subsystem_content_T;

/* State disabled  */
typedef struct {
  boolean_T Integrator_CSTATE[12];     /* '<Root>/Integrator' */
  boolean_T Integrator1_CSTATE;        /* '<Root>/Integrator1' */
  boolean_T TransferFcn_CSTATE[2];     /* '<Root>/Transfer Fcn' */
  boolean_T TransferFcn1_CSTATE;       /* '<Root>/Transfer Fcn1' */
  boolean_T wg_p1_CSTATE[2];           /* '<S26>/wg_p1' */
  boolean_T wg_p2_CSTATE[2];           /* '<S26>/wg_p2' */
  boolean_T vg_p1_CSTATE[2];           /* '<S25>/vg_p1' */
  boolean_T vgw_p2_CSTATE[2];          /* '<S25>/vgw_p2' */
  boolean_T ug_p_CSTATE[2];            /* '<S24>/ug_p' */
  boolean_T rgw_p_CSTATE[2];           /* '<S23>/rgw_p' */
  boolean_T qgw_p_CSTATE[2];           /* '<S22>/qgw_p' */
  boolean_T pgw_p_CSTATE[2];           /* '<S21>/pgw_p' */
} XDis_subsystem_content_T;

/* Zero-crossing (trigger) state */
typedef struct {
  ZCSigState Integrator_Reset_ZCE;     /* '<Root>/Integrator' */
} PrevZCX_subsystem_content_T;

#ifndef ODE4_INTG
#define ODE4_INTG

/* ODE4 Integration Data */
typedef struct {
  real_T *y;                           /* output */
  real_T *f[4];                        /* derivatives */
} ODE4_IntgData;

#endif

/* External inputs (root inport signals with default storage) */
typedef struct {
  real_T In1;                          /* '<Root>/In1' */
  real_T In2;                          /* '<Root>/In2' */
  real_T In3;                          /* '<Root>/In3' */
  real_T In4;                          /* '<Root>/In4' */
  real_T In5;                          /* '<Root>/In5' */
} ExtU_subsystem_content_T;

/* External outputs (root outports fed by signals with default storage) */
typedef struct {
  real_T Out1;                         /* '<Root>/Out1' */
  real_T Out2;                         /* '<Root>/Out2' */
  real_T Out3;                         /* '<Root>/Out3' */
  real_T Out4;                         /* '<Root>/Out4' */
  real_T Out5;                         /* '<Root>/Out5' */
  real_T Out6;                         /* '<Root>/Out6' */
  real_T Out7;                         /* '<Root>/Out7' */
  real_T x_actual;                     /* '<Root>/x_actual' */
  real_T x_wp;                         /* '<Root>/x_wp' */
  real_T y_wp;                         /* '<Root>/y_wp' */
  real_T y_pos;                        /* '<Root>/y_pos' */
  real_T Out12;                        /* '<Root>/Out12' */
} ExtY_subsystem_content_T;

/* Parameters for system: '<S5>/Enabled Subsystem' */
struct P_EnabledSubsystem_subsystem__T_ {
  SL_Bus_std_msgs_Bool Out1_Y0;        /* Computed Parameter: Out1_Y0
                                        * Referenced by: '<S48>/Out1'
                                        */
};

/* Parameters for system: '<S7>/Enabled Subsystem' */
struct P_EnabledSubsystem_subsyste_m_T_ {
  SL_Bus_std_msgs_Float64 Out1_Y0;     /* Computed Parameter: Out1_Y0
                                        * Referenced by: '<S50>/Out1'
                                        */
};

/* Parameters (default storage) */
struct P_subsystem_content_T_ {
  real_T Cp;                           /* Variable: Cp
                                        * Referenced by: '<Root>/thrust efficiency Cp?'
                                        */
  real_T x0[12];                       /* Variable: x0
                                        * Referenced by: '<Root>/Integrator'
                                        */
  real_T BandLimitedWhiteNoise_Cov; /* Mask Parameter: BandLimitedWhiteNoise_Cov
                                     * Referenced by: '<S1>/Output'
                                     */
  real_T DrydenWindTurbulenceModelContin;
                              /* Mask Parameter: DrydenWindTurbulenceModelContin
                               * Referenced by: '<S46>/Medium//High Altitude'
                               */
  real_T DrydenWindTurbulenceModelCont_p[4];
                              /* Mask Parameter: DrydenWindTurbulenceModelCont_p
                               * Referenced by: '<S20>/White Noise'
                               */
  real_T DrydenWindTurbulenceModelCont_l;
                              /* Mask Parameter: DrydenWindTurbulenceModelCont_l
                               * Referenced by:
                               *   '<S10>/Constant1'
                               *   '<S10>/Constant2'
                               *   '<S10>/Constant3'
                               *   '<S11>/Constant'
                               */
  real_T WhiteNoise_Ts;                /* Mask Parameter: WhiteNoise_Ts
                                        * Referenced by: '<S20>/Constant1'
                                        */
  real_T DrydenWindTurbulenceModelCont_c;
                              /* Mask Parameter: DrydenWindTurbulenceModelCont_c
                               * Referenced by: '<S27>/Probability of  Exceedance'
                               */
  real_T DrydenWindTurbulenceModelCont_f;
                              /* Mask Parameter: DrydenWindTurbulenceModelCont_f
                               * Referenced by: '<S3>/Windspeed at 20ft (6m)'
                               */
  real_T DrydenWindTurbulenceModelCont_o;
                              /* Mask Parameter: DrydenWindTurbulenceModelCont_o
                               * Referenced by: '<S3>/Wind direction'
                               */
  real_T DrydenWindTurbulenceModelCon_cf;
                              /* Mask Parameter: DrydenWindTurbulenceModelCon_cf
                               * Referenced by: '<S3>/Wingspan'
                               */
  real_T CompareToConstant_const;     /* Mask Parameter: CompareToConstant_const
                                       * Referenced by: '<S2>/Constant'
                                       */
  real_T WhiteNoise_pwr[4];            /* Mask Parameter: WhiteNoise_pwr
                                        * Referenced by: '<S20>/Constant'
                                        */
  real_T BandLimitedWhiteNoise_seed;
                                   /* Mask Parameter: BandLimitedWhiteNoise_seed
                                    * Referenced by: '<S1>/White Noise'
                                    */
  SL_Bus_std_msgs_Bool Constant_Value; /* Computed Parameter: Constant_Value
                                        * Referenced by: '<S5>/Constant'
                                        */
  SL_Bus_std_msgs_Bool Constant_Value_e;/* Computed Parameter: Constant_Value_e
                                         * Referenced by: '<S6>/Constant'
                                         */
  SL_Bus_std_msgs_Float64 Constant_Value_m;/* Computed Parameter: Constant_Value_m
                                            * Referenced by: '<S7>/Constant'
                                            */
  SL_Bus_std_msgs_Float64 Constant_Value_c;/* Computed Parameter: Constant_Value_c
                                            * Referenced by: '<S8>/Constant'
                                            */
  real_T pgw_Y0;                       /* Expression: 0
                                        * Referenced by: '<S21>/pgw'
                                        */
  real_T Constant1_Value;              /* Expression: 1/3
                                        * Referenced by: '<S21>/Constant1'
                                        */
  real_T Constant2_Value;              /* Expression: 1/6
                                        * Referenced by: '<S21>/Constant2'
                                        */
  real_T Constant3_Value;              /* Expression: pi/4
                                        * Referenced by: '<S21>/Constant3'
                                        */
  real_T pgw_p_IC;                     /* Expression: 0
                                        * Referenced by: '<S21>/pgw_p'
                                        */
  real_T qgw_Y0;                       /* Expression: 0
                                        * Referenced by: '<S22>/qgw'
                                        */
  real_T qgw_p_IC;                     /* Expression: 0
                                        * Referenced by: '<S22>/qgw_p'
                                        */
  real_T pi4_Gain;                     /* Expression: pi/4
                                        * Referenced by: '<S22>/pi//4'
                                        */
  real_T rgw_Y0;                       /* Expression: 0
                                        * Referenced by: '<S23>/rgw'
                                        */
  real_T rgw_p_IC;                     /* Expression: 0
                                        * Referenced by: '<S23>/rgw_p'
                                        */
  real_T pi3_Gain;                     /* Expression: pi/3
                                        * Referenced by: '<S23>/pi//3'
                                        */
  real_T ugw_Y0;                       /* Expression: 0
                                        * Referenced by: '<S24>/ugw'
                                        */
  real_T upi_Gain;                     /* Expression: 2/pi
                                        * Referenced by: '<S24>/(2//pi)'
                                        */
  real_T ug_p_IC;                      /* Expression: 0
                                        * Referenced by: '<S24>/ug_p'
                                        */
  real_T vgw_Y0;                       /* Expression: 0
                                        * Referenced by: '<S25>/vgw'
                                        */
  real_T upi_Gain_n;                   /* Expression: 1/pi
                                        * Referenced by: '<S25>/(1//pi)'
                                        */
  real_T vg_p1_IC;                     /* Expression: 0
                                        * Referenced by: '<S25>/vg_p1'
                                        */
  real_T vgw_p2_IC;                    /* Expression: 0
                                        * Referenced by: '<S25>/vgw_p2'
                                        */
  real_T sqrt3_Gain;                   /* Expression: sqrt(3)
                                        * Referenced by: '<S25>/sqrt(3)'
                                        */
  real_T wgw_Y0;                       /* Expression: 0
                                        * Referenced by: '<S26>/wgw'
                                        */
  real_T upi_Gain_e;                   /* Expression: 1/pi
                                        * Referenced by: '<S26>/1//pi'
                                        */
  real_T Constant_Value_i;             /* Expression: 3
                                        * Referenced by: '<S26>/Constant'
                                        */
  real_T wg_p1_IC;                     /* Expression: 0
                                        * Referenced by: '<S26>/wg_p1'
                                        */
  real_T wg_p2_IC;                     /* Expression: 0
                                        * Referenced by: '<S26>/wg_p2'
                                        */
  real_T Gain_Gain;                    /* Expression: 1
                                        * Referenced by: '<S31>/Gain'
                                        */
  real_T max_height_low_Value;         /* Expression: max_height_low
                                        * Referenced by: '<S29>/max_height_low'
                                        */
  real_T min_height_high_Value;        /* Expression: min_height_high
                                        * Referenced by: '<S29>/min_height_high'
                                        */
  real_T Gain_Gain_n;                  /* Expression: 1
                                        * Referenced by: '<S39>/Gain'
                                        */
  real_T max_height_low_Value_a;       /* Expression: max_height_low
                                        * Referenced by: '<S37>/max_height_low'
                                        */
  real_T min_height_high_Value_a;      /* Expression: min_height_high
                                        * Referenced by: '<S37>/min_height_high'
                                        */
  real_T Saturation_UpperSat;          /* Expression: 0.05
                                        * Referenced by: '<Root>/Saturation'
                                        */
  real_T Saturation_LowerSat;          /* Expression: -inf
                                        * Referenced by: '<Root>/Saturation'
                                        */
  real_T Memory_InitialCondition;      /* Expression: 0
                                        * Referenced by: '<Root>/Memory'
                                        */
  real_T Memory1_InitialCondition;     /* Expression: 0
                                        * Referenced by: '<Root>/Memory1'
                                        */
  real_T Gain3_Gain;                   /* Expression: 1/1000
                                        * Referenced by: '<Root>/Gain3'
                                        */
  real_T Integrator1_IC;               /* Expression: 0
                                        * Referenced by: '<Root>/Integrator1'
                                        */
  real_T Gain1_Gain;                   /* Expression: 1/1000/3600
                                        * Referenced by: '<Root>/Gain1'
                                        */
  real_T RPM_Value;                    /* Expression: 7329
                                        * Referenced by: '<Root>/RPM'
                                        */
  real_T Gain2_Gain;                   /* Expression: pi/30
                                        * Referenced by: '<Root>/Gain2'
                                        */
  real_T WhiteNoise_Mean;              /* Expression: 0
                                        * Referenced by: '<S1>/White Noise'
                                        */
  real_T WhiteNoise_StdDev;            /* Computed Parameter: WhiteNoise_StdDev
                                        * Referenced by: '<S1>/White Noise'
                                        */
  real_T Constant_Value_f;             /* Expression: 0
                                        * Referenced by: '<Root>/Constant'
                                        */
  real_T Constant2_Value_d;            /* Expression: 0
                                        * Referenced by: '<Root>/Constant2'
                                        */
  real_T Constant3_Value_l;            /* Expression: 0
                                        * Referenced by: '<Root>/Constant3'
                                        */
  real_T Constant4_Value;              /* Expression: 0
                                        * Referenced by: '<Root>/Constant4'
                                        */
  real_T Constant5_Value;              /* Expression: 0
                                        * Referenced by: '<Root>/Constant5'
                                        */
  real_T Constant6_Value;              /* Expression: 0
                                        * Referenced by: '<Root>/Constant6'
                                        */
  real_T Constant7_Value;              /* Expression: 0
                                        * Referenced by: '<Root>/Constant7'
                                        */
  real_T Constant8_Value;              /* Expression: 0
                                        * Referenced by: '<Root>/Constant8'
                                        */
  real_T Gain4_Gain;                   /* Expression: -1
                                        * Referenced by: '<Root>/Gain4'
                                        */
  real_T LimitFunction10ftto1000ft_Upper;/* Expression: max_height_low
                                          * Referenced by: '<S45>/Limit Function 10ft to 1000ft'
                                          */
  real_T LimitFunction10ftto1000ft_Lower;/* Expression: 10
                                          * Referenced by: '<S45>/Limit Function 10ft to 1000ft'
                                          */
  real_T Lw_Gain;                      /* Expression: 1
                                        * Referenced by: '<S17>/Lw'
                                        */
  real_T sigma_wg_Gain;                /* Expression: 0.1
                                        * Referenced by: '<S28>/sigma_wg '
                                        */
  real_T PreLookUpIndexSearchaltitude_Br[12];/* Expression: h_vec
                                              * Referenced by: '<S27>/PreLook-Up Index Search  (altitude)'
                                              */
  real_T PreLookUpIndexSearchprobofexcee[7];/* Expression: [1:7]
                                             * Referenced by: '<S27>/PreLook-Up Index Search  (prob of exceed)'
                                             */
  real_T MediumHighAltitudeIntensity_Tab[84];/* Expression: sigma_vec'
                                              * Referenced by: '<S27>/Medium//High Altitude Intensity'
                                              */
  real_T WhiteNoise_Mean_e;            /* Expression: 0
                                        * Referenced by: '<S20>/White Noise'
                                        */
  real_T WhiteNoise_StdDev_a;         /* Computed Parameter: WhiteNoise_StdDev_a
                                       * Referenced by: '<S20>/White Noise'
                                       */
  real_T LimitHeighth1000ft_UpperSat;  /* Expression: max_height_low
                                        * Referenced by: '<S28>/Limit Height h<1000ft'
                                        */
  real_T LimitHeighth1000ft_LowerSat;  /* Expression: 0
                                        * Referenced by: '<S28>/Limit Height h<1000ft'
                                        */
  real_T Lv_Gain;                      /* Expression: 1
                                        * Referenced by: '<S17>/Lv'
                                        */
  real_T TransferFcn_A[2];             /* Computed Parameter: TransferFcn_A
                                        * Referenced by: '<Root>/Transfer Fcn'
                                        */
  real_T TransferFcn_C[2];             /* Computed Parameter: TransferFcn_C
                                        * Referenced by: '<Root>/Transfer Fcn'
                                        */
  real_T TransferFcn1_A;               /* Computed Parameter: TransferFcn1_A
                                        * Referenced by: '<Root>/Transfer Fcn1'
                                        */
  real_T TransferFcn1_C;               /* Computed Parameter: TransferFcn1_C
                                        * Referenced by: '<Root>/Transfer Fcn1'
                                        */
  real_T TransferFcn1_D;               /* Computed Parameter: TransferFcn1_D
                                        * Referenced by: '<Root>/Transfer Fcn1'
                                        */
  uint32_T MediumHighAltitudeIntensity_max[2];
                          /* Computed Parameter: MediumHighAltitudeIntensity_max
                           * Referenced by: '<S27>/Medium//High Altitude Intensity'
                           */
  P_EnabledSubsystem_subsyste_m_T EnabledSubsystem_k;/* '<S8>/Enabled Subsystem' */
  P_EnabledSubsystem_subsyste_m_T EnabledSubsystem_o;/* '<S7>/Enabled Subsystem' */
  P_EnabledSubsystem_subsystem__T EnabledSubsystem_p;/* '<S6>/Enabled Subsystem' */
  P_EnabledSubsystem_subsystem__T EnabledSubsystem;/* '<S5>/Enabled Subsystem' */
};

/* Real-time Model Data Structure */
struct tag_RTM_subsystem_content_T {
  const char_T *errorStatus;
  RTWLogInfo *rtwLogInfo;
  RTWSolverInfo solverInfo;
  X_subsystem_content_T *contStates;
  int_T *periodicContStateIndices;
  real_T *periodicContStateRanges;
  real_T *derivs;
  XDis_subsystem_content_T *contStateDisabled;
  boolean_T zCCacheNeedsReset;
  boolean_T derivCacheNeedsReset;
  boolean_T CTOutputIncnstWithState;
  real_T odeY[32];
  real_T odeF[4][32];
  ODE4_IntgData intgData;

  /*
   * Sizes:
   * The following substructure contains sizes information
   * for many of the model attributes such as inputs, outputs,
   * dwork, sample times, etc.
   */
  struct {
    int_T numContStates;
    int_T numPeriodicContStates;
    int_T numSampTimes;
  } Sizes;

  /*
   * Timing:
   * The following substructure contains information regarding
   * the timing information for the model.
   */
  struct {
    uint32_T clockTick0;
    uint32_T clockTickH0;
    time_T stepSize0;
    uint32_T clockTick1;
    uint32_T clockTickH1;
    time_T tStart;
    time_T tFinal;
    SimTimeStep simTimeStep;
    boolean_T stopRequestedFlag;
    time_T *t;
    time_T tArray[2];
  } Timing;
};

/* Block parameters (default storage) */
extern P_subsystem_content_T subsystem_content_P;

/* Block signals (default storage) */
extern B_subsystem_content_T subsystem_content_B;

/* Continuous states (default storage) */
extern X_subsystem_content_T subsystem_content_X;

/* Disabled states (default storage) */
extern XDis_subsystem_content_T subsystem_content_XDis;

/* Block states (default storage) */
extern DW_subsystem_content_T subsystem_content_DW;

/* Zero-crossing (trigger) state */
extern PrevZCX_subsystem_content_T subsystem_content_PrevZCX;

/* External inputs (root inport signals with default storage) */
extern ExtU_subsystem_content_T subsystem_content_U;

/* External outputs (root outports fed by signals with default storage) */
extern ExtY_subsystem_content_T subsystem_content_Y;

/* Model entry point functions */
extern void subsystem_content_initialize(void);
extern void subsystem_content_step(void);
extern void subsystem_content_terminate(void);

/* Real-time Model object */
extern RT_MODEL_subsystem_content_T *const subsystem_content_M;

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
 * '<Root>' : 'subsystem_content'
 * '<S1>'   : 'subsystem_content/Band-Limited White Noise'
 * '<S2>'   : 'subsystem_content/Compare To Constant'
 * '<S3>'   : 'subsystem_content/Dryden Wind Turbulence Model  (Continuous (-q +r))'
 * '<S4>'   : 'subsystem_content/MATLAB Function'
 * '<S5>'   : 'subsystem_content/Subscribe'
 * '<S6>'   : 'subsystem_content/Subscribe1'
 * '<S7>'   : 'subsystem_content/Subscribe2'
 * '<S8>'   : 'subsystem_content/Subscribe3'
 * '<S9>'   : 'subsystem_content/Dryden Wind Turbulence Model  (Continuous (-q +r))/Angle Conversion'
 * '<S10>'  : 'subsystem_content/Dryden Wind Turbulence Model  (Continuous (-q +r))/Filters on angular rates'
 * '<S11>'  : 'subsystem_content/Dryden Wind Turbulence Model  (Continuous (-q +r))/Filters on velocities'
 * '<S12>'  : 'subsystem_content/Dryden Wind Turbulence Model  (Continuous (-q +r))/Length Conversion'
 * '<S13>'  : 'subsystem_content/Dryden Wind Turbulence Model  (Continuous (-q +r))/Length Conversion1'
 * '<S14>'  : 'subsystem_content/Dryden Wind Turbulence Model  (Continuous (-q +r))/RMS turbulence  intensities'
 * '<S15>'  : 'subsystem_content/Dryden Wind Turbulence Model  (Continuous (-q +r))/Select angular rates'
 * '<S16>'  : 'subsystem_content/Dryden Wind Turbulence Model  (Continuous (-q +r))/Select velocities'
 * '<S17>'  : 'subsystem_content/Dryden Wind Turbulence Model  (Continuous (-q +r))/Turbulence scale lengths'
 * '<S18>'  : 'subsystem_content/Dryden Wind Turbulence Model  (Continuous (-q +r))/Velocity Conversion'
 * '<S19>'  : 'subsystem_content/Dryden Wind Turbulence Model  (Continuous (-q +r))/Velocity Conversion2'
 * '<S20>'  : 'subsystem_content/Dryden Wind Turbulence Model  (Continuous (-q +r))/White Noise'
 * '<S21>'  : 'subsystem_content/Dryden Wind Turbulence Model  (Continuous (-q +r))/Filters on angular rates/Hpgw'
 * '<S22>'  : 'subsystem_content/Dryden Wind Turbulence Model  (Continuous (-q +r))/Filters on angular rates/Hqgw'
 * '<S23>'  : 'subsystem_content/Dryden Wind Turbulence Model  (Continuous (-q +r))/Filters on angular rates/Hrgw'
 * '<S24>'  : 'subsystem_content/Dryden Wind Turbulence Model  (Continuous (-q +r))/Filters on velocities/Hugw(s)'
 * '<S25>'  : 'subsystem_content/Dryden Wind Turbulence Model  (Continuous (-q +r))/Filters on velocities/Hvgw(s)'
 * '<S26>'  : 'subsystem_content/Dryden Wind Turbulence Model  (Continuous (-q +r))/Filters on velocities/Hwgw(s)'
 * '<S27>'  : 'subsystem_content/Dryden Wind Turbulence Model  (Continuous (-q +r))/RMS turbulence  intensities/High Altitude Intensity'
 * '<S28>'  : 'subsystem_content/Dryden Wind Turbulence Model  (Continuous (-q +r))/RMS turbulence  intensities/Low Altitude Intensity'
 * '<S29>'  : 'subsystem_content/Dryden Wind Turbulence Model  (Continuous (-q +r))/Select angular rates/Interpolate  rates'
 * '<S30>'  : 'subsystem_content/Dryden Wind Turbulence Model  (Continuous (-q +r))/Select angular rates/Low altitude  rates'
 * '<S31>'  : 'subsystem_content/Dryden Wind Turbulence Model  (Continuous (-q +r))/Select angular rates/Medium//High  altitude rates'
 * '<S32>'  : 'subsystem_content/Dryden Wind Turbulence Model  (Continuous (-q +r))/Select angular rates/Merge Subsystems'
 * '<S33>'  : 'subsystem_content/Dryden Wind Turbulence Model  (Continuous (-q +r))/Select angular rates/Interpolate  rates/wind to body transformation'
 * '<S34>'  : 'subsystem_content/Dryden Wind Turbulence Model  (Continuous (-q +r))/Select angular rates/Interpolate  rates/wind to body transformation/convert to earth coords'
 * '<S35>'  : 'subsystem_content/Dryden Wind Turbulence Model  (Continuous (-q +r))/Select angular rates/Low altitude  rates/wind to body transformation'
 * '<S36>'  : 'subsystem_content/Dryden Wind Turbulence Model  (Continuous (-q +r))/Select angular rates/Low altitude  rates/wind to body transformation/convert to earth coords'
 * '<S37>'  : 'subsystem_content/Dryden Wind Turbulence Model  (Continuous (-q +r))/Select velocities/Interpolate  velocities'
 * '<S38>'  : 'subsystem_content/Dryden Wind Turbulence Model  (Continuous (-q +r))/Select velocities/Low altitude  velocities'
 * '<S39>'  : 'subsystem_content/Dryden Wind Turbulence Model  (Continuous (-q +r))/Select velocities/Medium//High  altitude velocities'
 * '<S40>'  : 'subsystem_content/Dryden Wind Turbulence Model  (Continuous (-q +r))/Select velocities/Merge Subsystems'
 * '<S41>'  : 'subsystem_content/Dryden Wind Turbulence Model  (Continuous (-q +r))/Select velocities/Interpolate  velocities/wind to body transformation'
 * '<S42>'  : 'subsystem_content/Dryden Wind Turbulence Model  (Continuous (-q +r))/Select velocities/Interpolate  velocities/wind to body transformation/convert to earth coords'
 * '<S43>'  : 'subsystem_content/Dryden Wind Turbulence Model  (Continuous (-q +r))/Select velocities/Low altitude  velocities/wind to body transformation'
 * '<S44>'  : 'subsystem_content/Dryden Wind Turbulence Model  (Continuous (-q +r))/Select velocities/Low altitude  velocities/wind to body transformation/convert to earth coords'
 * '<S45>'  : 'subsystem_content/Dryden Wind Turbulence Model  (Continuous (-q +r))/Turbulence scale lengths/Low altitude scale length'
 * '<S46>'  : 'subsystem_content/Dryden Wind Turbulence Model  (Continuous (-q +r))/Turbulence scale lengths/Medium//High altitude scale length'
 * '<S47>'  : 'subsystem_content/Dryden Wind Turbulence Model  (Continuous (-q +r))/Turbulence scale lengths/Medium//High altitude scale length/Length Conversion'
 * '<S48>'  : 'subsystem_content/Subscribe/Enabled Subsystem'
 * '<S49>'  : 'subsystem_content/Subscribe1/Enabled Subsystem'
 * '<S50>'  : 'subsystem_content/Subscribe2/Enabled Subsystem'
 * '<S51>'  : 'subsystem_content/Subscribe3/Enabled Subsystem'
 */
#endif                                 /* subsystem_content_h_ */
