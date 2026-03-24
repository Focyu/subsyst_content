/*
 * subsystem_content.c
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

#include "subsystem_content.h"
#include "rtwtypes.h"
#include "subsystem_content_types.h"
#include "subsystem_content_private.h"
#include <string.h>
#include <math.h>
#include "rt_nonfinite.h"
#include <emmintrin.h>
#include "rmw/qos_profiles.h"
#include <stddef.h>
#include "zero_crossing_types.h"
#include "rt_defines.h"

/* Block signals (default storage) */
B_subsystem_content_T subsystem_content_B;

/* Continuous states */
X_subsystem_content_T subsystem_content_X;

/* Disabled State Vector */
XDis_subsystem_content_T subsystem_content_XDis;

/* Block states (default storage) */
DW_subsystem_content_T subsystem_content_DW;

/* Previous zero-crossings (trigger) states */
PrevZCX_subsystem_content_T subsystem_content_PrevZCX;

/* External inputs (root inport signals with default storage) */
ExtU_subsystem_content_T subsystem_content_U;

/* External outputs (root outports fed by signals with default storage) */
ExtY_subsystem_content_T subsystem_content_Y;

/* Real-time model */
static RT_MODEL_subsystem_content_T subsystem_content_M_;
RT_MODEL_subsystem_content_T *const subsystem_content_M = &subsystem_content_M_;

/* Forward declaration for local functions */
static void subsystem__Subscriber_setupImpl(const
  ros_slros2_internal_block_Sub_T *obj);
static void subsyste_Subscriber_setupImpl_g(const
  ros_slros2_internal_block_Sub_T *obj);
static void subsyst_Subscriber_setupImpl_gr(const
  ros_slros2_internal_block_Sub_T *obj);
static void subsys_Subscriber_setupImpl_gr0(const
  ros_slros2_internal_block_Sub_T *obj);
uint32_T plook_bincpa(real_T u, const real_T bp[], uint32_T maxIndex, real_T
                      *fraction, uint32_T *prevIndex)
{
  uint32_T bpIndex;

  /* Prelookup - Index and Fraction
     Index Search method: 'binary'
     Extrapolation method: 'Clip'
     Use previous index: 'on'
     Use last breakpoint for index at or above upper limit: 'on'
     Remove protection against out-of-range input in generated code: 'off'
   */
  if (u <= bp[0U]) {
    bpIndex = 0U;
    *fraction = 0.0;
  } else if (u < bp[maxIndex]) {
    bpIndex = binsearch_u32d_prevIdx(u, bp, *prevIndex, maxIndex);
    *fraction = (u - bp[bpIndex]) / (bp[bpIndex + 1U] - bp[bpIndex]);
  } else {
    bpIndex = maxIndex;
    *fraction = 0.0;
  }

  *prevIndex = bpIndex;
  return bpIndex;
}

real_T intrp2d_la_pw(const uint32_T bpIndex[], const real_T frac[], const real_T
                     table[], const uint32_T stride, const uint32_T maxIndex[])
{
  real_T y;
  real_T yL_0d0;
  uint32_T offset_1d;

  /* Column-major Interpolation 2-D
     Interpolation method: 'Linear point-slope'
     Use last breakpoint for index at or above upper limit: 'on'
     Overflow mode: 'portable wrapping'
   */
  offset_1d = bpIndex[1U] * stride + bpIndex[0U];
  if (bpIndex[0U] == maxIndex[0U]) {
    y = table[offset_1d];
  } else {
    yL_0d0 = table[offset_1d];
    y = (table[offset_1d + 1U] - yL_0d0) * frac[0U] + yL_0d0;
  }

  if (bpIndex[1U] == maxIndex[1U]) {
  } else {
    offset_1d += stride;
    if (bpIndex[0U] == maxIndex[0U]) {
      yL_0d0 = table[offset_1d];
    } else {
      yL_0d0 = table[offset_1d];
      yL_0d0 += (table[offset_1d + 1U] - yL_0d0) * frac[0U];
    }

    y += (yL_0d0 - y) * frac[1U];
  }

  return y;
}

uint32_T binsearch_u32d_prevIdx(real_T u, const real_T bp[], uint32_T startIndex,
  uint32_T maxIndex)
{
  uint32_T bpIndex;
  uint32_T found;
  uint32_T iLeft;
  uint32_T iRght;

  /* Binary Search using Previous Index */
  bpIndex = startIndex;
  iLeft = 0U;
  iRght = maxIndex;
  found = 0U;
  while (found == 0U) {
    if (u < bp[bpIndex]) {
      iRght = bpIndex - 1U;
      bpIndex = ((bpIndex + iLeft) - 1U) >> 1U;
    } else if (u < bp[bpIndex + 1U]) {
      found = 1U;
    } else {
      iLeft = bpIndex + 1U;
      bpIndex = ((bpIndex + iRght) + 1U) >> 1U;
    }
  }

  return bpIndex;
}

/*
 * This function updates continuous states using the ODE4 fixed-step
 * solver algorithm
 */
static void rt_ertODEUpdateContinuousStates(RTWSolverInfo *si )
{
  time_T t = rtsiGetT(si);
  time_T tnew = rtsiGetSolverStopTime(si);
  time_T h = rtsiGetStepSize(si);
  real_T *x = rtsiGetContStates(si);
  ODE4_IntgData *id = (ODE4_IntgData *)rtsiGetSolverData(si);
  real_T *y = id->y;
  real_T *f0 = id->f[0];
  real_T *f1 = id->f[1];
  real_T *f2 = id->f[2];
  real_T *f3 = id->f[3];
  real_T temp;
  int_T i;
  int_T nXc = 32;
  rtsiSetSimTimeStep(si,MINOR_TIME_STEP);

  /* Save the state values at time t in y, we'll use x as ynew. */
  (void) memcpy(y, x,
                (uint_T)nXc*sizeof(real_T));

  /* Assumes that rtsiSetT and ModelOutputs are up-to-date */
  /* f0 = f(t,y) */
  rtsiSetdX(si, f0);
  subsystem_content_derivatives();

  /* f1 = f(t + (h/2), y + (h/2)*f0) */
  temp = 0.5 * h;
  for (i = 0; i < nXc; i++) {
    x[i] = y[i] + (temp*f0[i]);
  }

  rtsiSetT(si, t + temp);
  rtsiSetdX(si, f1);
  subsystem_content_step();
  subsystem_content_derivatives();

  /* f2 = f(t + (h/2), y + (h/2)*f1) */
  for (i = 0; i < nXc; i++) {
    x[i] = y[i] + (temp*f1[i]);
  }

  rtsiSetdX(si, f2);
  subsystem_content_step();
  subsystem_content_derivatives();

  /* f3 = f(t + h, y + h*f2) */
  for (i = 0; i < nXc; i++) {
    x[i] = y[i] + (h*f2[i]);
  }

  rtsiSetT(si, tnew);
  rtsiSetdX(si, f3);
  subsystem_content_step();
  subsystem_content_derivatives();

  /* tnew = t + h
     ynew = y + (h/6)*(f0 + 2*f1 + 2*f2 + 2*f3) */
  temp = h / 6.0;
  for (i = 0; i < nXc; i++) {
    x[i] = y[i] + temp*(f0[i] + 2.0*f1[i] + 2.0*f2[i] + f3[i]);
  }

  rtsiSetSimTimeStep(si,MAJOR_TIME_STEP);
}

/*
 * System initialize for enable system:
 *    '<S5>/Enabled Subsystem'
 *    '<S6>/Enabled Subsystem'
 */
void subsystem_EnabledSubsystem_Init(B_EnabledSubsystem_subsystem__T *localB,
  P_EnabledSubsystem_subsystem__T *localP)
{
  /* SystemInitialize for SignalConversion generated from: '<S48>/In1' incorporates:
   *  Outport: '<S48>/Out1'
   */
  localB->In1 = localP->Out1_Y0;
}

/*
 * Output and update for enable system:
 *    '<S5>/Enabled Subsystem'
 *    '<S6>/Enabled Subsystem'
 */
void subsystem_cont_EnabledSubsystem(boolean_T rtu_Enable, const
  SL_Bus_std_msgs_Bool *rtu_In1, B_EnabledSubsystem_subsystem__T *localB)
{
  /* Outputs for Enabled SubSystem: '<S5>/Enabled Subsystem' incorporates:
   *  EnablePort: '<S48>/Enable'
   */
  if (rtu_Enable) {
    /* SignalConversion generated from: '<S48>/In1' */
    localB->In1 = *rtu_In1;
  }

  /* End of Outputs for SubSystem: '<S5>/Enabled Subsystem' */
}

/*
 * System initialize for enable system:
 *    '<S7>/Enabled Subsystem'
 *    '<S8>/Enabled Subsystem'
 */
void subsyst_EnabledSubsystem_d_Init(B_EnabledSubsystem_subsyste_g_T *localB,
  P_EnabledSubsystem_subsyste_m_T *localP)
{
  /* SystemInitialize for SignalConversion generated from: '<S50>/In1' incorporates:
   *  Outport: '<S50>/Out1'
   */
  localB->In1 = localP->Out1_Y0;
}

/*
 * Output and update for enable system:
 *    '<S7>/Enabled Subsystem'
 *    '<S8>/Enabled Subsystem'
 */
void subsystem_co_EnabledSubsystem_o(boolean_T rtu_Enable, const
  SL_Bus_std_msgs_Float64 *rtu_In1, B_EnabledSubsystem_subsyste_g_T *localB)
{
  /* Outputs for Enabled SubSystem: '<S7>/Enabled Subsystem' incorporates:
   *  EnablePort: '<S50>/Enable'
   */
  if (rtu_Enable) {
    /* SignalConversion generated from: '<S50>/In1' */
    localB->In1 = *rtu_In1;
  }

  /* End of Outputs for SubSystem: '<S7>/Enabled Subsystem' */
}

real_T rt_urand_Upu32_Yd_f_pw_snf(uint32_T *u)
{
  uint32_T hi;
  uint32_T lo;

  /* Uniform random number generator (random number between 0 and 1)

     #define IA      16807                      magic multiplier = 7^5
     #define IM      2147483647                 modulus = 2^31-1
     #define IQ      127773                     IM div IA
     #define IR      2836                       IM modulo IA
     #define S       4.656612875245797e-10      reciprocal of 2^31-1
     test = IA * (seed % IQ) - IR * (seed/IQ)
     seed = test < 0 ? (test + IM) : test
     return (seed*S)
   */
  lo = *u % 127773U * 16807U;
  hi = *u / 127773U * 2836U;
  if (lo < hi) {
    *u = 2147483647U - (hi - lo);
  } else {
    *u = lo - hi;
  }

  return (real_T)*u * 4.6566128752457969E-10;
}

real_T rt_nrand_Upu32_Yd_f_pw_snf(uint32_T *u)
{
  real_T si;
  real_T sr;
  real_T y;

  /* Normal (Gaussian) random number generator */
  do {
    sr = 2.0 * rt_urand_Upu32_Yd_f_pw_snf(u) - 1.0;
    si = 2.0 * rt_urand_Upu32_Yd_f_pw_snf(u) - 1.0;
    si = sr * sr + si * si;
  } while (si > 1.0);

  y = sqrt(-2.0 * log(si) / si) * sr;
  return y;
}

static void subsystem__Subscriber_setupImpl(const
  ros_slros2_internal_block_Sub_T *obj)
{
  rmw_qos_profile_t qos_profile;
  sJ4ih70VmKcvCeguWN0mNVF deadline;
  sJ4ih70VmKcvCeguWN0mNVF lifespan;
  sJ4ih70VmKcvCeguWN0mNVF liveliness_lease_duration;
  int32_T i;
  char_T b_zeroDelimTopic[22];
  static const char_T b_zeroDelimTopic_0[22] = "/setpoint/turbulencia";
  qos_profile = rmw_qos_profile_default;

  /* Start for MATLABSystem: '<S5>/SourceBlock' */
  deadline.sec = 0.0;
  deadline.nsec = 0.0;
  lifespan.sec = 0.0;
  lifespan.nsec = 0.0;
  liveliness_lease_duration.sec = 0.0;
  liveliness_lease_duration.nsec = 0.0;
  SET_QOS_VALUES(qos_profile, RMW_QOS_POLICY_HISTORY_KEEP_LAST, (size_t)10.0,
                 RMW_QOS_POLICY_DURABILITY_VOLATILE,
                 RMW_QOS_POLICY_RELIABILITY_RELIABLE, deadline, lifespan,
                 RMW_QOS_POLICY_LIVELINESS_AUTOMATIC, liveliness_lease_duration,
                 (bool)obj->QOSAvoidROSNamespaceConventions);
  for (i = 0; i < 22; i++) {
    /* Start for MATLABSystem: '<S5>/SourceBlock' */
    b_zeroDelimTopic[i] = b_zeroDelimTopic_0[i];
  }

  Sub_subsystem_content_58.createSubscriber(&b_zeroDelimTopic[0], qos_profile);
}

static void subsyste_Subscriber_setupImpl_g(const
  ros_slros2_internal_block_Sub_T *obj)
{
  rmw_qos_profile_t qos_profile;
  sJ4ih70VmKcvCeguWN0mNVF deadline;
  sJ4ih70VmKcvCeguWN0mNVF lifespan;
  sJ4ih70VmKcvCeguWN0mNVF liveliness_lease_duration;
  int32_T i;
  char_T b_zeroDelimTopic[22];
  static const char_T b_zeroDelimTopic_0[22] = "/setpoint/turbulencia";
  qos_profile = rmw_qos_profile_default;

  /* Start for MATLABSystem: '<S6>/SourceBlock' */
  deadline.sec = 0.0;
  deadline.nsec = 0.0;
  lifespan.sec = 0.0;
  lifespan.nsec = 0.0;
  liveliness_lease_duration.sec = 0.0;
  liveliness_lease_duration.nsec = 0.0;
  SET_QOS_VALUES(qos_profile, RMW_QOS_POLICY_HISTORY_KEEP_LAST, (size_t)10.0,
                 RMW_QOS_POLICY_DURABILITY_VOLATILE,
                 RMW_QOS_POLICY_RELIABILITY_RELIABLE, deadline, lifespan,
                 RMW_QOS_POLICY_LIVELINESS_AUTOMATIC, liveliness_lease_duration,
                 (bool)obj->QOSAvoidROSNamespaceConventions);
  for (i = 0; i < 22; i++) {
    /* Start for MATLABSystem: '<S6>/SourceBlock' */
    b_zeroDelimTopic[i] = b_zeroDelimTopic_0[i];
  }

  Sub_subsystem_content_59.createSubscriber(&b_zeroDelimTopic[0], qos_profile);
}

static void subsyst_Subscriber_setupImpl_gr(const
  ros_slros2_internal_block_Sub_T *obj)
{
  rmw_qos_profile_t qos_profile;
  sJ4ih70VmKcvCeguWN0mNVF deadline;
  sJ4ih70VmKcvCeguWN0mNVF lifespan;
  sJ4ih70VmKcvCeguWN0mNVF liveliness_lease_duration;
  int32_T i;
  char_T b_zeroDelimTopic[12];
  static const char_T b_zeroDelimTopic_0[12] = "/olas/heave";
  qos_profile = rmw_qos_profile_default;

  /* Start for MATLABSystem: '<S7>/SourceBlock' */
  deadline.sec = 0.0;
  deadline.nsec = 0.0;
  lifespan.sec = 0.0;
  lifespan.nsec = 0.0;
  liveliness_lease_duration.sec = 0.0;
  liveliness_lease_duration.nsec = 0.0;
  SET_QOS_VALUES(qos_profile, RMW_QOS_POLICY_HISTORY_KEEP_LAST, (size_t)10.0,
                 RMW_QOS_POLICY_DURABILITY_VOLATILE,
                 RMW_QOS_POLICY_RELIABILITY_RELIABLE, deadline, lifespan,
                 RMW_QOS_POLICY_LIVELINESS_AUTOMATIC, liveliness_lease_duration,
                 (bool)obj->QOSAvoidROSNamespaceConventions);
  for (i = 0; i < 12; i++) {
    /* Start for MATLABSystem: '<S7>/SourceBlock' */
    b_zeroDelimTopic[i] = b_zeroDelimTopic_0[i];
  }

  Sub_subsystem_content_60.createSubscriber(&b_zeroDelimTopic[0], qos_profile);
}

static void subsys_Subscriber_setupImpl_gr0(const
  ros_slros2_internal_block_Sub_T *obj)
{
  rmw_qos_profile_t qos_profile;
  sJ4ih70VmKcvCeguWN0mNVF deadline;
  sJ4ih70VmKcvCeguWN0mNVF lifespan;
  sJ4ih70VmKcvCeguWN0mNVF liveliness_lease_duration;
  int32_T i;
  char_T b_zeroDelimTopic[17];
  static const char_T b_zeroDelimTopic_0[17] = "/olas/pitch_rate";
  qos_profile = rmw_qos_profile_default;

  /* Start for MATLABSystem: '<S8>/SourceBlock' */
  deadline.sec = 0.0;
  deadline.nsec = 0.0;
  lifespan.sec = 0.0;
  lifespan.nsec = 0.0;
  liveliness_lease_duration.sec = 0.0;
  liveliness_lease_duration.nsec = 0.0;
  SET_QOS_VALUES(qos_profile, RMW_QOS_POLICY_HISTORY_KEEP_LAST, (size_t)10.0,
                 RMW_QOS_POLICY_DURABILITY_VOLATILE,
                 RMW_QOS_POLICY_RELIABILITY_RELIABLE, deadline, lifespan,
                 RMW_QOS_POLICY_LIVELINESS_AUTOMATIC, liveliness_lease_duration,
                 (bool)obj->QOSAvoidROSNamespaceConventions);
  for (i = 0; i < 17; i++) {
    /* Start for MATLABSystem: '<S8>/SourceBlock' */
    b_zeroDelimTopic[i] = b_zeroDelimTopic_0[i];
  }

  Sub_subsystem_content_61.createSubscriber(&b_zeroDelimTopic[0], qos_profile);
}

real_T rt_atan2d_snf(real_T u0, real_T u1)
{
  real_T y;
  if (rtIsNaN(u0) || rtIsNaN(u1)) {
    y = (rtNaN);
  } else if (rtIsInf(u0) && rtIsInf(u1)) {
    int32_T tmp;
    int32_T tmp_0;
    if (u0 > 0.0) {
      tmp = 1;
    } else {
      tmp = -1;
    }

    if (u1 > 0.0) {
      tmp_0 = 1;
    } else {
      tmp_0 = -1;
    }

    y = atan2(tmp, tmp_0);
  } else if (u1 == 0.0) {
    if (u0 > 0.0) {
      y = RT_PI / 2.0;
    } else if (u0 < 0.0) {
      y = -(RT_PI / 2.0);
    } else {
      y = 0.0;
    }
  } else {
    y = atan2(u0, u1);
  }

  return y;
}

real_T rt_powd_snf(real_T u0, real_T u1)
{
  real_T y;
  if (rtIsNaN(u0) || rtIsNaN(u1)) {
    y = (rtNaN);
  } else {
    real_T tmp;
    real_T tmp_0;
    tmp = fabs(u0);
    tmp_0 = fabs(u1);
    if (rtIsInf(u1)) {
      if (tmp == 1.0) {
        y = 1.0;
      } else if (tmp > 1.0) {
        if (u1 > 0.0) {
          y = (rtInf);
        } else {
          y = 0.0;
        }
      } else if (u1 > 0.0) {
        y = 0.0;
      } else {
        y = (rtInf);
      }
    } else if (tmp_0 == 0.0) {
      y = 1.0;
    } else if (tmp_0 == 1.0) {
      if (u1 > 0.0) {
        y = u0;
      } else {
        y = 1.0 / u0;
      }
    } else if (u1 == 2.0) {
      y = u0 * u0;
    } else if ((u1 == 0.5) && (u0 >= 0.0)) {
      y = sqrt(u0);
    } else if ((u0 < 0.0) && (u1 > floor(u1))) {
      y = (rtNaN);
    } else {
      y = pow(u0, u1);
    }
  }

  return y;
}

/* Model step function */
void subsystem_content_step(void)
{
  /* local block i/o variables */
  SL_Bus_std_msgs_Float64 rtb_SourceBlock_o2;
  SL_Bus_std_msgs_Float64 rtb_SourceBlock_o2_p;
  SL_Bus_std_msgs_Bool rtb_SourceBlock_o2_a;
  SL_Bus_std_msgs_Bool rtb_SourceBlock_o2_m;
  __m128d tmp_2;
  __m128d tmp_3;
  real_T Vd2_0[9];
  real_T rtb_RotationAnglestoDirectionCo[9];
  real_T rtb_TmpSignalConversionAtSFunct[5];
  real_T FA_b[3];
  real_T F_b[3];
  real_T rtb_Product_p[3];
  real_T wbe_b[3];
  real_T wbe_b_0[3];
  real_T frac[2];
  real_T tmp_1[2];
  real_T CD_iw_IGE;
  real_T CL_h_IGE;
  real_T CL_h_OGE;
  real_T CL_w_IGE;
  real_T CQ;
  real_T Cl;
  real_T Dtot;
  real_T FA_b_0;
  real_T FA_b_1;
  real_T FA_b_2;
  real_T FE1_b_idx_0;
  real_T FE1_b_idx_1;
  real_T FE1_b_idx_2;
  real_T FE2_b_idx_0;
  real_T FE2_b_idx_2;
  real_T Fg_b_idx_0;
  real_T Fg_b_idx_1;
  real_T Fg_b_idx_2;
  real_T Ltot;
  real_T Mcg_b_idx_0;
  real_T Mcg_b_idx_1;
  real_T Mcg_b_idx_2;
  real_T Q;
  real_T Va;
  real_T Vd2;
  real_T Vd2_tmp;
  real_T Vd2_tmp_0;
  real_T c_psi;
  real_T hh;
  real_T hw;
  real_T q_aero;
  real_T s_psi;
  real_T s_the;
  real_T u2;
  real_T u_r;
  real_T v_r;
  real_T w_r;
  int32_T i;
  uint32_T bpIndex[2];
  int8_T rtAction;
  int8_T rtPrevAction;
  boolean_T didZcEventOccur;
  boolean_T tmp;
  boolean_T tmp_0;
  if (rtmIsMajorTimeStep(subsystem_content_M)) {
    /* set solver stop time */
    if (!(subsystem_content_M->Timing.clockTick0+1)) {
      rtsiSetSolverStopTime(&subsystem_content_M->solverInfo,
                            ((subsystem_content_M->Timing.clockTickH0 + 1) *
        subsystem_content_M->Timing.stepSize0 * 4294967296.0));
    } else {
      rtsiSetSolverStopTime(&subsystem_content_M->solverInfo,
                            ((subsystem_content_M->Timing.clockTick0 + 1) *
        subsystem_content_M->Timing.stepSize0 +
        subsystem_content_M->Timing.clockTickH0 *
        subsystem_content_M->Timing.stepSize0 * 4294967296.0));
    }
  }                                    /* end MajorTimeStep */

  /* Update absolute time of base rate at minor time step */
  if (rtmIsMinorTimeStep(subsystem_content_M)) {
    subsystem_content_M->Timing.t[0] = rtsiGetT(&subsystem_content_M->solverInfo);
  }

  /* Outputs for Enabled SubSystem: '<S11>/Hugw(s)' incorporates:
   *  EnablePort: '<S24>/Enable'
   */
  /* Outputs for Enabled SubSystem: '<S10>/Hrgw' incorporates:
   *  EnablePort: '<S23>/Enable'
   */
  /* Outputs for Enabled SubSystem: '<S11>/Hvgw(s)' incorporates:
   *  EnablePort: '<S25>/Enable'
   */
  /* Outputs for Enabled SubSystem: '<S10>/Hqgw' incorporates:
   *  EnablePort: '<S22>/Enable'
   */
  /* Outputs for Enabled SubSystem: '<S11>/Hwgw(s)' incorporates:
   *  EnablePort: '<S26>/Enable'
   */
  tmp = rtmIsMajorTimeStep(subsystem_content_M);

  /* End of Outputs for SubSystem: '<S11>/Hwgw(s)' */
  /* End of Outputs for SubSystem: '<S10>/Hqgw' */
  /* End of Outputs for SubSystem: '<S11>/Hvgw(s)' */
  /* End of Outputs for SubSystem: '<S10>/Hrgw' */
  /* End of Outputs for SubSystem: '<S11>/Hugw(s)' */
  if (tmp) {
    /* RelationalOperator: '<S2>/Compare' incorporates:
     *  Constant: '<S2>/Constant'
     */
    subsystem_content_B.Compare = (subsystem_content_P.CompareToConstant_const <=
      0.0);
  }

  /* Outputs for Enabled SubSystem: '<S11>/Hugw(s)' incorporates:
   *  EnablePort: '<S24>/Enable'
   */
  /* Outputs for Enabled SubSystem: '<S10>/Hrgw' incorporates:
   *  EnablePort: '<S23>/Enable'
   */
  /* Outputs for Enabled SubSystem: '<S11>/Hvgw(s)' incorporates:
   *  EnablePort: '<S25>/Enable'
   */
  /* Outputs for Enabled SubSystem: '<S10>/Hqgw' incorporates:
   *  EnablePort: '<S22>/Enable'
   */
  /* Outputs for Enabled SubSystem: '<S11>/Hwgw(s)' incorporates:
   *  EnablePort: '<S26>/Enable'
   */
  /* Outputs for Enabled SubSystem: '<S10>/Hpgw' incorporates:
   *  EnablePort: '<S21>/Enable'
   */
  /* If: '<S15>/if Height < Max low altitude  elseif Height > Min isotropic altitude ' incorporates:
   *  If: '<S16>/if Height < Max low altitude  elseif Height > Min isotropic altitude '
   *  Integrator: '<Root>/Integrator'
   */
  tmp_0 = rtsiIsModeUpdateTimeStep(&subsystem_content_M->solverInfo);

  /* End of Outputs for SubSystem: '<S10>/Hpgw' */
  /* End of Outputs for SubSystem: '<S11>/Hwgw(s)' */
  /* End of Outputs for SubSystem: '<S10>/Hqgw' */
  /* End of Outputs for SubSystem: '<S11>/Hvgw(s)' */
  /* End of Outputs for SubSystem: '<S10>/Hrgw' */
  /* End of Outputs for SubSystem: '<S11>/Hugw(s)' */

  /* Integrator: '<Root>/Integrator' */
  if (tmp_0) {
    didZcEventOccur = (((subsystem_content_PrevZCX.Integrator_Reset_ZCE ==
                         POS_ZCSIG) != (int32_T)subsystem_content_B.Compare) &&
                       (subsystem_content_PrevZCX.Integrator_Reset_ZCE !=
                        UNINITIALIZED_ZCSIG));
    subsystem_content_PrevZCX.Integrator_Reset_ZCE = subsystem_content_B.Compare;

    /* evaluate zero-crossings and the level of the reset signal */
    if (didZcEventOccur || subsystem_content_B.Compare) {
      memcpy(&subsystem_content_X.Integrator_CSTATE[0], &subsystem_content_P.x0
             [0], 12U * sizeof(real_T));
    }
  }

  /* Integrator: '<Root>/Integrator' */
  memcpy(&subsystem_content_B.x[0], &subsystem_content_X.Integrator_CSTATE[0],
         12U * sizeof(real_T));

  /* Outport: '<Root>/Out1' */
  subsystem_content_Y.Out1 = subsystem_content_B.x[0];

  /* Outport: '<Root>/Out2' */
  subsystem_content_Y.Out2 = subsystem_content_B.x[1];

  /* Outport: '<Root>/Out3' */
  subsystem_content_Y.Out3 = subsystem_content_B.x[2];

  /* Outport: '<Root>/Out4' */
  subsystem_content_Y.Out4 = subsystem_content_B.x[3];

  /* Outport: '<Root>/Out5' */
  subsystem_content_Y.Out5 = subsystem_content_B.x[4];

  /* Outport: '<Root>/Out6' */
  subsystem_content_Y.Out6 = subsystem_content_B.x[5];

  /* Outport: '<Root>/Out7' */
  subsystem_content_Y.Out7 = subsystem_content_B.x[6];

  /* Outport: '<Root>/x_actual' */
  subsystem_content_Y.x_actual = subsystem_content_B.x[7];

  /* Outport: '<Root>/x_wp' */
  subsystem_content_Y.x_wp = subsystem_content_B.x[8];

  /* Outport: '<Root>/y_wp' */
  subsystem_content_Y.y_wp = subsystem_content_B.x[9];

  /* Outport: '<Root>/y_pos' */
  subsystem_content_Y.y_pos = subsystem_content_B.x[10];

  /* Saturate: '<Root>/Saturation' */
  if (subsystem_content_B.x[11] > subsystem_content_P.Saturation_UpperSat) {
    /* Outport: '<Root>/Out12' */
    subsystem_content_Y.Out12 = subsystem_content_P.Saturation_UpperSat;
  } else if (subsystem_content_B.x[11] < subsystem_content_P.Saturation_LowerSat)
  {
    /* Outport: '<Root>/Out12' */
    subsystem_content_Y.Out12 = subsystem_content_P.Saturation_LowerSat;
  } else {
    /* Outport: '<Root>/Out12' */
    subsystem_content_Y.Out12 = subsystem_content_B.x[11];
  }

  /* End of Saturate: '<Root>/Saturation' */
  if (tmp) {
    /* Memory: '<Root>/Memory' */
    subsystem_content_B.Memory[0] = subsystem_content_DW.Memory_PreviousInput[0];

    /* Memory: '<Root>/Memory1' */
    subsystem_content_B.Memory1[0] = subsystem_content_DW.Memory1_PreviousInput
      [0];

    /* Memory: '<Root>/Memory' */
    subsystem_content_B.Memory[1] = subsystem_content_DW.Memory_PreviousInput[1];

    /* Memory: '<Root>/Memory1' */
    subsystem_content_B.Memory1[1] = subsystem_content_DW.Memory1_PreviousInput
      [1];

    /* Memory: '<Root>/Memory' */
    subsystem_content_B.Memory[2] = subsystem_content_DW.Memory_PreviousInput[2];

    /* Memory: '<Root>/Memory1' */
    subsystem_content_B.Memory1[2] = subsystem_content_DW.Memory1_PreviousInput
      [2];
  }

  /* SignalConversion generated from: '<S4>/ SFunction ' incorporates:
   *  Inport: '<Root>/In1'
   *  Inport: '<Root>/In2'
   *  Inport: '<Root>/In3'
   *  Inport: '<Root>/In4'
   *  Inport: '<Root>/In5'
   *  MATLAB Function: '<Root>/MATLAB Function'
   */
  rtb_TmpSignalConversionAtSFunct[0] = subsystem_content_U.In1;
  rtb_TmpSignalConversionAtSFunct[1] = subsystem_content_U.In2;
  rtb_TmpSignalConversionAtSFunct[2] = subsystem_content_U.In3;
  rtb_TmpSignalConversionAtSFunct[3] = subsystem_content_U.In4;
  rtb_TmpSignalConversionAtSFunct[4] = subsystem_content_U.In5;

  /* MATLAB Function: '<Root>/MATLAB Function' incorporates:
   *  Memory: '<Root>/Memory'
   */
  u2 = fmax(fmin(rtb_TmpSignalConversionAtSFunct[1], 0.3490658503988659),
            -0.3490658503988659);
  tmp_3 = _mm_add_pd(_mm_loadu_pd(&subsystem_content_B.x[0]), _mm_loadu_pd
                     (&subsystem_content_B.Memory[0]));
  _mm_storeu_pd(&tmp_1[0], tmp_3);

  /* MATLAB Function: '<Root>/MATLAB Function' incorporates:
   *  Memory: '<Root>/Memory'
   *  Memory: '<Root>/Memory1'
   */
  w_r = subsystem_content_B.x[2] + subsystem_content_B.Memory[2];
  Va = sqrt((tmp_1[0] * tmp_1[0] + tmp_1[1] * tmp_1[1]) + w_r * w_r);
  if (Va == 0.0) {
    Va = 0.001;
  }

  u_r = rt_atan2d_snf(w_r, tmp_1[0]);
  v_r = asin(tmp_1[1] / Va);
  q_aero = subsystem_content_B.Memory1[1] + subsystem_content_B.x[4];
  Q = Va * Va * 0.6125;
  wbe_b[0] = subsystem_content_B.x[3];
  wbe_b[1] = subsystem_content_B.x[4];
  wbe_b[2] = subsystem_content_B.x[5];
  w_r = ((u_r - -0.065449846949787352) + 0.017453292519943295) *
    4.9604094530365153;
  CL_h_OGE = (((u_r - -0.074176493209759012) + 0.0087266462599716477) - (0.56 /
    Va * 0.35 * q_aero + (u_r - -0.065449846949787352) * 0.35)) *
    4.8387748917360032;
  FE1_b_idx_0 = fmax(0.001, -subsystem_content_B.x[11] - 0.0505) / 0.6977;
  CL_w_IGE = (rt_powd_snf(FE1_b_idx_0, 0.787) * 288.0 * exp(rt_powd_snf
    (FE1_b_idx_0, 0.327) * -9.14) * 0.97986308862072491 / 5.9129476540958859 +
              1.0) * w_r;
  hh = fmax(0.001, -subsystem_content_B.x[11] + 0.3475) / 0.3808;
  CL_h_IGE = (rt_powd_snf(hh, 0.787) * 288.0 * exp(rt_powd_snf(hh, 0.327) *
    -9.14) * 0.95628590200128227 / 5.35300902982722 + 1.0) * CL_h_OGE;
  CD_iw_IGE = ((1.0 - exp(rt_powd_snf(FE1_b_idx_0, 0.814) * -4.74) *
                0.97916641726789588) - exp(rt_powd_snf(FE1_b_idx_0, 0.758) *
    -3.88) * (FE1_b_idx_0 * FE1_b_idx_0)) * (CL_w_IGE * CL_w_IGE /
    21.205750411731103);
  hh = ((1.0 - exp(rt_powd_snf(hh, 0.814) * -4.74) * 0.96770634751485862) - exp
        (rt_powd_snf(hh, 0.758) * -3.88) * (hh * hh)) * (CL_h_IGE * CL_h_IGE /
    18.943803701146454);
  Dtot = ((u2 * u2 * -1.08E-5 + 0.000715 * u2) * 0.02164 + ((CD_iw_IGE * 0.0649
            + 0.00198594) + hh * 0.02164)) * Q;
  Ltot = (CL_w_IGE * 0.0649 + CL_h_IGE * 0.02164) * Q;
  CQ = -0.019 * v_r * 180.0 / 3.1415926535897931;
  Cl = sin(u_r);
  Vd2 = cos(u_r);
  Vd2_0[0] = Vd2;
  Vd2_0[3] = 0.0;
  Vd2_0[6] = -Cl;
  Vd2_0[2] = Cl;
  Vd2_0[5] = 0.0;
  Vd2_0[8] = Vd2;
  FA_b[0] = -Dtot;
  FA_b[1] = CQ * Q * 0.0649;
  FA_b[2] = -Ltot;
  Vd2_0[1] = 0.0;
  Vd2_0[4] = 1.0;
  Vd2_0[7] = 0.0;
  FA_b_0 = 0.0;
  FA_b_1 = 0.0;
  FA_b_2 = 0.0;
  for (i = 0; i < 3; i++) {
    tmp_3 = _mm_add_pd(_mm_mul_pd(_mm_loadu_pd(&Vd2_0[3 * i]), _mm_set1_pd
      (FA_b[i])), _mm_set_pd(FA_b_1, FA_b_0));
    _mm_storeu_pd(&tmp_1[0], tmp_3);
    FA_b_0 = tmp_1[0];
    FA_b_1 = tmp_1[1];
    FA_b_2 += Vd2_0[3 * i + 2] * FA_b[i];
  }

  FA_b[2] = FA_b_2;
  FA_b[1] = FA_b_1;
  FA_b[0] = FA_b_0;
  FE1_b_idx_1 = 2.0 * Va;
  Cl = ((subsystem_content_B.Memory1[0] + subsystem_content_B.x[3]) * 0.6977 /
        FE1_b_idx_1 * -2.0 + -0.0286 * v_r) + -0.5 * fmax(fmin
    (rtb_TmpSignalConversionAtSFunct[0], 0.3490658503988659),
    -0.3490658503988659);
  u2 = ((exp(FE1_b_idx_0 * -4.0) * -0.05 + -1.14 * u_r) + q_aero * 0.093 /
        FE1_b_idx_1 * -5.0) + -3.0 * u2;
  q_aero = ((subsystem_content_B.Memory1[2] + subsystem_content_B.x[5]) * 0.6977
            / FE1_b_idx_1 * -1.5 + -0.1146 * v_r) + -0.3 * fmax(fmin
    (rtb_TmpSignalConversionAtSFunct[2], 0.26179938779914941),
    -0.26179938779914941);
  hw = (25.0 - Va) * fmax(fmin(rtb_TmpSignalConversionAtSFunct[3], 1.0), 0.0) +
    Va;
  hw = 0.0021379238749737405 * hw * (hw - Va);
  Vd2 = (25.0 - Va) * fmax(fmin(rtb_TmpSignalConversionAtSFunct[4], 1.0), 0.0) +
    Va;
  Vd2 = 0.0021379238749737405 * Vd2 * (Vd2 - Va);
  FE1_b_idx_0 = hw * 0.99619469809174555;
  FE1_b_idx_1 = 0.0;
  FE1_b_idx_2 = hw * 0.087155742747658166;
  FE2_b_idx_0 = Vd2 * 0.99619469809174555;
  FE2_b_idx_2 = Vd2 * 0.087155742747658166;
  Fg_b_idx_0 = -9.81 * sin(subsystem_content_B.x[7]) * 1.2;
  _mm_storeu_pd(&tmp_1[0], _mm_mul_pd(_mm_mul_pd(_mm_mul_pd(_mm_set1_pd(9.81),
    _mm_set1_pd(cos(subsystem_content_B.x[7]))), _mm_set_pd(cos
    (subsystem_content_B.x[6]), sin(subsystem_content_B.x[6]))), _mm_set1_pd(1.2)));
  Fg_b_idx_1 = tmp_1[0];
  Fg_b_idx_2 = tmp_1[1];
  Mcg_b_idx_2 = 0.6977 * Q * 0.0649;
  Mcg_b_idx_0 = (0.0834 * FE1_b_idx_2 + -0.0834 * FE2_b_idx_2) + Mcg_b_idx_2 *
    Cl;
  Mcg_b_idx_1 = 0.093 * Q * 0.0649 * u2 + ((-0.0396 * FE1_b_idx_0 - 0.0721 *
    FE1_b_idx_2) + (-0.0396 * FE2_b_idx_0 - 0.0721 * FE2_b_idx_2));
  Mcg_b_idx_2 = ((0.0 - 0.0834 * FE1_b_idx_0) + (0.0 - -0.0834 * FE2_b_idx_0)) +
    Mcg_b_idx_2 * q_aero;
  Q = cos(subsystem_content_B.x[6]);
  hw = sin(subsystem_content_B.x[6]);
  Vd2 = cos(subsystem_content_B.x[7]);
  s_the = sin(subsystem_content_B.x[7]);
  c_psi = cos(subsystem_content_B.x[8]);
  s_psi = sin(subsystem_content_B.x[8]);
  Vd2_0[0] = Vd2 * c_psi;
  Vd2_tmp = hw * s_the;
  Vd2_0[3] = Vd2_tmp * c_psi - Q * s_psi;
  Vd2_tmp_0 = Q * s_the;
  Vd2_0[6] = Vd2_tmp_0 * c_psi + hw * s_psi;
  Vd2_0[1] = Vd2 * s_psi;
  Vd2_0[4] = Vd2_tmp * s_psi + Q * c_psi;
  Vd2_0[7] = Vd2_tmp_0 * s_psi - hw * c_psi;
  Vd2_0[2] = -s_the;
  Vd2_0[5] = hw * Vd2;
  Vd2_0[8] = Q * Vd2;
  wbe_b_0[0] = subsystem_content_B.x[0];
  wbe_b_0[1] = subsystem_content_B.x[1];
  wbe_b_0[2] = subsystem_content_B.x[2];
  Q = FE1_b_idx_0 + FE2_b_idx_0;
  Vd2 = Q;
  F_b[0] = (Fg_b_idx_0 + Q) + FA_b_0;
  FE1_b_idx_0 = 0.0;
  F_b[1] = tmp_1[0] + FA_b_1;
  Q = FE1_b_idx_2 + FE2_b_idx_2;
  F_b[2] = (tmp_1[1] + Q) + FA_b_2;
  FE1_b_idx_2 = 0.0;
  for (i = 0; i < 3; i++) {
    tmp_3 = _mm_add_pd(_mm_mul_pd(_mm_loadu_pd(&Vd2_0[3 * i]), _mm_set1_pd
      (wbe_b_0[i])), _mm_set_pd(FE1_b_idx_1, FE1_b_idx_0));
    _mm_storeu_pd(&tmp_1[0], tmp_3);
    FE1_b_idx_0 = tmp_1[0];
    FE1_b_idx_1 = tmp_1[1];
    FE1_b_idx_2 += Vd2_0[3 * i + 2] * wbe_b_0[i];
  }

  tmp_3 = _mm_sub_pd(_mm_mul_pd(_mm_set_pd(subsystem_content_B.x[0],
    subsystem_content_B.x[2]), _mm_loadu_pd(&subsystem_content_B.x[4])),
                     _mm_mul_pd(_mm_loadu_pd(&subsystem_content_B.x[1]),
    _mm_set_pd(subsystem_content_B.x[3], subsystem_content_B.x[5])));
  _mm_storeu_pd(&wbe_b_0[0], tmp_3);
  wbe_b_0[2] = subsystem_content_B.x[1] * subsystem_content_B.x[3] -
    subsystem_content_B.x[0] * subsystem_content_B.x[4];
  Vd2_0[0] = 1.0;
  _mm_storeu_pd(&tmp_1[0], _mm_mul_pd(_mm_set_pd(cos(subsystem_content_B.x[6]),
    sin(subsystem_content_B.x[6])), _mm_set1_pd(tan(subsystem_content_B.x[7]))));
  Vd2_0[3] = tmp_1[0];
  Vd2_0[6] = tmp_1[1];
  Vd2_0[1] = 0.0;
  Vd2_0[4] = cos(subsystem_content_B.x[6]);
  Vd2_0[7] = -sin(subsystem_content_B.x[6]);
  Vd2_0[2] = 0.0;
  _mm_storeu_pd(&tmp_1[0], _mm_div_pd(_mm_set_pd(cos(subsystem_content_B.x[6]),
    sin(subsystem_content_B.x[6])), _mm_set1_pd(cos(subsystem_content_B.x[7]))));
  Vd2_0[5] = tmp_1[0];
  Vd2_0[8] = tmp_1[1];
  FE2_b_idx_2 = 0.0;
  FE2_b_idx_0 = 0.0;
  hw = 0.0;
  for (i = 0; i < 3; i++) {
    tmp_3 = _mm_add_pd(_mm_mul_pd(_mm_loadu_pd(&Vd2_0[3 * i]), _mm_set1_pd
      (wbe_b[i])), _mm_set_pd(FE2_b_idx_0, FE2_b_idx_2));
    _mm_storeu_pd(&tmp_1[0], tmp_3);
    FE2_b_idx_2 = tmp_1[0];
    FE2_b_idx_0 = tmp_1[1];
    _mm_storeu_pd(&tmp_1[0], _mm_add_pd(_mm_mul_pd(_mm_set_pd
      (0.83333333333333337, Vd2_0[3 * i + 2]), _mm_set_pd(F_b[i], wbe_b[i])),
      _mm_mul_pd(_mm_set_pd(wbe_b_0[i], hw), _mm_set_pd(-1.0, 1.0))));
    hw = tmp_1[0];
    subsystem_content_B.XDOT[i] = tmp_1[1];
  }

  subsystem_content_B.XDOT[3] = ((0.023669 * Mcg_b_idx_0 + 0.001856 *
    Mcg_b_idx_2) - (-2.6338496E-5 * subsystem_content_B.x[3] + 0.000144843342 *
                    subsystem_content_B.x[5]) * subsystem_content_B.x[4]) /
    0.000191043437;
  subsystem_content_B.XDOT[4] = ((Mcg_b_idx_1 - -0.015451999999999999 *
    subsystem_content_B.x[3] * subsystem_content_B.x[5]) -
    (subsystem_content_B.x[3] * subsystem_content_B.x[3] -
     subsystem_content_B.x[5] * subsystem_content_B.x[5]) * 0.001856) / 0.017695;
  subsystem_content_B.XDOT[5] = ((-2.6338496E-5 * subsystem_content_B.x[5] +
    -7.4435989999999989E-5 * subsystem_content_B.x[3]) * subsystem_content_B.x[4]
    + (0.001856 * Mcg_b_idx_0 + 0.008217 * Mcg_b_idx_2)) / 0.000191043437;
  subsystem_content_B.XDOT[9] = FE1_b_idx_0;
  subsystem_content_B.XDOT[10] = FE1_b_idx_1;
  subsystem_content_B.XDOT[11] = FE1_b_idx_2;
  subsystem_content_B.XDOT[12] = Ltot / Dtot;
  subsystem_content_B.XDOT[19] = CQ;
  subsystem_content_B.XDOT[20] = Cl;
  subsystem_content_B.XDOT[21] = u2;
  subsystem_content_B.XDOT[22] = q_aero;
  subsystem_content_B.XDOT[23] = u_r;
  subsystem_content_B.XDOT[24] = v_r;
  subsystem_content_B.XDOT[25] = w_r;
  subsystem_content_B.XDOT[26] = CL_h_OGE;
  subsystem_content_B.XDOT[27] = CL_w_IGE;
  subsystem_content_B.XDOT[28] = CL_h_IGE;
  subsystem_content_B.XDOT[29] = CD_iw_IGE;
  subsystem_content_B.XDOT[30] = hh;
  subsystem_content_B.XDOT[6] = FE2_b_idx_2;
  subsystem_content_B.XDOT[13] = F_b[0];
  subsystem_content_B.XDOT[16] = Mcg_b_idx_0;
  subsystem_content_B.XDOT[31] = Fg_b_idx_0;
  subsystem_content_B.XDOT[34] = Vd2;
  subsystem_content_B.XDOT[37] = FA_b_0;
  subsystem_content_B.XDOT[7] = FE2_b_idx_0;
  subsystem_content_B.XDOT[14] = F_b[1];
  subsystem_content_B.XDOT[17] = Mcg_b_idx_1;
  subsystem_content_B.XDOT[32] = Fg_b_idx_1;
  subsystem_content_B.XDOT[35] = 0.0;
  subsystem_content_B.XDOT[38] = FA_b_1;
  subsystem_content_B.XDOT[8] = hw;
  subsystem_content_B.XDOT[15] = F_b[2];
  subsystem_content_B.XDOT[18] = Mcg_b_idx_2;
  subsystem_content_B.XDOT[33] = Fg_b_idx_2;
  subsystem_content_B.XDOT[36] = Q;
  subsystem_content_B.XDOT[39] = FA_b_2;

  /* Math: '<Root>/Square2' */
  w_r = subsystem_content_B.x[1] * subsystem_content_B.x[1];

  /* Product: '<Root>/Product2' incorporates:
   *  Math: '<Root>/Square'
   *  Math: '<Root>/Square1'
   *  Sqrt: '<Root>/Sqrt'
   *  Sum: '<Root>/Sum2'
   */
  subsystem_content_B.Power = sqrt((subsystem_content_B.x[0] *
    subsystem_content_B.x[0] + w_r) + subsystem_content_B.x[2] *
    subsystem_content_B.x[2]) * subsystem_content_B.XDOT[34];

  /* Gain: '<Root>/Gain3' */
  subsystem_content_B.Gain3 = subsystem_content_P.Gain3_Gain *
    subsystem_content_B.Power;
  if (tmp) {
  }

  /* Gain: '<Root>/Gain1' incorporates:
   *  Integrator: '<Root>/Integrator1'
   */
  subsystem_content_B.EnergykWh = subsystem_content_P.Gain1_Gain *
    subsystem_content_X.Integrator1_CSTATE;
  if (tmp) {
    /* ToWorkspace: '<Root>/To Workspace' */
    if (rtmIsMajorTimeStep(subsystem_content_M)) {
      rt_UpdateLogVar((LogVar *)(LogVar*)
                      (subsystem_content_DW.ToWorkspace_PWORK.LoggedData),
                      &subsystem_content_B.x[0], 0);
    }

    /* SignalConversion generated from: '<Root>/To Workspace1' incorporates:
     *  Inport: '<Root>/In1'
     *  Inport: '<Root>/In2'
     *  Inport: '<Root>/In3'
     *  Inport: '<Root>/In4'
     *  Inport: '<Root>/In5'
     */
    rtb_TmpSignalConversionAtSFunct[0] = subsystem_content_U.In1;
    rtb_TmpSignalConversionAtSFunct[1] = subsystem_content_U.In2;
    rtb_TmpSignalConversionAtSFunct[2] = subsystem_content_U.In3;
    rtb_TmpSignalConversionAtSFunct[3] = subsystem_content_U.In4;
    rtb_TmpSignalConversionAtSFunct[4] = subsystem_content_U.In5;

    /* ToWorkspace: '<Root>/To Workspace1' */
    if (rtmIsMajorTimeStep(subsystem_content_M)) {
      rt_UpdateLogVar((LogVar *)(LogVar*)
                      (subsystem_content_DW.ToWorkspace1_PWORK.LoggedData),
                      &rtb_TmpSignalConversionAtSFunct[0], 0);
    }

    /* ToWorkspace: '<Root>/To Workspace10' */
    if (rtmIsMajorTimeStep(subsystem_content_M)) {
      rt_UpdateLogVar((LogVar *)(LogVar*)
                      (subsystem_content_DW.ToWorkspace10_PWORK.LoggedData),
                      &subsystem_content_B.XDOT[25], 0);
    }

    /* ToWorkspace: '<Root>/To Workspace11' */
    if (rtmIsMajorTimeStep(subsystem_content_M)) {
      rt_UpdateLogVar((LogVar *)(LogVar*)
                      (subsystem_content_DW.ToWorkspace11_PWORK.LoggedData),
                      &subsystem_content_B.XDOT[19], 0);
    }

    /* ToWorkspace: '<Root>/To Workspace12' */
    if (rtmIsMajorTimeStep(subsystem_content_M)) {
      rt_UpdateLogVar((LogVar *)(LogVar*)
                      (subsystem_content_DW.ToWorkspace12_PWORK.LoggedData),
                      &subsystem_content_B.XDOT[26], 0);
    }

    /* ToWorkspace: '<Root>/To Workspace13' */
    if (rtmIsMajorTimeStep(subsystem_content_M)) {
      rt_UpdateLogVar((LogVar *)(LogVar*)
                      (subsystem_content_DW.ToWorkspace13_PWORK.LoggedData),
                      &subsystem_content_B.XDOT[20], 0);
    }

    /* ToWorkspace: '<Root>/To Workspace14' */
    if (rtmIsMajorTimeStep(subsystem_content_M)) {
      rt_UpdateLogVar((LogVar *)(LogVar*)
                      (subsystem_content_DW.ToWorkspace14_PWORK.LoggedData),
                      &subsystem_content_B.XDOT[21], 0);
    }

    /* ToWorkspace: '<Root>/To Workspace15' */
    if (rtmIsMajorTimeStep(subsystem_content_M)) {
      rt_UpdateLogVar((LogVar *)(LogVar*)
                      (subsystem_content_DW.ToWorkspace15_PWORK.LoggedData),
                      &subsystem_content_B.XDOT[22], 0);
    }

    /* ToWorkspace: '<Root>/To Workspace16' */
    if (rtmIsMajorTimeStep(subsystem_content_M)) {
      rt_UpdateLogVar((LogVar *)(LogVar*)
                      (subsystem_content_DW.ToWorkspace16_PWORK.LoggedData),
                      &subsystem_content_B.XDOT[23], 0);
    }

    /* ToWorkspace: '<Root>/To Workspace17' */
    if (rtmIsMajorTimeStep(subsystem_content_M)) {
      rt_UpdateLogVar((LogVar *)(LogVar*)
                      (subsystem_content_DW.ToWorkspace17_PWORK.LoggedData),
                      &subsystem_content_B.XDOT[24], 0);
    }

    /* ToWorkspace: '<Root>/To Workspace18' */
    if (rtmIsMajorTimeStep(subsystem_content_M)) {
      rt_UpdateLogVar((LogVar *)(LogVar*)
                      (subsystem_content_DW.ToWorkspace18_PWORK.LoggedData),
                      &subsystem_content_B.XDOT[28], 0);
    }

    /* ToWorkspace: '<Root>/To Workspace19' */
    if (rtmIsMajorTimeStep(subsystem_content_M)) {
      rt_UpdateLogVar((LogVar *)(LogVar*)
                      (subsystem_content_DW.ToWorkspace19_PWORK.LoggedData),
                      &subsystem_content_B.XDOT[29], 0);
    }

    /* ToWorkspace: '<Root>/To Workspace2' */
    if (rtmIsMajorTimeStep(subsystem_content_M)) {
      rt_UpdateLogVar((LogVar *)(LogVar*)
                      (subsystem_content_DW.ToWorkspace2_PWORK.LoggedData),
                      &subsystem_content_B.XDOT[12], 0);
    }

    /* ToWorkspace: '<Root>/To Workspace20' */
    if (rtmIsMajorTimeStep(subsystem_content_M)) {
      rt_UpdateLogVar((LogVar *)(LogVar*)
                      (subsystem_content_DW.ToWorkspace20_PWORK.LoggedData),
                      &subsystem_content_B.XDOT[30], 0);
    }

    /* ToWorkspace: '<Root>/To Workspace21' */
    if (rtmIsMajorTimeStep(subsystem_content_M)) {
      rt_UpdateLogVar((LogVar *)(LogVar*)
                      (subsystem_content_DW.ToWorkspace21_PWORK.LoggedData),
                      &subsystem_content_B.XDOT[31], 0);
    }

    /* ToWorkspace: '<Root>/To Workspace22' */
    if (rtmIsMajorTimeStep(subsystem_content_M)) {
      rt_UpdateLogVar((LogVar *)(LogVar*)
                      (subsystem_content_DW.ToWorkspace22_PWORK.LoggedData),
                      &subsystem_content_B.XDOT[32], 0);
    }

    /* ToWorkspace: '<Root>/To Workspace23' */
    if (rtmIsMajorTimeStep(subsystem_content_M)) {
      rt_UpdateLogVar((LogVar *)(LogVar*)
                      (subsystem_content_DW.ToWorkspace23_PWORK.LoggedData),
                      &subsystem_content_B.XDOT[33], 0);
    }

    /* ToWorkspace: '<Root>/To Workspace24' */
    if (rtmIsMajorTimeStep(subsystem_content_M)) {
      rt_UpdateLogVar((LogVar *)(LogVar*)
                      (subsystem_content_DW.ToWorkspace24_PWORK.LoggedData),
                      &subsystem_content_B.XDOT[34], 0);
    }

    /* ToWorkspace: '<Root>/To Workspace25' */
    if (rtmIsMajorTimeStep(subsystem_content_M)) {
      rt_UpdateLogVar((LogVar *)(LogVar*)
                      (subsystem_content_DW.ToWorkspace25_PWORK.LoggedData),
                      &subsystem_content_B.XDOT[35], 0);
    }

    /* ToWorkspace: '<Root>/To Workspace26' */
    if (rtmIsMajorTimeStep(subsystem_content_M)) {
      rt_UpdateLogVar((LogVar *)(LogVar*)
                      (subsystem_content_DW.ToWorkspace26_PWORK.LoggedData),
                      &subsystem_content_B.XDOT[36], 0);
    }

    /* ToWorkspace: '<Root>/To Workspace27' */
    if (rtmIsMajorTimeStep(subsystem_content_M)) {
      rt_UpdateLogVar((LogVar *)(LogVar*)
                      (subsystem_content_DW.ToWorkspace27_PWORK.LoggedData),
                      &subsystem_content_B.XDOT[37], 0);
    }

    /* ToWorkspace: '<Root>/To Workspace28' */
    if (rtmIsMajorTimeStep(subsystem_content_M)) {
      rt_UpdateLogVar((LogVar *)(LogVar*)
                      (subsystem_content_DW.ToWorkspace28_PWORK.LoggedData),
                      &subsystem_content_B.XDOT[38], 0);
    }

    /* ToWorkspace: '<Root>/To Workspace29' */
    if (rtmIsMajorTimeStep(subsystem_content_M)) {
      rt_UpdateLogVar((LogVar *)(LogVar*)
                      (subsystem_content_DW.ToWorkspace29_PWORK.LoggedData),
                      &subsystem_content_B.XDOT[39], 0);
    }

    /* ToWorkspace: '<Root>/To Workspace3' */
    if (rtmIsMajorTimeStep(subsystem_content_M)) {
      rt_UpdateLogVar((LogVar *)(LogVar*)
                      (subsystem_content_DW.ToWorkspace3_PWORK.LoggedData),
                      &subsystem_content_B.XDOT[27], 0);
    }

    /* ToWorkspace: '<Root>/To Workspace30' */
    if (rtmIsMajorTimeStep(subsystem_content_M)) {
      rt_UpdateLogVar((LogVar *)(LogVar*)
                      (subsystem_content_DW.ToWorkspace30_PWORK.LoggedData),
                      &subsystem_content_B.Gain3, 0);
    }

    /* ToWorkspace: '<Root>/To Workspace31' */
    if (rtmIsMajorTimeStep(subsystem_content_M)) {
      rt_UpdateLogVar((LogVar *)(LogVar*)
                      (subsystem_content_DW.ToWorkspace31_PWORK.LoggedData),
                      &subsystem_content_B.EnergykWh, 0);
    }
  }

  /* Product: '<Root>/Divide' incorporates:
   *  Constant: '<Root>/thrust efficiency Cp?'
   */
  subsystem_content_B.powerdemand = subsystem_content_B.Gain3 /
    subsystem_content_P.Cp;
  if (tmp) {
    /* ToWorkspace: '<Root>/To Workspace32' */
    if (rtmIsMajorTimeStep(subsystem_content_M)) {
      rt_UpdateLogVar((LogVar *)(LogVar*)
                      (subsystem_content_DW.ToWorkspace32_PWORK.LoggedData),
                      &subsystem_content_B.powerdemand, 0);
    }

    /* Gain: '<Root>/Gain2' incorporates:
     *  Constant: '<Root>/RPM'
     */
    subsystem_content_B.motorspeed = subsystem_content_P.Gain2_Gain *
      subsystem_content_P.RPM_Value;
  }

  /* Product: '<Root>/Divide1' */
  subsystem_content_B.loadtorque = subsystem_content_B.powerdemand /
    subsystem_content_B.motorspeed;
  if (tmp) {
    /* ToWorkspace: '<Root>/To Workspace33' */
    if (rtmIsMajorTimeStep(subsystem_content_M)) {
      rt_UpdateLogVar((LogVar *)(LogVar*)
                      (subsystem_content_DW.ToWorkspace33_PWORK.LoggedData),
                      &subsystem_content_B.loadtorque, 0);
    }

    /* ToWorkspace: '<Root>/To Workspace4' */
    if (rtmIsMajorTimeStep(subsystem_content_M)) {
      rt_UpdateLogVar((LogVar *)(LogVar*)
                      (subsystem_content_DW.ToWorkspace4_PWORK.LoggedData),
                      &subsystem_content_B.XDOT[13], 0);
    }

    /* ToWorkspace: '<Root>/To Workspace5' */
    if (rtmIsMajorTimeStep(subsystem_content_M)) {
      rt_UpdateLogVar((LogVar *)(LogVar*)
                      (subsystem_content_DW.ToWorkspace5_PWORK.LoggedData),
                      &subsystem_content_B.XDOT[14], 0);
    }

    /* ToWorkspace: '<Root>/To Workspace6' */
    if (rtmIsMajorTimeStep(subsystem_content_M)) {
      rt_UpdateLogVar((LogVar *)(LogVar*)
                      (subsystem_content_DW.ToWorkspace6_PWORK.LoggedData),
                      &subsystem_content_B.XDOT[15], 0);
    }

    /* ToWorkspace: '<Root>/To Workspace7' */
    if (rtmIsMajorTimeStep(subsystem_content_M)) {
      rt_UpdateLogVar((LogVar *)(LogVar*)
                      (subsystem_content_DW.ToWorkspace7_PWORK.LoggedData),
                      &subsystem_content_B.XDOT[16], 0);
    }

    /* ToWorkspace: '<Root>/To Workspace8' */
    if (rtmIsMajorTimeStep(subsystem_content_M)) {
      rt_UpdateLogVar((LogVar *)(LogVar*)
                      (subsystem_content_DW.ToWorkspace8_PWORK.LoggedData),
                      &subsystem_content_B.XDOT[17], 0);
    }

    /* ToWorkspace: '<Root>/To Workspace9' */
    if (rtmIsMajorTimeStep(subsystem_content_M)) {
      rt_UpdateLogVar((LogVar *)(LogVar*)
                      (subsystem_content_DW.ToWorkspace9_PWORK.LoggedData),
                      &subsystem_content_B.XDOT[18], 0);
    }

    /* Gain: '<S1>/Output' incorporates:
     *  RandomNumber: '<S1>/White Noise'
     */
    subsystem_content_B.Output = sqrt
      (subsystem_content_P.BandLimitedWhiteNoise_Cov) / 0.1 *
      subsystem_content_DW.NextOutput;

    /* UnitConversion: '<S9>/Unit Conversion' incorporates:
     *  Constant: '<S3>/Wind direction'
     */
    /* Unit Conversion - from: deg to: rad
       Expression: output = (0.0174533*input) + (0) */
    subsystem_content_B.UnitConversion = 0.017453292519943295 *
      subsystem_content_P.DrydenWindTurbulenceModelCont_o;
  }

  /* UnitConversion: '<S12>/Unit Conversion' incorporates:
   *  Gain: '<Root>/Gain4'
   */
  /* Unit Conversion - from: m to: ft
     Expression: output = (3.28084*input) + (0) */
  v_r = subsystem_content_P.Gain4_Gain * subsystem_content_B.x[11] *
    3.280839895013123;

  /* Saturate: '<S45>/Limit Function 10ft to 1000ft' */
  if (v_r > subsystem_content_P.LimitFunction10ftto1000ft_Upper) {
    u_r = subsystem_content_P.LimitFunction10ftto1000ft_Upper;
  } else if (v_r < subsystem_content_P.LimitFunction10ftto1000ft_Lower) {
    u_r = subsystem_content_P.LimitFunction10ftto1000ft_Lower;
  } else {
    u_r = v_r;
  }

  /* End of Saturate: '<S45>/Limit Function 10ft to 1000ft' */
  if (tmp) {
    /* UnitConversion: '<S47>/Unit Conversion' incorporates:
     *  Constant: '<S46>/Medium//High Altitude'
     */
    /* Unit Conversion - from: m to: ft
       Expression: output = (3.28084*input) + (0) */
    subsystem_content_B.UnitConversion_h = 3.280839895013123 *
      subsystem_content_P.DrydenWindTurbulenceModelContin;

    /* Gain: '<S28>/sigma_wg ' incorporates:
     *  Constant: '<S3>/Windspeed at 20ft (6m)'
     *  UnitConversion: '<S19>/Unit Conversion'
     */
    /* Unit Conversion - from: m/s to: ft/s
       Expression: output = (3.28084*input) + (0) */
    subsystem_content_B.sigma_wg = 3.280839895013123 *
      subsystem_content_P.DrydenWindTurbulenceModelCont_f *
      subsystem_content_P.sigma_wg_Gain;
  }

  /* Gain: '<S17>/Lw' */
  q_aero = subsystem_content_P.Lw_Gain * u_r;
  u2 = subsystem_content_P.Lw_Gain * subsystem_content_B.UnitConversion_h;

  /* Interpolation_n-D: '<S27>/Medium//High Altitude Intensity' incorporates:
   *  PreLookup: '<S27>/PreLook-Up Index Search  (altitude)'
   */
  bpIndex[0] = plook_bincpa(v_r,
    subsystem_content_P.PreLookUpIndexSearchaltitude_Br, 11U, &w_r,
    &subsystem_content_DW.PreLookUpIndexSearchaltitude_DW);
  if (tmp) {
    /* PreLookup: '<S27>/PreLook-Up Index Search  (prob of exceed)' incorporates:
     *  Constant: '<S27>/Probability of  Exceedance'
     */
    subsystem_content_B.PreLookUpIndexSearchprobofexc_p = plook_bincpa
      (subsystem_content_P.DrydenWindTurbulenceModelCont_c,
       subsystem_content_P.PreLookUpIndexSearchprobofexcee, 6U,
       &subsystem_content_B.PreLookUpIndexSearchprobofexcee,
       &subsystem_content_DW.PreLookUpIndexSearchprobofexcee);

    /* Sqrt: '<S20>/Sqrt1' incorporates:
     *  Constant: '<S20>/Constant1'
     */
    tmp_3 = _mm_set1_pd(sqrt(subsystem_content_P.WhiteNoise_Ts));

    /* Sqrt: '<S20>/Sqrt' incorporates:
     *  Constant: '<S20>/Constant'
     *  RandomNumber: '<S20>/White Noise'
     */
    tmp_2 = _mm_mul_pd(_mm_div_pd(_mm_set_pd(sqrt
      (subsystem_content_P.WhiteNoise_pwr[1]), sqrt
      (subsystem_content_P.WhiteNoise_pwr[0])), tmp_3), _mm_loadu_pd
                       (&subsystem_content_DW.NextOutput_g[0]));

    /* Product: '<S20>/Product' */
    _mm_storeu_pd(&subsystem_content_B.Product[0], tmp_2);

    /* Sqrt: '<S20>/Sqrt' incorporates:
     *  Constant: '<S20>/Constant'
     *  RandomNumber: '<S20>/White Noise'
     */
    tmp_3 = _mm_mul_pd(_mm_div_pd(_mm_set_pd(sqrt
      (subsystem_content_P.WhiteNoise_pwr[3]), sqrt
      (subsystem_content_P.WhiteNoise_pwr[2])), tmp_3), _mm_loadu_pd
                       (&subsystem_content_DW.NextOutput_g[2]));

    /* Product: '<S20>/Product' */
    _mm_storeu_pd(&subsystem_content_B.Product[2], tmp_3);
  }

  /* Interpolation_n-D: '<S27>/Medium//High Altitude Intensity' */
  frac[0] = w_r;
  frac[1] = subsystem_content_B.PreLookUpIndexSearchprobofexcee;
  bpIndex[1] = subsystem_content_B.PreLookUpIndexSearchprobofexc_p;
  w_r = intrp2d_la_pw(bpIndex, frac,
                      subsystem_content_P.MediumHighAltitudeIntensity_Tab, 12U,
                      subsystem_content_P.MediumHighAltitudeIntensity_max);

  /* UnitConversion: '<S18>/Unit Conversion' incorporates:
   *  MATLAB Function: '<Root>/MATLAB Function'
   */
  /* Unit Conversion - from: m/s to: ft/s
     Expression: output = (3.28084*input) + (0) */
  Va *= 3.280839895013123;
  if (tmp) {
    /* UnitConversion: '<S13>/Unit Conversion' incorporates:
     *  Constant: '<S3>/Wingspan'
     */
    /* Unit Conversion - from: m to: ft
       Expression: output = (3.28084*input) + (0) */
    subsystem_content_B.UnitConversion_e = 3.280839895013123 *
      subsystem_content_P.DrydenWindTurbulenceModelCon_cf;

    /* Outputs for Enabled SubSystem: '<S10>/Hpgw' incorporates:
     *  EnablePort: '<S21>/Enable'
     */
    if (tmp_0) {
      /* Constant: '<S10>/Constant1' */
      if (subsystem_content_P.DrydenWindTurbulenceModelCont_l > 0.0) {
        if (!subsystem_content_DW.Hpgw_MODE) {
          (void) memset(&(subsystem_content_XDis.pgw_p_CSTATE), 0,
                        2*sizeof(boolean_T));

          /* InitializeConditions for Integrator: '<S21>/pgw_p' */
          subsystem_content_X.pgw_p_CSTATE[0] = subsystem_content_P.pgw_p_IC;
          subsystem_content_X.pgw_p_CSTATE[1] = subsystem_content_P.pgw_p_IC;
          subsystem_content_DW.Hpgw_MODE = true;
        }
      } else {
        if ((((subsystem_content_M->Timing.clockTick1+
               subsystem_content_M->Timing.clockTickH1* 4294967296.0)) * 0.01) ==
            rtmGetTStart(subsystem_content_M)) {
          (void) memset(&(subsystem_content_XDis.pgw_p_CSTATE), 1,
                        2*sizeof(boolean_T));
        }

        if (subsystem_content_DW.Hpgw_MODE) {
          (void) memset(&(subsystem_content_XDis.pgw_p_CSTATE), 1,
                        2*sizeof(boolean_T));

          /* Disable for Product: '<S21>/sigma_w' incorporates:
           *  Outport: '<S21>/pgw'
           */
          subsystem_content_B.sigma_w[0] = subsystem_content_P.pgw_Y0;
          subsystem_content_B.sigma_w[1] = subsystem_content_P.pgw_Y0;
          subsystem_content_DW.Hpgw_MODE = false;
        }
      }

      /* End of Constant: '<S10>/Constant1' */
    }

    /* End of Outputs for SubSystem: '<S10>/Hpgw' */
  }

  /* Outputs for Enabled SubSystem: '<S10>/Hpgw' incorporates:
   *  EnablePort: '<S21>/Enable'
   */
  if (subsystem_content_DW.Hpgw_MODE) {
    if (rtmIsMajorTimeStep(subsystem_content_M)) {
      /* Product: '<S21>/w4' incorporates:
       *  Constant: '<S21>/Constant3'
       */
      subsystem_content_B.w4 = subsystem_content_P.Constant3_Value /
        subsystem_content_B.UnitConversion_e;

      /* Math: '<S21>/u^1//6' incorporates:
       *  Constant: '<S21>/Constant2'
       */
      if ((subsystem_content_B.w4 < 0.0) && (subsystem_content_P.Constant2_Value
           > floor(subsystem_content_P.Constant2_Value))) {
        /* Math: '<S21>/u^1//6' */
        subsystem_content_B.u16 = -rt_powd_snf(-subsystem_content_B.w4,
          subsystem_content_P.Constant2_Value);
      } else {
        /* Math: '<S21>/u^1//6' */
        subsystem_content_B.u16 = rt_powd_snf(subsystem_content_B.w4,
          subsystem_content_P.Constant2_Value);
      }

      /* End of Math: '<S21>/u^1//6' */
    }

    /* Fcn: '<S21>/sqrt(0.8//V)' */
    CL_w_IGE = sqrt(0.8 / Va);

    /* Product: '<S21>/sigma_w' incorporates:
     *  Integrator: '<S21>/pgw_p'
     */
    tmp_3 = _mm_mul_pd(_mm_set_pd(w_r, subsystem_content_B.sigma_wg),
                       _mm_loadu_pd(&subsystem_content_X.pgw_p_CSTATE[0]));

    /* Product: '<S21>/sigma_w' */
    _mm_storeu_pd(&subsystem_content_B.sigma_w[0], tmp_3);

    /* Product: '<S21>/w3' */
    CL_h_OGE = Va * subsystem_content_B.w4;

    /* Math: '<S21>/L^1//3' incorporates:
     *  Constant: '<S21>/Constant1'
     */
    if ((q_aero < 0.0) && (subsystem_content_P.Constant1_Value > floor
                           (subsystem_content_P.Constant1_Value))) {
      CL_h_IGE = -rt_powd_snf(-q_aero, subsystem_content_P.Constant1_Value);
    } else {
      CL_h_IGE = rt_powd_snf(q_aero, subsystem_content_P.Constant1_Value);
    }

    /* Product: '<S21>/w' incorporates:
     *  Fcn: '<S21>/sqrt(0.8//V)'
     *  Integrator: '<S21>/pgw_p'
     *  Math: '<S21>/L^1//3'
     *  Product: '<S21>/Lug//V1'
     *  Product: '<S21>/w1'
     *  Product: '<S21>/w2'
     *  Sum: '<S21>/Sum'
     */
    subsystem_content_B.w_k[0] = (CL_w_IGE / CL_h_IGE * subsystem_content_B.u16 *
      subsystem_content_B.Product[3] - subsystem_content_X.pgw_p_CSTATE[0]) *
      CL_h_OGE;

    /* Math: '<S21>/L^1//3' incorporates:
     *  Constant: '<S21>/Constant1'
     */
    if ((u2 < 0.0) && (subsystem_content_P.Constant1_Value > floor
                       (subsystem_content_P.Constant1_Value))) {
      CL_h_IGE = -rt_powd_snf(-u2, subsystem_content_P.Constant1_Value);
    } else {
      CL_h_IGE = rt_powd_snf(u2, subsystem_content_P.Constant1_Value);
    }

    /* Product: '<S21>/w' incorporates:
     *  Fcn: '<S21>/sqrt(0.8//V)'
     *  Integrator: '<S21>/pgw_p'
     *  Math: '<S21>/L^1//3'
     *  Product: '<S21>/Lug//V1'
     *  Product: '<S21>/w1'
     *  Product: '<S21>/w2'
     *  Sum: '<S21>/Sum'
     */
    subsystem_content_B.w_k[1] = (CL_w_IGE / CL_h_IGE * subsystem_content_B.u16 *
      subsystem_content_B.Product[3] - subsystem_content_X.pgw_p_CSTATE[1]) *
      CL_h_OGE;
  }

  /* End of Outputs for SubSystem: '<S10>/Hpgw' */

  /* Outputs for Enabled SubSystem: '<S11>/Hwgw(s)' incorporates:
   *  EnablePort: '<S26>/Enable'
   */
  if (tmp && tmp_0) {
    /* Constant: '<S11>/Constant' */
    if (subsystem_content_P.DrydenWindTurbulenceModelCont_l > 0.0) {
      if (!subsystem_content_DW.Hwgws_MODE) {
        (void) memset(&(subsystem_content_XDis.wg_p1_CSTATE), 0,
                      4*sizeof(boolean_T));

        /* InitializeConditions for Integrator: '<S26>/wg_p1' */
        subsystem_content_X.wg_p1_CSTATE[0] = subsystem_content_P.wg_p1_IC;

        /* InitializeConditions for Integrator: '<S26>/wg_p2' */
        subsystem_content_X.wg_p2_CSTATE[0] = subsystem_content_P.wg_p2_IC;

        /* InitializeConditions for Integrator: '<S26>/wg_p1' */
        subsystem_content_X.wg_p1_CSTATE[1] = subsystem_content_P.wg_p1_IC;

        /* InitializeConditions for Integrator: '<S26>/wg_p2' */
        subsystem_content_X.wg_p2_CSTATE[1] = subsystem_content_P.wg_p2_IC;
        subsystem_content_DW.Hwgws_MODE = true;
      }
    } else {
      /* Outputs for Enabled SubSystem: '<S10>/Hpgw' incorporates:
       *  EnablePort: '<S21>/Enable'
       */
      if ((((subsystem_content_M->Timing.clockTick1+
             subsystem_content_M->Timing.clockTickH1* 4294967296.0)) * 0.01) ==
          rtmGetTStart(subsystem_content_M)) {
        (void) memset(&(subsystem_content_XDis.wg_p1_CSTATE), 1,
                      4*sizeof(boolean_T));
      }

      /* End of Outputs for SubSystem: '<S10>/Hpgw' */
      if (subsystem_content_DW.Hwgws_MODE) {
        (void) memset(&(subsystem_content_XDis.wg_p1_CSTATE), 1,
                      4*sizeof(boolean_T));

        /* Disable for Product: '<S26>/Lwg//V 1' incorporates:
         *  Outport: '<S26>/wgw'
         */
        subsystem_content_B.LwgV1[0] = subsystem_content_P.wgw_Y0;
        subsystem_content_B.LwgV1[1] = subsystem_content_P.wgw_Y0;
        subsystem_content_DW.Hwgws_MODE = false;
      }
    }
  }

  if (subsystem_content_DW.Hwgws_MODE) {
    /* Product: '<S26>/Lwg//V' */
    CL_h_IGE = q_aero / Va;
    q_aero = CL_h_IGE;

    /* Product: '<S26>/w' incorporates:
     *  Gain: '<S26>/1//pi'
     *  Integrator: '<S26>/wg_p1'
     *  Product: '<S26>/Lug//V1'
     *  Sqrt: '<S26>/sqrt1'
     *  Sum: '<S26>/Sum'
     */
    subsystem_content_B.w[0] = (sqrt(subsystem_content_P.upi_Gain_e * CL_h_IGE) *
      subsystem_content_B.Product[2] - subsystem_content_X.wg_p1_CSTATE[0]) /
      CL_h_IGE;

    /* Product: '<S26>/Lwg//V' */
    CL_h_IGE = u2 / Va;

    /* Product: '<S26>/w' incorporates:
     *  Gain: '<S26>/1//pi'
     *  Integrator: '<S26>/wg_p1'
     *  Product: '<S26>/Lug//V1'
     *  Sqrt: '<S26>/sqrt1'
     *  Sum: '<S26>/Sum'
     */
    subsystem_content_B.w[1] = (sqrt(subsystem_content_P.upi_Gain_e * CL_h_IGE) *
      subsystem_content_B.Product[2] - subsystem_content_X.wg_p1_CSTATE[1]) /
      CL_h_IGE;
    if (rtmIsMajorTimeStep(subsystem_content_M)) {
      /* Sqrt: '<S26>/sqrt' incorporates:
       *  Constant: '<S26>/Constant'
       */
      subsystem_content_B.sqrt_f = sqrt(subsystem_content_P.Constant_Value_i);
    }

    /* Product: '<S26>/Lwg//V 1' incorporates:
     *  Integrator: '<S26>/wg_p2'
     */
    tmp_3 = _mm_mul_pd(_mm_set_pd(w_r, subsystem_content_B.sigma_wg),
                       _mm_loadu_pd(&subsystem_content_X.wg_p2_CSTATE[0]));

    /* Product: '<S26>/Lwg//V 1' */
    _mm_storeu_pd(&subsystem_content_B.LwgV1[0], tmp_3);

    /* Product: '<S26>/Lwg//V' incorporates:
     *  Product: '<S26>/Lwg//V '
     */
    tmp_3 = _mm_set_pd(CL_h_IGE, q_aero);

    /* Product: '<S26>/Lwg//V ' incorporates:
     *  Integrator: '<S26>/wg_p1'
     *  Integrator: '<S26>/wg_p2'
     */
    tmp_3 = _mm_div_pd(_mm_add_pd(_mm_mul_pd(_mm_mul_pd(_mm_loadu_pd
      (&subsystem_content_B.w[0]), _mm_set1_pd(subsystem_content_B.sqrt_f)),
      tmp_3), _mm_sub_pd(_mm_loadu_pd(&subsystem_content_X.wg_p1_CSTATE[0]),
                         _mm_loadu_pd(&subsystem_content_X.wg_p2_CSTATE[0]))),
                       tmp_3);

    /* Product: '<S26>/w ' */
    _mm_storeu_pd(&subsystem_content_B.w_m[0], tmp_3);
  }

  /* End of Outputs for SubSystem: '<S11>/Hwgw(s)' */

  /* Outputs for Enabled SubSystem: '<S10>/Hqgw' incorporates:
   *  EnablePort: '<S22>/Enable'
   */
  if (tmp && tmp_0) {
    /* Constant: '<S10>/Constant2' */
    if (subsystem_content_P.DrydenWindTurbulenceModelCont_l > 0.0) {
      if (!subsystem_content_DW.Hqgw_MODE) {
        (void) memset(&(subsystem_content_XDis.qgw_p_CSTATE), 0,
                      2*sizeof(boolean_T));

        /* InitializeConditions for Integrator: '<S22>/qgw_p' */
        subsystem_content_X.qgw_p_CSTATE[0] = subsystem_content_P.qgw_p_IC;
        subsystem_content_X.qgw_p_CSTATE[1] = subsystem_content_P.qgw_p_IC;
        subsystem_content_DW.Hqgw_MODE = true;
      }
    } else {
      /* Outputs for Enabled SubSystem: '<S10>/Hpgw' incorporates:
       *  EnablePort: '<S21>/Enable'
       */
      if ((((subsystem_content_M->Timing.clockTick1+
             subsystem_content_M->Timing.clockTickH1* 4294967296.0)) * 0.01) ==
          rtmGetTStart(subsystem_content_M)) {
        (void) memset(&(subsystem_content_XDis.qgw_p_CSTATE), 1,
                      2*sizeof(boolean_T));
      }

      /* End of Outputs for SubSystem: '<S10>/Hpgw' */
      if (subsystem_content_DW.Hqgw_MODE) {
        (void) memset(&(subsystem_content_XDis.qgw_p_CSTATE), 1,
                      2*sizeof(boolean_T));

        /* Disable for UnaryMinus: '<S22>/Unary Minus' incorporates:
         *  Outport: '<S22>/qgw'
         */
        subsystem_content_B.UnaryMinus[0] = subsystem_content_P.qgw_Y0;
        subsystem_content_B.UnaryMinus[1] = subsystem_content_P.qgw_Y0;
        subsystem_content_DW.Hqgw_MODE = false;
      }
    }

    /* End of Constant: '<S10>/Constant2' */
  }

  if (subsystem_content_DW.Hqgw_MODE) {
    /* Gain: '<S22>/pi//4' */
    CL_h_OGE = subsystem_content_P.pi4_Gain * Va;

    /* Product: '<S22>/w' incorporates:
     *  Integrator: '<S22>/qgw_p'
     *  Product: '<S22>/wg//V'
     *  Sum: '<S22>/Sum'
     */
    CL_w_IGE = (subsystem_content_B.LwgV1[0] / Va -
                subsystem_content_X.qgw_p_CSTATE[0]) * (CL_h_OGE /
      subsystem_content_B.UnitConversion_e);
    subsystem_content_B.w_i2[0] = CL_w_IGE;

    /* UnaryMinus: '<S22>/Unary Minus' */
    subsystem_content_B.UnaryMinus[0] = -CL_w_IGE;

    /* Product: '<S22>/w' incorporates:
     *  Integrator: '<S22>/qgw_p'
     *  Product: '<S22>/wg//V'
     *  Sum: '<S22>/Sum'
     */
    CL_w_IGE = (subsystem_content_B.LwgV1[1] / Va -
                subsystem_content_X.qgw_p_CSTATE[1]) * (CL_h_OGE /
      subsystem_content_B.UnitConversion_e);
    subsystem_content_B.w_i2[1] = CL_w_IGE;

    /* UnaryMinus: '<S22>/Unary Minus' */
    subsystem_content_B.UnaryMinus[1] = -CL_w_IGE;
  }

  /* End of Outputs for SubSystem: '<S10>/Hqgw' */

  /* Saturate: '<S28>/Limit Height h<1000ft' */
  if (v_r > subsystem_content_P.LimitHeighth1000ft_UpperSat) {
    CL_h_IGE = subsystem_content_P.LimitHeighth1000ft_UpperSat;
  } else if (v_r < subsystem_content_P.LimitHeighth1000ft_LowerSat) {
    CL_h_IGE = subsystem_content_P.LimitHeighth1000ft_LowerSat;
  } else {
    CL_h_IGE = v_r;
  }

  /* Fcn: '<S28>/Low Altitude Intensity' incorporates:
   *  Saturate: '<S28>/Limit Height h<1000ft'
   */
  CL_w_IGE = 0.000823 * CL_h_IGE + 0.177;
  if (CL_w_IGE < 0.0) {
    CL_h_IGE = -rt_powd_snf(-CL_w_IGE, 0.4);
  } else {
    CL_h_IGE = rt_powd_snf(CL_w_IGE, 0.4);
  }

  /* Product: '<S28>/sigma_ug, sigma_vg' incorporates:
   *  Fcn: '<S28>/Low Altitude Intensity'
   */
  CL_h_OGE = 1.0 / CL_h_IGE * subsystem_content_B.sigma_wg;

  /* Fcn: '<S45>/Low Altitude Scale Length' */
  CL_w_IGE = 0.000823 * u_r + 0.177;
  if (CL_w_IGE < 0.0) {
    CL_h_IGE = -rt_powd_snf(-CL_w_IGE, 1.2);
  } else {
    CL_h_IGE = rt_powd_snf(CL_w_IGE, 1.2);
  }

  CL_w_IGE = u_r / CL_h_IGE;

  /* End of Fcn: '<S45>/Low Altitude Scale Length' */

  /* Gain: '<S17>/Lv' */
  q_aero = subsystem_content_P.Lv_Gain * CL_w_IGE;
  u2 = subsystem_content_P.Lv_Gain * subsystem_content_B.UnitConversion_h;

  /* Outputs for Enabled SubSystem: '<S11>/Hvgw(s)' incorporates:
   *  EnablePort: '<S25>/Enable'
   */
  if (tmp && tmp_0) {
    /* Constant: '<S11>/Constant' */
    if (subsystem_content_P.DrydenWindTurbulenceModelCont_l > 0.0) {
      if (!subsystem_content_DW.Hvgws_MODE) {
        (void) memset(&(subsystem_content_XDis.vg_p1_CSTATE), 0,
                      4*sizeof(boolean_T));

        /* InitializeConditions for Integrator: '<S25>/vg_p1' */
        subsystem_content_X.vg_p1_CSTATE[0] = subsystem_content_P.vg_p1_IC;

        /* InitializeConditions for Integrator: '<S25>/vgw_p2' */
        subsystem_content_X.vgw_p2_CSTATE[0] = subsystem_content_P.vgw_p2_IC;

        /* InitializeConditions for Integrator: '<S25>/vg_p1' */
        subsystem_content_X.vg_p1_CSTATE[1] = subsystem_content_P.vg_p1_IC;

        /* InitializeConditions for Integrator: '<S25>/vgw_p2' */
        subsystem_content_X.vgw_p2_CSTATE[1] = subsystem_content_P.vgw_p2_IC;
        subsystem_content_DW.Hvgws_MODE = true;
      }
    } else {
      /* Outputs for Enabled SubSystem: '<S10>/Hpgw' incorporates:
       *  EnablePort: '<S21>/Enable'
       */
      if ((((subsystem_content_M->Timing.clockTick1+
             subsystem_content_M->Timing.clockTickH1* 4294967296.0)) * 0.01) ==
          rtmGetTStart(subsystem_content_M)) {
        (void) memset(&(subsystem_content_XDis.vg_p1_CSTATE), 1,
                      4*sizeof(boolean_T));
      }

      /* End of Outputs for SubSystem: '<S10>/Hpgw' */
      if (subsystem_content_DW.Hvgws_MODE) {
        (void) memset(&(subsystem_content_XDis.vg_p1_CSTATE), 1,
                      4*sizeof(boolean_T));

        /* Disable for Product: '<S25>/w 1' incorporates:
         *  Outport: '<S25>/vgw'
         */
        subsystem_content_B.w1[0] = subsystem_content_P.vgw_Y0;
        subsystem_content_B.w1[1] = subsystem_content_P.vgw_Y0;
        subsystem_content_DW.Hvgws_MODE = false;
      }
    }
  }

  if (subsystem_content_DW.Hvgws_MODE) {
    /* Product: '<S25>/Lvg//V' */
    CL_h_IGE = q_aero / Va;

    /* Product: '<S25>/w' incorporates:
     *  Gain: '<S25>/(1//pi)'
     *  Integrator: '<S25>/vg_p1'
     *  Product: '<S25>/Lug//V1'
     *  Sqrt: '<S25>/sqrt'
     *  Sum: '<S25>/Sum'
     */
    u_r = (sqrt(subsystem_content_P.upi_Gain_n * CL_h_IGE) *
           subsystem_content_B.Product[1] - subsystem_content_X.vg_p1_CSTATE[0])
      / CL_h_IGE;
    subsystem_content_B.w_h[0] = u_r;

    /* Product: '<S25>/w ' incorporates:
     *  Gain: '<S25>/sqrt(3)'
     *  Integrator: '<S25>/vg_p1'
     *  Integrator: '<S25>/vgw_p2'
     *  Product: '<S25>/Lvg//V '
     *  Sum: '<S25>/Sum1'
     */
    subsystem_content_B.w_l[0] = (u_r * CL_h_IGE *
      subsystem_content_P.sqrt3_Gain + (subsystem_content_X.vg_p1_CSTATE[0] -
      subsystem_content_X.vgw_p2_CSTATE[0])) / CL_h_IGE;

    /* Product: '<S25>/Lvg//V' */
    CL_h_IGE = u2 / Va;

    /* Product: '<S25>/w' incorporates:
     *  Gain: '<S25>/(1//pi)'
     *  Integrator: '<S25>/vg_p1'
     *  Product: '<S25>/Lug//V1'
     *  Sqrt: '<S25>/sqrt'
     *  Sum: '<S25>/Sum'
     */
    u_r = (sqrt(subsystem_content_P.upi_Gain_n * CL_h_IGE) *
           subsystem_content_B.Product[1] - subsystem_content_X.vg_p1_CSTATE[1])
      / CL_h_IGE;
    subsystem_content_B.w_h[1] = u_r;

    /* Product: '<S25>/w ' incorporates:
     *  Gain: '<S25>/sqrt(3)'
     *  Integrator: '<S25>/vg_p1'
     *  Integrator: '<S25>/vgw_p2'
     *  Product: '<S25>/Lvg//V '
     *  Sum: '<S25>/Sum1'
     */
    subsystem_content_B.w_l[1] = (u_r * CL_h_IGE *
      subsystem_content_P.sqrt3_Gain + (subsystem_content_X.vg_p1_CSTATE[1] -
      subsystem_content_X.vgw_p2_CSTATE[1])) / CL_h_IGE;

    /* Product: '<S25>/w 1' incorporates:
     *  Integrator: '<S25>/vgw_p2'
     */
    tmp_3 = _mm_mul_pd(_mm_set_pd(w_r, CL_h_OGE), _mm_loadu_pd
                       (&subsystem_content_X.vgw_p2_CSTATE[0]));

    /* Product: '<S25>/w 1' */
    _mm_storeu_pd(&subsystem_content_B.w1[0], tmp_3);
  }

  /* End of Outputs for SubSystem: '<S11>/Hvgw(s)' */

  /* Outputs for Enabled SubSystem: '<S10>/Hrgw' incorporates:
   *  EnablePort: '<S23>/Enable'
   */
  if (tmp && tmp_0) {
    /* Constant: '<S10>/Constant3' */
    if (subsystem_content_P.DrydenWindTurbulenceModelCont_l > 0.0) {
      if (!subsystem_content_DW.Hrgw_MODE) {
        (void) memset(&(subsystem_content_XDis.rgw_p_CSTATE), 0,
                      2*sizeof(boolean_T));

        /* InitializeConditions for Integrator: '<S23>/rgw_p' */
        subsystem_content_X.rgw_p_CSTATE[0] = subsystem_content_P.rgw_p_IC;
        subsystem_content_X.rgw_p_CSTATE[1] = subsystem_content_P.rgw_p_IC;
        subsystem_content_DW.Hrgw_MODE = true;
      }
    } else {
      /* Outputs for Enabled SubSystem: '<S10>/Hpgw' incorporates:
       *  EnablePort: '<S21>/Enable'
       */
      if ((((subsystem_content_M->Timing.clockTick1+
             subsystem_content_M->Timing.clockTickH1* 4294967296.0)) * 0.01) ==
          rtmGetTStart(subsystem_content_M)) {
        (void) memset(&(subsystem_content_XDis.rgw_p_CSTATE), 1,
                      2*sizeof(boolean_T));
      }

      /* End of Outputs for SubSystem: '<S10>/Hpgw' */
      if (subsystem_content_DW.Hrgw_MODE) {
        (void) memset(&(subsystem_content_XDis.rgw_p_CSTATE), 1,
                      2*sizeof(boolean_T));

        /* Disable for Product: '<S23>/w' incorporates:
         *  Outport: '<S23>/rgw'
         */
        subsystem_content_B.w_i[0] = subsystem_content_P.rgw_Y0;
        subsystem_content_B.w_i[1] = subsystem_content_P.rgw_Y0;
        subsystem_content_DW.Hrgw_MODE = false;
      }
    }

    /* End of Constant: '<S10>/Constant3' */
  }

  if (subsystem_content_DW.Hrgw_MODE) {
    /* Product: '<S23>/vg//V' incorporates:
     *  Gain: '<S23>/pi//3'
     *  Integrator: '<S23>/rgw_p'
     *  Product: '<S23>/w'
     */
    tmp_3 = _mm_mul_pd(_mm_sub_pd(_mm_div_pd(_mm_loadu_pd
      (&subsystem_content_B.w1[0]), _mm_set1_pd(Va)), _mm_loadu_pd
      (&subsystem_content_X.rgw_p_CSTATE[0])), _mm_div_pd(_mm_set1_pd
      (subsystem_content_P.pi3_Gain * Va), _mm_set1_pd
      (subsystem_content_B.UnitConversion_e)));

    /* Product: '<S23>/w' */
    _mm_storeu_pd(&subsystem_content_B.w_i[0], tmp_3);
  }

  /* End of Outputs for SubSystem: '<S10>/Hrgw' */

  /* Outputs for Enabled SubSystem: '<S11>/Hugw(s)' incorporates:
   *  EnablePort: '<S24>/Enable'
   */
  if (tmp && tmp_0) {
    /* Constant: '<S11>/Constant' */
    if (subsystem_content_P.DrydenWindTurbulenceModelCont_l > 0.0) {
      if (!subsystem_content_DW.Hugws_MODE) {
        (void) memset(&(subsystem_content_XDis.ug_p_CSTATE), 0,
                      2*sizeof(boolean_T));

        /* InitializeConditions for Integrator: '<S24>/ug_p' */
        subsystem_content_X.ug_p_CSTATE[0] = subsystem_content_P.ug_p_IC;
        subsystem_content_X.ug_p_CSTATE[1] = subsystem_content_P.ug_p_IC;
        subsystem_content_DW.Hugws_MODE = true;
      }
    } else {
      /* Outputs for Enabled SubSystem: '<S10>/Hpgw' incorporates:
       *  EnablePort: '<S21>/Enable'
       */
      if ((((subsystem_content_M->Timing.clockTick1+
             subsystem_content_M->Timing.clockTickH1* 4294967296.0)) * 0.01) ==
          rtmGetTStart(subsystem_content_M)) {
        (void) memset(&(subsystem_content_XDis.ug_p_CSTATE), 1,
                      2*sizeof(boolean_T));
      }

      /* End of Outputs for SubSystem: '<S10>/Hpgw' */
      if (subsystem_content_DW.Hugws_MODE) {
        (void) memset(&(subsystem_content_XDis.ug_p_CSTATE), 1,
                      2*sizeof(boolean_T));

        /* Disable for Product: '<S24>/w1' incorporates:
         *  Outport: '<S24>/ugw'
         */
        subsystem_content_B.w1_c[0] = subsystem_content_P.ugw_Y0;
        subsystem_content_B.w1_c[1] = subsystem_content_P.ugw_Y0;
        subsystem_content_DW.Hugws_MODE = false;
      }
    }
  }

  if (subsystem_content_DW.Hugws_MODE) {
    /* Product: '<S24>/Lug//V' */
    q_aero = CL_w_IGE / Va;
    u2 = subsystem_content_B.UnitConversion_h / Va;

    /* Sqrt: '<S24>/sqrt' incorporates:
     *  Gain: '<S24>/(2//pi)'
     *  Integrator: '<S24>/ug_p'
     *  Product: '<S24>/Lug//V1'
     */
    tmp_3 = _mm_div_pd(_mm_sub_pd(_mm_mul_pd(_mm_set_pd(sqrt
      (subsystem_content_P.upi_Gain * u2), sqrt(subsystem_content_P.upi_Gain *
      q_aero)), _mm_set1_pd(subsystem_content_B.Product[0])), _mm_loadu_pd
      (&subsystem_content_X.ug_p_CSTATE[0])), _mm_set_pd(u2, q_aero));

    /* Product: '<S24>/w' */
    _mm_storeu_pd(&subsystem_content_B.w_a[0], tmp_3);

    /* Integrator: '<S24>/ug_p' incorporates:
     *  Product: '<S24>/w1'
     */
    tmp_3 = _mm_mul_pd(_mm_loadu_pd(&subsystem_content_X.ug_p_CSTATE[0]),
                       _mm_set_pd(w_r, CL_h_OGE));

    /* Product: '<S24>/w1' */
    _mm_storeu_pd(&subsystem_content_B.w1_c[0], tmp_3);
  }

  /* End of Outputs for SubSystem: '<S11>/Hugw(s)' */

  /* Angle2Dcm: '<Root>/Rotation Angles to Direction Cosine Matrix' */
  w_r = cos(subsystem_content_B.x[6]);
  Va = sin(subsystem_content_B.x[6]);
  CL_h_OGE = -sin(subsystem_content_B.x[6]);
  u_r = cos(subsystem_content_B.x[6]);
  Ltot = cos(subsystem_content_B.x[7]);
  FA_b_1 = -sin(subsystem_content_B.x[7]);
  CL_w_IGE = sin(subsystem_content_B.x[7]);
  u2 = cos(subsystem_content_B.x[7]);
  q_aero = cos(subsystem_content_B.x[8]);
  CL_h_IGE = sin(subsystem_content_B.x[8]);
  CD_iw_IGE = -sin(subsystem_content_B.x[8]);
  CQ = cos(subsystem_content_B.x[8]);
  hh = 0.0 * CL_w_IGE + Ltot;
  Dtot = 0.0 * u2 + FA_b_1;
  Cl = q_aero * 0.0;
  FA_b_0 = 0.0 * Ltot;
  Ltot = (FA_b_0 + Cl) + CL_h_IGE * CL_w_IGE;
  q_aero += CL_h_IGE * 0.0;
  FA_b_1 *= 0.0;
  CL_h_IGE = (FA_b_1 + Cl) + CL_h_IGE * u2;
  Cl = CD_iw_IGE * 0.0;
  CL_w_IGE = (FA_b_0 + Cl) + CL_w_IGE * CQ;
  CD_iw_IGE += CQ * 0.0;
  u2 = (FA_b_1 + Cl) + CQ * u2;
  CQ = Dtot * 0.0;
  rtb_RotationAnglestoDirectionCo[0] = (hh * w_r + 0.0 * CL_h_OGE) + CQ;
  Cl = CL_h_IGE * 0.0;
  rtb_RotationAnglestoDirectionCo[1] = (w_r * Ltot + CL_h_OGE * q_aero) + Cl;
  FA_b_0 = u2 * 0.0;
  rtb_RotationAnglestoDirectionCo[2] = (w_r * CL_w_IGE + CL_h_OGE * CD_iw_IGE) +
    FA_b_0;
  rtb_RotationAnglestoDirectionCo[3] = (hh * Va + 0.0 * u_r) + CQ;
  rtb_RotationAnglestoDirectionCo[4] = (Va * Ltot + q_aero * u_r) + Cl;
  rtb_RotationAnglestoDirectionCo[5] = (Va * CL_w_IGE + u_r * CD_iw_IGE) +
    FA_b_0;
  rtb_RotationAnglestoDirectionCo[6] = hh * 0.0 + Dtot;
  rtb_RotationAnglestoDirectionCo[7] = (Ltot * 0.0 + q_aero * 0.0) + CL_h_IGE;
  rtb_RotationAnglestoDirectionCo[8] = (CL_w_IGE * 0.0 + CD_iw_IGE * 0.0) + u2;

  /* If: '<S15>/if Height < Max low altitude  elseif Height > Min isotropic altitude ' incorporates:
   *  Gain: '<S31>/Gain'
   *  Product: '<S29>/Product1'
   *  Product: '<S34>/Product1'
   *  Product: '<S34>/Product2'
   *  Product: '<S36>/Product1'
   *  Product: '<S36>/Product2'
   *  Sum: '<S29>/Sum2'
   *  Sum: '<S29>/Sum3'
   *  Sum: '<S34>/Sum'
   *  Sum: '<S36>/Sum'
   */
  rtPrevAction = subsystem_content_DW.ifHeightMaxlowaltitudeelseifHei;
  if (tmp_0) {
    if (v_r <= 1000.0) {
      rtAction = 0;
    } else if (v_r >= 2000.0) {
      rtAction = 1;
    } else {
      rtAction = 2;
    }

    subsystem_content_DW.ifHeightMaxlowaltitudeelseifHei = rtAction;
  } else {
    rtAction = subsystem_content_DW.ifHeightMaxlowaltitudeelseifHei;
  }

  if (rtPrevAction != rtAction) {
    rtsiSetBlockStateForSolverChangedAtMajorStep
      (&subsystem_content_M->solverInfo, true);
  }

  switch (rtAction) {
   case 0:
    /* Outputs for IfAction SubSystem: '<S15>/Low altitude  rates' incorporates:
     *  ActionPort: '<S30>/Action Port'
     */
    /* SignalConversion generated from: '<S35>/Vector Concatenate' */
    rtb_Product_p[2] = subsystem_content_B.w_i[0];

    /* Trigonometry: '<S36>/Trigonometric Function1' */
    Va = sin(subsystem_content_B.UnitConversion);
    w_r = cos(subsystem_content_B.UnitConversion);
    _mm_storeu_pd(&rtb_Product_p[0], _mm_add_pd(_mm_mul_pd(_mm_set_pd(Va,
      subsystem_content_B.sigma_w[0]), _mm_set_pd(subsystem_content_B.sigma_w[0],
      w_r)), _mm_mul_pd(_mm_mul_pd(_mm_set_pd(subsystem_content_B.UnaryMinus[0],
      Va), _mm_set_pd(w_r, subsystem_content_B.UnaryMinus[0])), _mm_set_pd(1.0,
      -1.0))));

    /* Product: '<S35>/Product' incorporates:
     *  Angle2Dcm: '<Root>/Rotation Angles to Direction Cosine Matrix'
     *  Concatenate: '<S35>/Vector Concatenate'
     *  Product: '<S36>/Product1'
     *  Product: '<S36>/Product2'
     *  Reshape: '<S35>/Reshape1'
     *  Sum: '<S36>/Sum'
     */
    w_r = 0.0;
    Va = 0.0;
    CL_h_OGE = 0.0;
    for (i = 0; i < 3; i++) {
      tmp_3 = _mm_add_pd(_mm_mul_pd(_mm_loadu_pd
        (&rtb_RotationAnglestoDirectionCo[3 * i]), _mm_set1_pd(rtb_Product_p[i])),
                         _mm_set_pd(Va, w_r));
      _mm_storeu_pd(&tmp_1[0], tmp_3);
      w_r = tmp_1[0];
      Va = tmp_1[1];
      CL_h_OGE += rtb_RotationAnglestoDirectionCo[3 * i + 2] * rtb_Product_p[i];
    }

    wbe_b[2] = CL_h_OGE;
    wbe_b[1] = Va;
    wbe_b[0] = w_r;

    /* End of Product: '<S35>/Product' */
    /* End of Outputs for SubSystem: '<S15>/Low altitude  rates' */
    break;

   case 1:
    /* Outputs for IfAction SubSystem: '<S15>/Medium//High  altitude rates' incorporates:
     *  ActionPort: '<S31>/Action Port'
     */
    _mm_storeu_pd(&wbe_b[0], _mm_mul_pd(_mm_set1_pd
      (subsystem_content_P.Gain_Gain), _mm_set_pd
      (subsystem_content_B.UnaryMinus[1], subsystem_content_B.sigma_w[1])));

    /* Gain: '<S31>/Gain' */
    wbe_b[2] = subsystem_content_P.Gain_Gain * subsystem_content_B.w_i[1];

    /* End of Outputs for SubSystem: '<S15>/Medium//High  altitude rates' */
    break;

   default:
    /* Outputs for IfAction SubSystem: '<S15>/Interpolate  rates' incorporates:
     *  ActionPort: '<S29>/Action Port'
     */
    /* Trigonometry: '<S34>/Trigonometric Function' */
    Va = sin(subsystem_content_B.UnitConversion);
    w_r = cos(subsystem_content_B.UnitConversion);
    _mm_storeu_pd(&wbe_b[0], _mm_add_pd(_mm_mul_pd(_mm_set_pd(Va,
      subsystem_content_B.sigma_w[0]), _mm_set_pd(subsystem_content_B.sigma_w[0],
      w_r)), _mm_mul_pd(_mm_mul_pd(_mm_set_pd(subsystem_content_B.UnaryMinus[0],
      Va), _mm_set_pd(w_r, subsystem_content_B.UnaryMinus[0])), _mm_set_pd(1.0,
      -1.0))));

    /* SignalConversion generated from: '<S33>/Vector Concatenate' incorporates:
     *  Product: '<S34>/Product1'
     *  Product: '<S34>/Product2'
     *  Sum: '<S34>/Sum'
     */
    wbe_b[2] = subsystem_content_B.w_i[0];

    /* Product: '<S33>/Product' incorporates:
     *  Angle2Dcm: '<Root>/Rotation Angles to Direction Cosine Matrix'
     *  Concatenate: '<S33>/Vector Concatenate'
     */
    w_r = 0.0;
    Va = 0.0;
    CL_h_OGE = 0.0;
    for (i = 0; i < 3; i++) {
      tmp_3 = _mm_add_pd(_mm_mul_pd(_mm_loadu_pd
        (&rtb_RotationAnglestoDirectionCo[3 * i]), _mm_set1_pd(wbe_b[i])),
                         _mm_set_pd(Va, w_r));
      _mm_storeu_pd(&tmp_1[0], tmp_3);
      w_r = tmp_1[0];
      Va = tmp_1[1];
      CL_h_OGE += rtb_RotationAnglestoDirectionCo[3 * i + 2] * wbe_b[i];
    }

    rtb_Product_p[2] = CL_h_OGE;
    rtb_Product_p[1] = Va;
    rtb_Product_p[0] = w_r;

    /* Sum: '<S29>/Sum1' incorporates:
     *  Constant: '<S29>/max_height_low'
     */
    Va = v_r - subsystem_content_P.max_height_low_Value;

    /* Sum: '<S29>/Sum' incorporates:
     *  Constant: '<S29>/max_height_low'
     *  Constant: '<S29>/min_height_high'
     */
    w_r = subsystem_content_P.min_height_high_Value -
      subsystem_content_P.max_height_low_Value;
    tmp_3 = _mm_add_pd(_mm_div_pd(_mm_mul_pd(_mm_sub_pd(_mm_set_pd
      (subsystem_content_B.UnaryMinus[1], subsystem_content_B.sigma_w[1]),
      _mm_loadu_pd(&rtb_Product_p[0])), _mm_set1_pd(Va)), _mm_set1_pd(w_r)),
                       _mm_loadu_pd(&rtb_Product_p[0]));
    _mm_storeu_pd(&wbe_b[0], tmp_3);

    /* Sum: '<S29>/Sum3' incorporates:
     *  Product: '<S29>/Product1'
     *  Product: '<S33>/Product'
     *  Sum: '<S29>/Sum2'
     */
    wbe_b[2] = (subsystem_content_B.w_i[1] - CL_h_OGE) * Va / w_r + CL_h_OGE;

    /* End of Outputs for SubSystem: '<S15>/Interpolate  rates' */
    break;
  }

  /* If: '<S16>/if Height < Max low altitude  elseif Height > Min isotropic altitude ' incorporates:
   *  Gain: '<S39>/Gain'
   *  Product: '<S37>/Product1'
   *  Product: '<S42>/Product1'
   *  Product: '<S42>/Product2'
   *  Product: '<S44>/Product1'
   *  Product: '<S44>/Product2'
   *  Sum: '<S37>/Sum2'
   *  Sum: '<S37>/Sum3'
   *  Sum: '<S42>/Sum'
   *  Sum: '<S44>/Sum'
   */
  rtPrevAction = subsystem_content_DW.ifHeightMaxlowaltitudeelseifH_b;
  if (tmp_0) {
    if (v_r <= 1000.0) {
      rtAction = 0;
    } else if (v_r >= 2000.0) {
      rtAction = 1;
    } else {
      rtAction = 2;
    }

    subsystem_content_DW.ifHeightMaxlowaltitudeelseifH_b = rtAction;
  } else {
    rtAction = subsystem_content_DW.ifHeightMaxlowaltitudeelseifH_b;
  }

  if (rtPrevAction != rtAction) {
    rtsiSetBlockStateForSolverChangedAtMajorStep
      (&subsystem_content_M->solverInfo, true);
  }

  switch (rtAction) {
   case 0:
    /* Outputs for IfAction SubSystem: '<S16>/Low altitude  velocities' incorporates:
     *  ActionPort: '<S38>/Action Port'
     */
    /* SignalConversion generated from: '<S43>/Vector Concatenate' */
    rtb_Product_p[2] = subsystem_content_B.LwgV1[0];

    /* Trigonometry: '<S44>/Trigonometric Function' */
    Va = sin(subsystem_content_B.UnitConversion);
    v_r = cos(subsystem_content_B.UnitConversion);
    _mm_storeu_pd(&rtb_Product_p[0], _mm_add_pd(_mm_mul_pd(_mm_set_pd(Va,
      subsystem_content_B.w1_c[0]), _mm_set_pd(subsystem_content_B.w1_c[0], v_r)),
      _mm_mul_pd(_mm_mul_pd(_mm_set_pd(subsystem_content_B.w1[0], Va),
      _mm_set_pd(v_r, subsystem_content_B.w1[0])), _mm_set_pd(1.0, -1.0))));

    /* Product: '<S43>/Product' incorporates:
     *  Angle2Dcm: '<Root>/Rotation Angles to Direction Cosine Matrix'
     *  Concatenate: '<S43>/Vector Concatenate'
     *  Product: '<S44>/Product1'
     *  Product: '<S44>/Product2'
     *  Reshape: '<S43>/Reshape1'
     *  Sum: '<S44>/Sum'
     */
    FA_b_0 = 0.0;
    FA_b_1 = 0.0;
    FA_b_2 = 0.0;
    for (i = 0; i < 3; i++) {
      tmp_3 = _mm_add_pd(_mm_mul_pd(_mm_loadu_pd
        (&rtb_RotationAnglestoDirectionCo[3 * i]), _mm_set1_pd(rtb_Product_p[i])),
                         _mm_set_pd(FA_b_1, FA_b_0));
      _mm_storeu_pd(&tmp_1[0], tmp_3);
      FA_b_0 = tmp_1[0];
      FA_b_1 = tmp_1[1];
      FA_b_2 += rtb_RotationAnglestoDirectionCo[3 * i + 2] * rtb_Product_p[i];
    }

    FA_b[2] = FA_b_2;
    FA_b[1] = FA_b_1;
    FA_b[0] = FA_b_0;

    /* End of Product: '<S43>/Product' */
    /* End of Outputs for SubSystem: '<S16>/Low altitude  velocities' */
    break;

   case 1:
    /* Outputs for IfAction SubSystem: '<S16>/Medium//High  altitude velocities' incorporates:
     *  ActionPort: '<S39>/Action Port'
     */
    _mm_storeu_pd(&FA_b[0], _mm_mul_pd(_mm_set1_pd
      (subsystem_content_P.Gain_Gain_n), _mm_set_pd(subsystem_content_B.w1[1],
      subsystem_content_B.w1_c[1])));

    /* Gain: '<S39>/Gain' */
    FA_b[2] = subsystem_content_P.Gain_Gain_n * subsystem_content_B.LwgV1[1];

    /* End of Outputs for SubSystem: '<S16>/Medium//High  altitude velocities' */
    break;

   default:
    /* Outputs for IfAction SubSystem: '<S16>/Interpolate  velocities' incorporates:
     *  ActionPort: '<S37>/Action Port'
     */
    /* Trigonometry: '<S42>/Trigonometric Function' */
    Va = sin(subsystem_content_B.UnitConversion);
    w_r = cos(subsystem_content_B.UnitConversion);
    _mm_storeu_pd(&FA_b[0], _mm_add_pd(_mm_mul_pd(_mm_set_pd(Va,
      subsystem_content_B.w1_c[0]), _mm_set_pd(subsystem_content_B.w1_c[0], w_r)),
      _mm_mul_pd(_mm_mul_pd(_mm_set_pd(subsystem_content_B.w1[0], Va),
      _mm_set_pd(w_r, subsystem_content_B.w1[0])), _mm_set_pd(1.0, -1.0))));

    /* SignalConversion generated from: '<S41>/Vector Concatenate' incorporates:
     *  Product: '<S42>/Product1'
     *  Product: '<S42>/Product2'
     *  Sum: '<S42>/Sum'
     */
    FA_b[2] = subsystem_content_B.LwgV1[0];

    /* Product: '<S41>/Product' incorporates:
     *  Angle2Dcm: '<Root>/Rotation Angles to Direction Cosine Matrix'
     *  Concatenate: '<S41>/Vector Concatenate'
     */
    w_r = 0.0;
    Va = 0.0;
    CL_h_OGE = 0.0;
    for (i = 0; i < 3; i++) {
      tmp_3 = _mm_add_pd(_mm_mul_pd(_mm_loadu_pd
        (&rtb_RotationAnglestoDirectionCo[3 * i]), _mm_set1_pd(FA_b[i])),
                         _mm_set_pd(Va, w_r));
      _mm_storeu_pd(&tmp_1[0], tmp_3);
      w_r = tmp_1[0];
      Va = tmp_1[1];
      CL_h_OGE += rtb_RotationAnglestoDirectionCo[3 * i + 2] * FA_b[i];
    }

    rtb_Product_p[2] = CL_h_OGE;
    rtb_Product_p[1] = Va;
    rtb_Product_p[0] = w_r;

    /* Sum: '<S37>/Sum1' incorporates:
     *  Constant: '<S37>/max_height_low'
     */
    Va = v_r - subsystem_content_P.max_height_low_Value_a;

    /* Sum: '<S37>/Sum' incorporates:
     *  Constant: '<S37>/max_height_low'
     *  Constant: '<S37>/min_height_high'
     */
    v_r = subsystem_content_P.min_height_high_Value_a -
      subsystem_content_P.max_height_low_Value_a;
    tmp_3 = _mm_add_pd(_mm_div_pd(_mm_mul_pd(_mm_sub_pd(_mm_set_pd
      (subsystem_content_B.w1[1], subsystem_content_B.w1_c[1]), _mm_loadu_pd
      (&rtb_Product_p[0])), _mm_set1_pd(Va)), _mm_set1_pd(v_r)), _mm_loadu_pd
                       (&rtb_Product_p[0]));
    _mm_storeu_pd(&FA_b[0], tmp_3);

    /* Sum: '<S37>/Sum3' incorporates:
     *  Product: '<S37>/Product1'
     *  Product: '<S41>/Product'
     *  Sum: '<S37>/Sum2'
     */
    FA_b[2] = (subsystem_content_B.LwgV1[1] - CL_h_OGE) * Va / v_r + CL_h_OGE;

    /* End of Outputs for SubSystem: '<S16>/Interpolate  velocities' */
    break;
  }

  /* UnitConversion: '<S3>/Unit Conversion' */
  /* Unit Conversion - from: ft/s to: m/s
     Expression: output = (0.3048*input) + (0) */
  tmp_3 = _mm_mul_pd(_mm_set1_pd(0.3048), _mm_loadu_pd(&FA_b[0]));
  _mm_storeu_pd(&FA_b[0], tmp_3);
  FA_b[2] *= 0.3048;
  if (tmp) {
    /* MATLABSystem: '<S5>/SourceBlock' */
    subsystem_content_B.SourceBlock_o1_gp =
      Sub_subsystem_content_58.getLatestMessage(&rtb_SourceBlock_o2_m);

    /* Outputs for Enabled SubSystem: '<S5>/Enabled Subsystem' */
    subsystem_cont_EnabledSubsystem(subsystem_content_B.SourceBlock_o1_gp,
      &rtb_SourceBlock_o2_m, &subsystem_content_B.EnabledSubsystem);

    /* End of Outputs for SubSystem: '<S5>/Enabled Subsystem' */

    /* MATLABSystem: '<S6>/SourceBlock' */
    subsystem_content_B.SourceBlock_o1_g4 =
      Sub_subsystem_content_59.getLatestMessage(&rtb_SourceBlock_o2_a);

    /* Outputs for Enabled SubSystem: '<S6>/Enabled Subsystem' */
    subsystem_cont_EnabledSubsystem(subsystem_content_B.SourceBlock_o1_g4,
      &rtb_SourceBlock_o2_a, &subsystem_content_B.EnabledSubsystem_p);

    /* End of Outputs for SubSystem: '<S6>/Enabled Subsystem' */

    /* MATLABSystem: '<S7>/SourceBlock' */
    subsystem_content_B.SourceBlock_o1_g =
      Sub_subsystem_content_60.getLatestMessage(&rtb_SourceBlock_o2_p);

    /* Outputs for Enabled SubSystem: '<S7>/Enabled Subsystem' */
    subsystem_co_EnabledSubsystem_o(subsystem_content_B.SourceBlock_o1_g,
      &rtb_SourceBlock_o2_p, &subsystem_content_B.EnabledSubsystem_o);

    /* End of Outputs for SubSystem: '<S7>/Enabled Subsystem' */

    /* MATLABSystem: '<S8>/SourceBlock' */
    subsystem_content_B.SourceBlock_o1 =
      Sub_subsystem_content_61.getLatestMessage(&rtb_SourceBlock_o2);

    /* Outputs for Enabled SubSystem: '<S8>/Enabled Subsystem' */
    subsystem_co_EnabledSubsystem_o(subsystem_content_B.SourceBlock_o1,
      &rtb_SourceBlock_o2, &subsystem_content_B.EnabledSubsystem_k);

    /* End of Outputs for SubSystem: '<S8>/Enabled Subsystem' */
  }

  /* Switch: '<Root>/Switch' incorporates:
   *  Constant: '<Root>/Constant'
   */
  if (!subsystem_content_B.EnabledSubsystem.In1.data) {
    FA_b[0] = subsystem_content_P.Constant_Value_f;
    FA_b[1] = subsystem_content_P.Constant_Value_f;
    FA_b[2] = subsystem_content_P.Constant_Value_f;
  }

  /* End of Switch: '<Root>/Switch' */

  /* TransferFcn: '<Root>/Transfer Fcn' */
  u_r = subsystem_content_P.TransferFcn_C[0] *
    subsystem_content_X.TransferFcn_CSTATE[0] +
    subsystem_content_P.TransferFcn_C[1] *
    subsystem_content_X.TransferFcn_CSTATE[1];

  /* Switch: '<Root>/Switch2' incorporates:
   *  Constant: '<Root>/Constant3'
   */
  if (!(subsystem_content_B.EnabledSubsystem_o.In1.data != 0.0)) {
    u_r = subsystem_content_P.Constant3_Value_l;
  }

  /* End of Switch: '<Root>/Switch2' */

  /* Sum: '<Root>/Sum' incorporates:
   *  Constant: '<Root>/Constant7'
   */
  tmp_3 = _mm_add_pd(_mm_loadu_pd(&FA_b[0]), _mm_set_pd(u_r,
    subsystem_content_P.Constant7_Value));

  /* Sum: '<Root>/Sum' incorporates:
   *  Constant: '<Root>/Constant8'
   */
  _mm_storeu_pd(&subsystem_content_B.Sum[0], tmp_3);
  subsystem_content_B.Sum[2] = FA_b[2] + subsystem_content_P.Constant8_Value;

  /* Switch: '<Root>/Switch1' incorporates:
   *  Constant: '<Root>/Constant2'
   */
  if (!subsystem_content_B.EnabledSubsystem_p.In1.data) {
    wbe_b[0] = subsystem_content_P.Constant2_Value_d;
    wbe_b[1] = subsystem_content_P.Constant2_Value_d;
    wbe_b[2] = subsystem_content_P.Constant2_Value_d;
  }

  /* End of Switch: '<Root>/Switch1' */

  /* Sum: '<Root>/Sum1' incorporates:
   *  Constant: '<Root>/Constant5'
   */
  subsystem_content_B.Sum1[0] = wbe_b[0] + subsystem_content_P.Constant5_Value;

  /* Switch: '<Root>/Switch3' incorporates:
   *  Constant: '<Root>/Constant4'
   *  TransferFcn: '<Root>/Transfer Fcn1'
   */
  if (subsystem_content_B.EnabledSubsystem_k.In1.data != 0.0) {
    CL_h_IGE = subsystem_content_P.TransferFcn1_C *
      subsystem_content_X.TransferFcn1_CSTATE +
      subsystem_content_P.TransferFcn1_D * subsystem_content_B.Output;
  } else {
    CL_h_IGE = subsystem_content_P.Constant4_Value;
  }

  /* Sum: '<Root>/Sum1' incorporates:
   *  Constant: '<Root>/Constant6'
   *  Switch: '<Root>/Switch3'
   */
  tmp_3 = _mm_add_pd(_mm_loadu_pd(&wbe_b[1]), _mm_set_pd
                     (subsystem_content_P.Constant6_Value, CL_h_IGE));

  /* Sum: '<Root>/Sum1' */
  _mm_storeu_pd(&subsystem_content_B.Sum1[1], tmp_3);
  if (rtmIsMajorTimeStep(subsystem_content_M)) {
    /* Matfile logging */
    rt_UpdateTXYLogVars(subsystem_content_M->rtwLogInfo,
                        (subsystem_content_M->Timing.t));
  }                                    /* end MajorTimeStep */

  if (rtmIsMajorTimeStep(subsystem_content_M)) {
    if (rtmIsMajorTimeStep(subsystem_content_M)) {
      /* Update for Memory: '<Root>/Memory' incorporates:
       *  Sum: '<Root>/Sum'
       */
      subsystem_content_DW.Memory_PreviousInput[0] = subsystem_content_B.Sum[0];

      /* Update for Memory: '<Root>/Memory1' incorporates:
       *  Sum: '<Root>/Sum1'
       */
      subsystem_content_DW.Memory1_PreviousInput[0] = subsystem_content_B.Sum1[0];

      /* Update for Memory: '<Root>/Memory' incorporates:
       *  Sum: '<Root>/Sum'
       */
      subsystem_content_DW.Memory_PreviousInput[1] = subsystem_content_B.Sum[1];

      /* Update for Memory: '<Root>/Memory1' incorporates:
       *  Sum: '<Root>/Sum1'
       */
      subsystem_content_DW.Memory1_PreviousInput[1] = subsystem_content_B.Sum1[1];

      /* Update for Memory: '<Root>/Memory' incorporates:
       *  Sum: '<Root>/Sum'
       */
      subsystem_content_DW.Memory_PreviousInput[2] = subsystem_content_B.Sum[2];

      /* Update for Memory: '<Root>/Memory1' incorporates:
       *  Sum: '<Root>/Sum1'
       */
      subsystem_content_DW.Memory1_PreviousInput[2] = subsystem_content_B.Sum1[2];

      /* Update for RandomNumber: '<S1>/White Noise' */
      subsystem_content_DW.NextOutput = rt_nrand_Upu32_Yd_f_pw_snf
        (&subsystem_content_DW.RandSeed) * subsystem_content_P.WhiteNoise_StdDev
        + subsystem_content_P.WhiteNoise_Mean;

      /* Update for RandomNumber: '<S20>/White Noise' */
      subsystem_content_DW.NextOutput_g[0] = rt_nrand_Upu32_Yd_f_pw_snf
        (&subsystem_content_DW.RandSeed_a[0]) *
        subsystem_content_P.WhiteNoise_StdDev_a +
        subsystem_content_P.WhiteNoise_Mean_e;
      subsystem_content_DW.NextOutput_g[1] = rt_nrand_Upu32_Yd_f_pw_snf
        (&subsystem_content_DW.RandSeed_a[1]) *
        subsystem_content_P.WhiteNoise_StdDev_a +
        subsystem_content_P.WhiteNoise_Mean_e;
      subsystem_content_DW.NextOutput_g[2] = rt_nrand_Upu32_Yd_f_pw_snf
        (&subsystem_content_DW.RandSeed_a[2]) *
        subsystem_content_P.WhiteNoise_StdDev_a +
        subsystem_content_P.WhiteNoise_Mean_e;
      subsystem_content_DW.NextOutput_g[3] = rt_nrand_Upu32_Yd_f_pw_snf
        (&subsystem_content_DW.RandSeed_a[3]) *
        subsystem_content_P.WhiteNoise_StdDev_a +
        subsystem_content_P.WhiteNoise_Mean_e;
    }
  }                                    /* end MajorTimeStep */

  if (rtmIsMajorTimeStep(subsystem_content_M)) {
    /* signal main to stop simulation */
    {                                  /* Sample time: [0.0s, 0.0s] */
      if ((rtmGetTFinal(subsystem_content_M)!=-1) &&
          !((rtmGetTFinal(subsystem_content_M)-
             (((subsystem_content_M->Timing.clockTick1+
                subsystem_content_M->Timing.clockTickH1* 4294967296.0)) * 0.01))
            > (((subsystem_content_M->Timing.clockTick1+
                 subsystem_content_M->Timing.clockTickH1* 4294967296.0)) * 0.01)
            * (DBL_EPSILON))) {
        rtmSetErrorStatus(subsystem_content_M, "Simulation finished");
      }
    }

    rt_ertODEUpdateContinuousStates(&subsystem_content_M->solverInfo);

    /* Update absolute time for base rate */
    /* The "clockTick0" counts the number of times the code of this task has
     * been executed. The absolute time is the multiplication of "clockTick0"
     * and "Timing.stepSize0". Size of "clockTick0" ensures timer will not
     * overflow during the application lifespan selected.
     * Timer of this task consists of two 32 bit unsigned integers.
     * The two integers represent the low bits Timing.clockTick0 and the high bits
     * Timing.clockTickH0. When the low bit overflows to 0, the high bits increment.
     */
    if (!(++subsystem_content_M->Timing.clockTick0)) {
      ++subsystem_content_M->Timing.clockTickH0;
    }

    subsystem_content_M->Timing.t[0] = rtsiGetSolverStopTime
      (&subsystem_content_M->solverInfo);

    {
      /* Update absolute timer for sample time: [0.01s, 0.0s] */
      /* The "clockTick1" counts the number of times the code of this task has
       * been executed. The resolution of this integer timer is 0.01, which is the step size
       * of the task. Size of "clockTick1" ensures timer will not overflow during the
       * application lifespan selected.
       * Timer of this task consists of two 32 bit unsigned integers.
       * The two integers represent the low bits Timing.clockTick1 and the high bits
       * Timing.clockTickH1. When the low bit overflows to 0, the high bits increment.
       */
      subsystem_content_M->Timing.clockTick1++;
      if (!subsystem_content_M->Timing.clockTick1) {
        subsystem_content_M->Timing.clockTickH1++;
      }
    }
  }                                    /* end MajorTimeStep */
}

/* Derivatives for root system: '<Root>' */
void subsystem_content_derivatives(void)
{
  XDot_subsystem_content_T *_rtXdot;
  real_T tmp[2];
  _rtXdot = ((XDot_subsystem_content_T *) subsystem_content_M->derivs);

  /* Derivatives for Integrator: '<Root>/Integrator' */
  if (!subsystem_content_B.Compare) {
    memcpy(&_rtXdot->Integrator_CSTATE[0], &subsystem_content_B.XDOT[0], 12U *
           sizeof(real_T));
  } else {
    /* level reset is active */
    memset(&_rtXdot->Integrator_CSTATE[0], 0, 12U * sizeof(real_T));
  }

  /* End of Derivatives for Integrator: '<Root>/Integrator' */

  /* Derivatives for Integrator: '<Root>/Integrator1' */
  _rtXdot->Integrator1_CSTATE = subsystem_content_B.Power;

  /* Derivatives for Enabled SubSystem: '<S10>/Hpgw' */
  if (subsystem_content_DW.Hpgw_MODE) {
    /* Derivatives for Integrator: '<S21>/pgw_p' */
    _rtXdot->pgw_p_CSTATE[0] = subsystem_content_B.w_k[0];
    _rtXdot->pgw_p_CSTATE[1] = subsystem_content_B.w_k[1];
  } else {
    {
      real_T *dx;
      int_T i1;
      dx = &(((XDot_subsystem_content_T *) subsystem_content_M->derivs)
             ->pgw_p_CSTATE[0]);
      for (i1=0; i1 < 2; i1++) {
        dx[i1] = 0.0;
      }
    }
  }

  /* End of Derivatives for SubSystem: '<S10>/Hpgw' */

  /* Derivatives for Enabled SubSystem: '<S11>/Hwgw(s)' */
  if (subsystem_content_DW.Hwgws_MODE) {
    /* Derivatives for Integrator: '<S26>/wg_p1' */
    _rtXdot->wg_p1_CSTATE[0] = subsystem_content_B.w[0];

    /* Derivatives for Integrator: '<S26>/wg_p2' */
    _rtXdot->wg_p2_CSTATE[0] = subsystem_content_B.w_m[0];

    /* Derivatives for Integrator: '<S26>/wg_p1' */
    _rtXdot->wg_p1_CSTATE[1] = subsystem_content_B.w[1];

    /* Derivatives for Integrator: '<S26>/wg_p2' */
    _rtXdot->wg_p2_CSTATE[1] = subsystem_content_B.w_m[1];
  } else {
    {
      real_T *dx;
      int_T i1;
      dx = &(((XDot_subsystem_content_T *) subsystem_content_M->derivs)
             ->wg_p1_CSTATE[0]);
      for (i1=0; i1 < 4; i1++) {
        dx[i1] = 0.0;
      }
    }
  }

  /* End of Derivatives for SubSystem: '<S11>/Hwgw(s)' */

  /* Derivatives for Enabled SubSystem: '<S10>/Hqgw' */
  if (subsystem_content_DW.Hqgw_MODE) {
    /* Derivatives for Integrator: '<S22>/qgw_p' */
    _rtXdot->qgw_p_CSTATE[0] = subsystem_content_B.w_i2[0];
    _rtXdot->qgw_p_CSTATE[1] = subsystem_content_B.w_i2[1];
  } else {
    {
      real_T *dx;
      int_T i1;
      dx = &(((XDot_subsystem_content_T *) subsystem_content_M->derivs)
             ->qgw_p_CSTATE[0]);
      for (i1=0; i1 < 2; i1++) {
        dx[i1] = 0.0;
      }
    }
  }

  /* End of Derivatives for SubSystem: '<S10>/Hqgw' */

  /* Derivatives for Enabled SubSystem: '<S11>/Hvgw(s)' */
  if (subsystem_content_DW.Hvgws_MODE) {
    /* Derivatives for Integrator: '<S25>/vg_p1' */
    _rtXdot->vg_p1_CSTATE[0] = subsystem_content_B.w_h[0];

    /* Derivatives for Integrator: '<S25>/vgw_p2' */
    _rtXdot->vgw_p2_CSTATE[0] = subsystem_content_B.w_l[0];

    /* Derivatives for Integrator: '<S25>/vg_p1' */
    _rtXdot->vg_p1_CSTATE[1] = subsystem_content_B.w_h[1];

    /* Derivatives for Integrator: '<S25>/vgw_p2' */
    _rtXdot->vgw_p2_CSTATE[1] = subsystem_content_B.w_l[1];
  } else {
    {
      real_T *dx;
      int_T i1;
      dx = &(((XDot_subsystem_content_T *) subsystem_content_M->derivs)
             ->vg_p1_CSTATE[0]);
      for (i1=0; i1 < 4; i1++) {
        dx[i1] = 0.0;
      }
    }
  }

  /* End of Derivatives for SubSystem: '<S11>/Hvgw(s)' */

  /* Derivatives for Enabled SubSystem: '<S10>/Hrgw' */
  if (subsystem_content_DW.Hrgw_MODE) {
    /* Derivatives for Integrator: '<S23>/rgw_p' */
    _rtXdot->rgw_p_CSTATE[0] = subsystem_content_B.w_i[0];
    _rtXdot->rgw_p_CSTATE[1] = subsystem_content_B.w_i[1];
  } else {
    {
      real_T *dx;
      int_T i1;
      dx = &(((XDot_subsystem_content_T *) subsystem_content_M->derivs)
             ->rgw_p_CSTATE[0]);
      for (i1=0; i1 < 2; i1++) {
        dx[i1] = 0.0;
      }
    }
  }

  /* End of Derivatives for SubSystem: '<S10>/Hrgw' */

  /* Derivatives for Enabled SubSystem: '<S11>/Hugw(s)' */
  if (subsystem_content_DW.Hugws_MODE) {
    /* Derivatives for Integrator: '<S24>/ug_p' */
    _rtXdot->ug_p_CSTATE[0] = subsystem_content_B.w_a[0];
    _rtXdot->ug_p_CSTATE[1] = subsystem_content_B.w_a[1];
  } else {
    {
      real_T *dx;
      int_T i1;
      dx = &(((XDot_subsystem_content_T *) subsystem_content_M->derivs)
             ->ug_p_CSTATE[0]);
      for (i1=0; i1 < 2; i1++) {
        dx[i1] = 0.0;
      }
    }
  }

  /* End of Derivatives for SubSystem: '<S11>/Hugw(s)' */

  /* Derivatives for TransferFcn: '<Root>/Transfer Fcn' */
  _rtXdot->TransferFcn_CSTATE[0] = 0.0;
  _rtXdot->TransferFcn_CSTATE[0] += subsystem_content_P.TransferFcn_A[0] *
    subsystem_content_X.TransferFcn_CSTATE[0];
  _rtXdot->TransferFcn_CSTATE[1] = 0.0;
  _rtXdot->TransferFcn_CSTATE[0] += subsystem_content_P.TransferFcn_A[1] *
    subsystem_content_X.TransferFcn_CSTATE[1];
  _mm_storeu_pd(&tmp[0], _mm_add_pd(_mm_set_pd(_rtXdot->TransferFcn_CSTATE[0],
    subsystem_content_X.TransferFcn_CSTATE[0]), _mm_set_pd
    (subsystem_content_B.Output, _rtXdot->TransferFcn_CSTATE[1])));
  _rtXdot->TransferFcn_CSTATE[1] = tmp[0];
  _rtXdot->TransferFcn_CSTATE[0] = tmp[1];

  /* Derivatives for TransferFcn: '<Root>/Transfer Fcn1' */
  _rtXdot->TransferFcn1_CSTATE = 0.0;
  _rtXdot->TransferFcn1_CSTATE += subsystem_content_P.TransferFcn1_A *
    subsystem_content_X.TransferFcn1_CSTATE;
  _rtXdot->TransferFcn1_CSTATE += subsystem_content_B.Output;
}

/* Model initialize function */
void subsystem_content_initialize(void)
{
  /* Registration code */

  /* initialize real-time model */
  (void) memset((void *)subsystem_content_M, 0,
                sizeof(RT_MODEL_subsystem_content_T));

  {
    /* Setup solver object */
    rtsiSetSimTimeStepPtr(&subsystem_content_M->solverInfo,
                          &subsystem_content_M->Timing.simTimeStep);
    rtsiSetTPtr(&subsystem_content_M->solverInfo, &rtmGetTPtr
                (subsystem_content_M));
    rtsiSetStepSizePtr(&subsystem_content_M->solverInfo,
                       &subsystem_content_M->Timing.stepSize0);
    rtsiSetdXPtr(&subsystem_content_M->solverInfo, &subsystem_content_M->derivs);
    rtsiSetContStatesPtr(&subsystem_content_M->solverInfo, (real_T **)
                         &subsystem_content_M->contStates);
    rtsiSetNumContStatesPtr(&subsystem_content_M->solverInfo,
      &subsystem_content_M->Sizes.numContStates);
    rtsiSetNumPeriodicContStatesPtr(&subsystem_content_M->solverInfo,
      &subsystem_content_M->Sizes.numPeriodicContStates);
    rtsiSetPeriodicContStateIndicesPtr(&subsystem_content_M->solverInfo,
      &subsystem_content_M->periodicContStateIndices);
    rtsiSetPeriodicContStateRangesPtr(&subsystem_content_M->solverInfo,
      &subsystem_content_M->periodicContStateRanges);
    rtsiSetContStateDisabledPtr(&subsystem_content_M->solverInfo, (boolean_T**)
      &subsystem_content_M->contStateDisabled);
    rtsiSetErrorStatusPtr(&subsystem_content_M->solverInfo, (&rtmGetErrorStatus
      (subsystem_content_M)));
    rtsiSetRTModelPtr(&subsystem_content_M->solverInfo, subsystem_content_M);
  }

  rtsiSetSimTimeStep(&subsystem_content_M->solverInfo, MAJOR_TIME_STEP);
  rtsiSetIsMinorTimeStepWithModeChange(&subsystem_content_M->solverInfo, false);
  rtsiSetIsContModeFrozen(&subsystem_content_M->solverInfo, false);
  subsystem_content_M->intgData.y = subsystem_content_M->odeY;
  subsystem_content_M->intgData.f[0] = subsystem_content_M->odeF[0];
  subsystem_content_M->intgData.f[1] = subsystem_content_M->odeF[1];
  subsystem_content_M->intgData.f[2] = subsystem_content_M->odeF[2];
  subsystem_content_M->intgData.f[3] = subsystem_content_M->odeF[3];
  subsystem_content_M->contStates = ((X_subsystem_content_T *)
    &subsystem_content_X);
  subsystem_content_M->contStateDisabled = ((XDis_subsystem_content_T *)
    &subsystem_content_XDis);
  subsystem_content_M->Timing.tStart = (0.0);
  rtsiSetSolverData(&subsystem_content_M->solverInfo, (void *)
                    &subsystem_content_M->intgData);
  rtsiSetSolverName(&subsystem_content_M->solverInfo,"ode4");
  rtmSetTPtr(subsystem_content_M, &subsystem_content_M->Timing.tArray[0]);
  rtmSetTFinal(subsystem_content_M, 10.0);
  subsystem_content_M->Timing.stepSize0 = 0.01;

  /* Setup for data logging */
  {
    static RTWLogInfo rt_DataLoggingInfo;
    rt_DataLoggingInfo.loggingInterval = (NULL);
    subsystem_content_M->rtwLogInfo = &rt_DataLoggingInfo;
  }

  /* Setup for data logging */
  {
    rtliSetLogXSignalInfo(subsystem_content_M->rtwLogInfo, (NULL));
    rtliSetLogXSignalPtrs(subsystem_content_M->rtwLogInfo, (NULL));
    rtliSetLogT(subsystem_content_M->rtwLogInfo, "tout");
    rtliSetLogX(subsystem_content_M->rtwLogInfo, "");
    rtliSetLogXFinal(subsystem_content_M->rtwLogInfo, "");
    rtliSetLogVarNameModifier(subsystem_content_M->rtwLogInfo, "rt_");
    rtliSetLogFormat(subsystem_content_M->rtwLogInfo, 4);
    rtliSetLogMaxRows(subsystem_content_M->rtwLogInfo, 0);
    rtliSetLogDecimation(subsystem_content_M->rtwLogInfo, 1);
    rtliSetLogY(subsystem_content_M->rtwLogInfo, "");
    rtliSetLogYSignalInfo(subsystem_content_M->rtwLogInfo, (NULL));
    rtliSetLogYSignalPtrs(subsystem_content_M->rtwLogInfo, (NULL));
  }

  /* block I/O */
  (void) memset(((void *) &subsystem_content_B), 0,
                sizeof(B_subsystem_content_T));

  /* states (continuous) */
  {
    (void) memset((void *)&subsystem_content_X, 0,
                  sizeof(X_subsystem_content_T));
  }

  /* disabled states */
  {
    (void) memset((void *)&subsystem_content_XDis, 0,
                  sizeof(XDis_subsystem_content_T));
  }

  /* states (dwork) */
  (void) memset((void *)&subsystem_content_DW, 0,
                sizeof(DW_subsystem_content_T));

  /* external inputs */
  (void)memset(&subsystem_content_U, 0, sizeof(ExtU_subsystem_content_T));

  /* external outputs */
  (void)memset(&subsystem_content_Y, 0, sizeof(ExtY_subsystem_content_T));

  /* Matfile logging */
  rt_StartDataLoggingWithStartTime(subsystem_content_M->rtwLogInfo, 0.0,
    rtmGetTFinal(subsystem_content_M), subsystem_content_M->Timing.stepSize0,
    (&rtmGetErrorStatus(subsystem_content_M)));

  /* SetupRuntimeResources for ToWorkspace: '<Root>/To Workspace' */
  {
    int_T dimensions[1] = { 12 };

    subsystem_content_DW.ToWorkspace_PWORK.LoggedData = rt_CreateLogVar(
      subsystem_content_M->rtwLogInfo,
      0.0,
      rtmGetTFinal(subsystem_content_M),
      subsystem_content_M->Timing.stepSize0,
      (&rtmGetErrorStatus(subsystem_content_M)),
      "states",
      SS_DOUBLE,
      0,
      0,
      0,
      12,
      1,
      dimensions,
      NO_LOGVALDIMS,
      (NULL),
      (NULL),
      0,
      1,
      0.01,
      1);
    if (subsystem_content_DW.ToWorkspace_PWORK.LoggedData == (NULL))
      return;
  }

  /* SetupRuntimeResources for ToWorkspace: '<Root>/To Workspace1' */
  {
    int_T dimensions[1] = { 5 };

    subsystem_content_DW.ToWorkspace1_PWORK.LoggedData = rt_CreateLogVar(
      subsystem_content_M->rtwLogInfo,
      0.0,
      rtmGetTFinal(subsystem_content_M),
      subsystem_content_M->Timing.stepSize0,
      (&rtmGetErrorStatus(subsystem_content_M)),
      "control",
      SS_DOUBLE,
      0,
      0,
      0,
      5,
      1,
      dimensions,
      NO_LOGVALDIMS,
      (NULL),
      (NULL),
      0,
      1,
      0.01,
      1);
    if (subsystem_content_DW.ToWorkspace1_PWORK.LoggedData == (NULL))
      return;
  }

  /* SetupRuntimeResources for ToWorkspace: '<Root>/To Workspace10' */
  {
    int_T dimensions[2] = { 1, 1 };

    subsystem_content_DW.ToWorkspace10_PWORK.LoggedData = rt_CreateLogVar(
      subsystem_content_M->rtwLogInfo,
      0.0,
      rtmGetTFinal(subsystem_content_M),
      subsystem_content_M->Timing.stepSize0,
      (&rtmGetErrorStatus(subsystem_content_M)),
      "CL_w_OGE",
      SS_DOUBLE,
      0,
      0,
      1,
      1,
      2,
      dimensions,
      NO_LOGVALDIMS,
      (NULL),
      (NULL),
      0,
      1,
      0.01,
      1);
    if (subsystem_content_DW.ToWorkspace10_PWORK.LoggedData == (NULL))
      return;
  }

  /* SetupRuntimeResources for ToWorkspace: '<Root>/To Workspace11' */
  {
    int_T dimensions[2] = { 1, 1 };

    subsystem_content_DW.ToWorkspace11_PWORK.LoggedData = rt_CreateLogVar(
      subsystem_content_M->rtwLogInfo,
      0.0,
      rtmGetTFinal(subsystem_content_M),
      subsystem_content_M->Timing.stepSize0,
      (&rtmGetErrorStatus(subsystem_content_M)),
      "CQ",
      SS_DOUBLE,
      0,
      0,
      1,
      1,
      2,
      dimensions,
      NO_LOGVALDIMS,
      (NULL),
      (NULL),
      0,
      1,
      0.01,
      1);
    if (subsystem_content_DW.ToWorkspace11_PWORK.LoggedData == (NULL))
      return;
  }

  /* SetupRuntimeResources for ToWorkspace: '<Root>/To Workspace12' */
  {
    int_T dimensions[2] = { 1, 1 };

    subsystem_content_DW.ToWorkspace12_PWORK.LoggedData = rt_CreateLogVar(
      subsystem_content_M->rtwLogInfo,
      0.0,
      rtmGetTFinal(subsystem_content_M),
      subsystem_content_M->Timing.stepSize0,
      (&rtmGetErrorStatus(subsystem_content_M)),
      "CL_h_OGE",
      SS_DOUBLE,
      0,
      0,
      1,
      1,
      2,
      dimensions,
      NO_LOGVALDIMS,
      (NULL),
      (NULL),
      0,
      1,
      0.01,
      1);
    if (subsystem_content_DW.ToWorkspace12_PWORK.LoggedData == (NULL))
      return;
  }

  /* SetupRuntimeResources for ToWorkspace: '<Root>/To Workspace13' */
  {
    int_T dimensions[2] = { 1, 1 };

    subsystem_content_DW.ToWorkspace13_PWORK.LoggedData = rt_CreateLogVar(
      subsystem_content_M->rtwLogInfo,
      0.0,
      rtmGetTFinal(subsystem_content_M),
      subsystem_content_M->Timing.stepSize0,
      (&rtmGetErrorStatus(subsystem_content_M)),
      "Cl",
      SS_DOUBLE,
      0,
      0,
      1,
      1,
      2,
      dimensions,
      NO_LOGVALDIMS,
      (NULL),
      (NULL),
      0,
      1,
      0.01,
      1);
    if (subsystem_content_DW.ToWorkspace13_PWORK.LoggedData == (NULL))
      return;
  }

  /* SetupRuntimeResources for ToWorkspace: '<Root>/To Workspace14' */
  {
    int_T dimensions[2] = { 1, 1 };

    subsystem_content_DW.ToWorkspace14_PWORK.LoggedData = rt_CreateLogVar(
      subsystem_content_M->rtwLogInfo,
      0.0,
      rtmGetTFinal(subsystem_content_M),
      subsystem_content_M->Timing.stepSize0,
      (&rtmGetErrorStatus(subsystem_content_M)),
      "Cm",
      SS_DOUBLE,
      0,
      0,
      1,
      1,
      2,
      dimensions,
      NO_LOGVALDIMS,
      (NULL),
      (NULL),
      0,
      1,
      0.01,
      1);
    if (subsystem_content_DW.ToWorkspace14_PWORK.LoggedData == (NULL))
      return;
  }

  /* SetupRuntimeResources for ToWorkspace: '<Root>/To Workspace15' */
  {
    int_T dimensions[2] = { 1, 1 };

    subsystem_content_DW.ToWorkspace15_PWORK.LoggedData = rt_CreateLogVar(
      subsystem_content_M->rtwLogInfo,
      0.0,
      rtmGetTFinal(subsystem_content_M),
      subsystem_content_M->Timing.stepSize0,
      (&rtmGetErrorStatus(subsystem_content_M)),
      "Cn",
      SS_DOUBLE,
      0,
      0,
      1,
      1,
      2,
      dimensions,
      NO_LOGVALDIMS,
      (NULL),
      (NULL),
      0,
      1,
      0.01,
      1);
    if (subsystem_content_DW.ToWorkspace15_PWORK.LoggedData == (NULL))
      return;
  }

  /* SetupRuntimeResources for ToWorkspace: '<Root>/To Workspace16' */
  {
    int_T dimensions[2] = { 1, 1 };

    subsystem_content_DW.ToWorkspace16_PWORK.LoggedData = rt_CreateLogVar(
      subsystem_content_M->rtwLogInfo,
      0.0,
      rtmGetTFinal(subsystem_content_M),
      subsystem_content_M->Timing.stepSize0,
      (&rtmGetErrorStatus(subsystem_content_M)),
      "alpha",
      SS_DOUBLE,
      0,
      0,
      1,
      1,
      2,
      dimensions,
      NO_LOGVALDIMS,
      (NULL),
      (NULL),
      0,
      1,
      0.01,
      1);
    if (subsystem_content_DW.ToWorkspace16_PWORK.LoggedData == (NULL))
      return;
  }

  /* SetupRuntimeResources for ToWorkspace: '<Root>/To Workspace17' */
  {
    int_T dimensions[2] = { 1, 1 };

    subsystem_content_DW.ToWorkspace17_PWORK.LoggedData = rt_CreateLogVar(
      subsystem_content_M->rtwLogInfo,
      0.0,
      rtmGetTFinal(subsystem_content_M),
      subsystem_content_M->Timing.stepSize0,
      (&rtmGetErrorStatus(subsystem_content_M)),
      "beta",
      SS_DOUBLE,
      0,
      0,
      1,
      1,
      2,
      dimensions,
      NO_LOGVALDIMS,
      (NULL),
      (NULL),
      0,
      1,
      0.01,
      1);
    if (subsystem_content_DW.ToWorkspace17_PWORK.LoggedData == (NULL))
      return;
  }

  /* SetupRuntimeResources for ToWorkspace: '<Root>/To Workspace18' */
  {
    int_T dimensions[2] = { 1, 1 };

    subsystem_content_DW.ToWorkspace18_PWORK.LoggedData = rt_CreateLogVar(
      subsystem_content_M->rtwLogInfo,
      0.0,
      rtmGetTFinal(subsystem_content_M),
      subsystem_content_M->Timing.stepSize0,
      (&rtmGetErrorStatus(subsystem_content_M)),
      "CL_h_IGE",
      SS_DOUBLE,
      0,
      0,
      1,
      1,
      2,
      dimensions,
      NO_LOGVALDIMS,
      (NULL),
      (NULL),
      0,
      1,
      0.01,
      1);
    if (subsystem_content_DW.ToWorkspace18_PWORK.LoggedData == (NULL))
      return;
  }

  /* SetupRuntimeResources for ToWorkspace: '<Root>/To Workspace19' */
  {
    int_T dimensions[2] = { 1, 1 };

    subsystem_content_DW.ToWorkspace19_PWORK.LoggedData = rt_CreateLogVar(
      subsystem_content_M->rtwLogInfo,
      0.0,
      rtmGetTFinal(subsystem_content_M),
      subsystem_content_M->Timing.stepSize0,
      (&rtmGetErrorStatus(subsystem_content_M)),
      "CD_iw_IGE",
      SS_DOUBLE,
      0,
      0,
      1,
      1,
      2,
      dimensions,
      NO_LOGVALDIMS,
      (NULL),
      (NULL),
      0,
      1,
      0.01,
      1);
    if (subsystem_content_DW.ToWorkspace19_PWORK.LoggedData == (NULL))
      return;
  }

  /* SetupRuntimeResources for ToWorkspace: '<Root>/To Workspace2' */
  {
    int_T dimensions[2] = { 1, 1 };

    subsystem_content_DW.ToWorkspace2_PWORK.LoggedData = rt_CreateLogVar(
      subsystem_content_M->rtwLogInfo,
      0.0,
      rtmGetTFinal(subsystem_content_M),
      subsystem_content_M->Timing.stepSize0,
      (&rtmGetErrorStatus(subsystem_content_M)),
      "LD",
      SS_DOUBLE,
      0,
      0,
      1,
      1,
      2,
      dimensions,
      NO_LOGVALDIMS,
      (NULL),
      (NULL),
      0,
      1,
      0.01,
      1);
    if (subsystem_content_DW.ToWorkspace2_PWORK.LoggedData == (NULL))
      return;
  }

  /* SetupRuntimeResources for ToWorkspace: '<Root>/To Workspace20' */
  {
    int_T dimensions[2] = { 1, 1 };

    subsystem_content_DW.ToWorkspace20_PWORK.LoggedData = rt_CreateLogVar(
      subsystem_content_M->rtwLogInfo,
      0.0,
      rtmGetTFinal(subsystem_content_M),
      subsystem_content_M->Timing.stepSize0,
      (&rtmGetErrorStatus(subsystem_content_M)),
      "CD_ih_IGE",
      SS_DOUBLE,
      0,
      0,
      1,
      1,
      2,
      dimensions,
      NO_LOGVALDIMS,
      (NULL),
      (NULL),
      0,
      1,
      0.01,
      1);
    if (subsystem_content_DW.ToWorkspace20_PWORK.LoggedData == (NULL))
      return;
  }

  /* SetupRuntimeResources for ToWorkspace: '<Root>/To Workspace21' */
  {
    int_T dimensions[2] = { 1, 1 };

    subsystem_content_DW.ToWorkspace21_PWORK.LoggedData = rt_CreateLogVar(
      subsystem_content_M->rtwLogInfo,
      0.0,
      rtmGetTFinal(subsystem_content_M),
      subsystem_content_M->Timing.stepSize0,
      (&rtmGetErrorStatus(subsystem_content_M)),
      "Fgx",
      SS_DOUBLE,
      0,
      0,
      1,
      1,
      2,
      dimensions,
      NO_LOGVALDIMS,
      (NULL),
      (NULL),
      0,
      1,
      0.01,
      1);
    if (subsystem_content_DW.ToWorkspace21_PWORK.LoggedData == (NULL))
      return;
  }

  /* SetupRuntimeResources for ToWorkspace: '<Root>/To Workspace22' */
  {
    int_T dimensions[2] = { 1, 1 };

    subsystem_content_DW.ToWorkspace22_PWORK.LoggedData = rt_CreateLogVar(
      subsystem_content_M->rtwLogInfo,
      0.0,
      rtmGetTFinal(subsystem_content_M),
      subsystem_content_M->Timing.stepSize0,
      (&rtmGetErrorStatus(subsystem_content_M)),
      "Fgy",
      SS_DOUBLE,
      0,
      0,
      1,
      1,
      2,
      dimensions,
      NO_LOGVALDIMS,
      (NULL),
      (NULL),
      0,
      1,
      0.01,
      1);
    if (subsystem_content_DW.ToWorkspace22_PWORK.LoggedData == (NULL))
      return;
  }

  /* SetupRuntimeResources for ToWorkspace: '<Root>/To Workspace23' */
  {
    int_T dimensions[2] = { 1, 1 };

    subsystem_content_DW.ToWorkspace23_PWORK.LoggedData = rt_CreateLogVar(
      subsystem_content_M->rtwLogInfo,
      0.0,
      rtmGetTFinal(subsystem_content_M),
      subsystem_content_M->Timing.stepSize0,
      (&rtmGetErrorStatus(subsystem_content_M)),
      "Fgz",
      SS_DOUBLE,
      0,
      0,
      1,
      1,
      2,
      dimensions,
      NO_LOGVALDIMS,
      (NULL),
      (NULL),
      0,
      1,
      0.01,
      1);
    if (subsystem_content_DW.ToWorkspace23_PWORK.LoggedData == (NULL))
      return;
  }

  /* SetupRuntimeResources for ToWorkspace: '<Root>/To Workspace24' */
  {
    int_T dimensions[2] = { 1, 1 };

    subsystem_content_DW.ToWorkspace24_PWORK.LoggedData = rt_CreateLogVar(
      subsystem_content_M->rtwLogInfo,
      0.0,
      rtmGetTFinal(subsystem_content_M),
      subsystem_content_M->Timing.stepSize0,
      (&rtmGetErrorStatus(subsystem_content_M)),
      "Ftx",
      SS_DOUBLE,
      0,
      0,
      1,
      1,
      2,
      dimensions,
      NO_LOGVALDIMS,
      (NULL),
      (NULL),
      0,
      1,
      0.01,
      1);
    if (subsystem_content_DW.ToWorkspace24_PWORK.LoggedData == (NULL))
      return;
  }

  /* SetupRuntimeResources for ToWorkspace: '<Root>/To Workspace25' */
  {
    int_T dimensions[2] = { 1, 1 };

    subsystem_content_DW.ToWorkspace25_PWORK.LoggedData = rt_CreateLogVar(
      subsystem_content_M->rtwLogInfo,
      0.0,
      rtmGetTFinal(subsystem_content_M),
      subsystem_content_M->Timing.stepSize0,
      (&rtmGetErrorStatus(subsystem_content_M)),
      "Fty",
      SS_DOUBLE,
      0,
      0,
      1,
      1,
      2,
      dimensions,
      NO_LOGVALDIMS,
      (NULL),
      (NULL),
      0,
      1,
      0.01,
      1);
    if (subsystem_content_DW.ToWorkspace25_PWORK.LoggedData == (NULL))
      return;
  }

  /* SetupRuntimeResources for ToWorkspace: '<Root>/To Workspace26' */
  {
    int_T dimensions[2] = { 1, 1 };

    subsystem_content_DW.ToWorkspace26_PWORK.LoggedData = rt_CreateLogVar(
      subsystem_content_M->rtwLogInfo,
      0.0,
      rtmGetTFinal(subsystem_content_M),
      subsystem_content_M->Timing.stepSize0,
      (&rtmGetErrorStatus(subsystem_content_M)),
      "Ftz",
      SS_DOUBLE,
      0,
      0,
      1,
      1,
      2,
      dimensions,
      NO_LOGVALDIMS,
      (NULL),
      (NULL),
      0,
      1,
      0.01,
      1);
    if (subsystem_content_DW.ToWorkspace26_PWORK.LoggedData == (NULL))
      return;
  }

  /* SetupRuntimeResources for ToWorkspace: '<Root>/To Workspace27' */
  {
    int_T dimensions[2] = { 1, 1 };

    subsystem_content_DW.ToWorkspace27_PWORK.LoggedData = rt_CreateLogVar(
      subsystem_content_M->rtwLogInfo,
      0.0,
      rtmGetTFinal(subsystem_content_M),
      subsystem_content_M->Timing.stepSize0,
      (&rtmGetErrorStatus(subsystem_content_M)),
      "Fax",
      SS_DOUBLE,
      0,
      0,
      1,
      1,
      2,
      dimensions,
      NO_LOGVALDIMS,
      (NULL),
      (NULL),
      0,
      1,
      0.01,
      1);
    if (subsystem_content_DW.ToWorkspace27_PWORK.LoggedData == (NULL))
      return;
  }

  /* SetupRuntimeResources for ToWorkspace: '<Root>/To Workspace28' */
  {
    int_T dimensions[2] = { 1, 1 };

    subsystem_content_DW.ToWorkspace28_PWORK.LoggedData = rt_CreateLogVar(
      subsystem_content_M->rtwLogInfo,
      0.0,
      rtmGetTFinal(subsystem_content_M),
      subsystem_content_M->Timing.stepSize0,
      (&rtmGetErrorStatus(subsystem_content_M)),
      "Fay",
      SS_DOUBLE,
      0,
      0,
      1,
      1,
      2,
      dimensions,
      NO_LOGVALDIMS,
      (NULL),
      (NULL),
      0,
      1,
      0.01,
      1);
    if (subsystem_content_DW.ToWorkspace28_PWORK.LoggedData == (NULL))
      return;
  }

  /* SetupRuntimeResources for ToWorkspace: '<Root>/To Workspace29' */
  {
    int_T dimensions[2] = { 1, 1 };

    subsystem_content_DW.ToWorkspace29_PWORK.LoggedData = rt_CreateLogVar(
      subsystem_content_M->rtwLogInfo,
      0.0,
      rtmGetTFinal(subsystem_content_M),
      subsystem_content_M->Timing.stepSize0,
      (&rtmGetErrorStatus(subsystem_content_M)),
      "Faz",
      SS_DOUBLE,
      0,
      0,
      1,
      1,
      2,
      dimensions,
      NO_LOGVALDIMS,
      (NULL),
      (NULL),
      0,
      1,
      0.01,
      1);
    if (subsystem_content_DW.ToWorkspace29_PWORK.LoggedData == (NULL))
      return;
  }

  /* SetupRuntimeResources for ToWorkspace: '<Root>/To Workspace3' */
  {
    int_T dimensions[2] = { 1, 1 };

    subsystem_content_DW.ToWorkspace3_PWORK.LoggedData = rt_CreateLogVar(
      subsystem_content_M->rtwLogInfo,
      0.0,
      rtmGetTFinal(subsystem_content_M),
      subsystem_content_M->Timing.stepSize0,
      (&rtmGetErrorStatus(subsystem_content_M)),
      "CL_w_IGE",
      SS_DOUBLE,
      0,
      0,
      1,
      1,
      2,
      dimensions,
      NO_LOGVALDIMS,
      (NULL),
      (NULL),
      0,
      1,
      0.01,
      1);
    if (subsystem_content_DW.ToWorkspace3_PWORK.LoggedData == (NULL))
      return;
  }

  /* SetupRuntimeResources for ToWorkspace: '<Root>/To Workspace30' */
  {
    int_T dimensions[2] = { 1, 1 };

    subsystem_content_DW.ToWorkspace30_PWORK.LoggedData = rt_CreateLogVar(
      subsystem_content_M->rtwLogInfo,
      0.0,
      rtmGetTFinal(subsystem_content_M),
      subsystem_content_M->Timing.stepSize0,
      (&rtmGetErrorStatus(subsystem_content_M)),
      "Power",
      SS_DOUBLE,
      0,
      0,
      1,
      1,
      2,
      dimensions,
      NO_LOGVALDIMS,
      (NULL),
      (NULL),
      0,
      1,
      0.01,
      1);
    if (subsystem_content_DW.ToWorkspace30_PWORK.LoggedData == (NULL))
      return;
  }

  /* SetupRuntimeResources for ToWorkspace: '<Root>/To Workspace31' */
  {
    int_T dimensions[2] = { 1, 1 };

    subsystem_content_DW.ToWorkspace31_PWORK.LoggedData = rt_CreateLogVar(
      subsystem_content_M->rtwLogInfo,
      0.0,
      rtmGetTFinal(subsystem_content_M),
      subsystem_content_M->Timing.stepSize0,
      (&rtmGetErrorStatus(subsystem_content_M)),
      "Energy",
      SS_DOUBLE,
      0,
      0,
      1,
      1,
      2,
      dimensions,
      NO_LOGVALDIMS,
      (NULL),
      (NULL),
      0,
      1,
      0.01,
      1);
    if (subsystem_content_DW.ToWorkspace31_PWORK.LoggedData == (NULL))
      return;
  }

  /* SetupRuntimeResources for ToWorkspace: '<Root>/To Workspace32' */
  {
    int_T dimensions[2] = { 1, 1 };

    subsystem_content_DW.ToWorkspace32_PWORK.LoggedData = rt_CreateLogVar(
      subsystem_content_M->rtwLogInfo,
      0.0,
      rtmGetTFinal(subsystem_content_M),
      subsystem_content_M->Timing.stepSize0,
      (&rtmGetErrorStatus(subsystem_content_M)),
      "Power_Demand",
      SS_DOUBLE,
      0,
      0,
      1,
      1,
      2,
      dimensions,
      NO_LOGVALDIMS,
      (NULL),
      (NULL),
      0,
      1,
      0.01,
      1);
    if (subsystem_content_DW.ToWorkspace32_PWORK.LoggedData == (NULL))
      return;
  }

  /* SetupRuntimeResources for ToWorkspace: '<Root>/To Workspace33' */
  {
    int_T dimensions[2] = { 1, 1 };

    subsystem_content_DW.ToWorkspace33_PWORK.LoggedData = rt_CreateLogVar(
      subsystem_content_M->rtwLogInfo,
      0.0,
      rtmGetTFinal(subsystem_content_M),
      subsystem_content_M->Timing.stepSize0,
      (&rtmGetErrorStatus(subsystem_content_M)),
      "Load_Torque",
      SS_DOUBLE,
      0,
      0,
      1,
      1,
      2,
      dimensions,
      NO_LOGVALDIMS,
      (NULL),
      (NULL),
      0,
      1,
      0.01,
      1);
    if (subsystem_content_DW.ToWorkspace33_PWORK.LoggedData == (NULL))
      return;
  }

  /* SetupRuntimeResources for ToWorkspace: '<Root>/To Workspace4' */
  {
    int_T dimensions[2] = { 1, 1 };

    subsystem_content_DW.ToWorkspace4_PWORK.LoggedData = rt_CreateLogVar(
      subsystem_content_M->rtwLogInfo,
      0.0,
      rtmGetTFinal(subsystem_content_M),
      subsystem_content_M->Timing.stepSize0,
      (&rtmGetErrorStatus(subsystem_content_M)),
      "Fbx",
      SS_DOUBLE,
      0,
      0,
      1,
      1,
      2,
      dimensions,
      NO_LOGVALDIMS,
      (NULL),
      (NULL),
      0,
      1,
      0.01,
      1);
    if (subsystem_content_DW.ToWorkspace4_PWORK.LoggedData == (NULL))
      return;
  }

  /* SetupRuntimeResources for ToWorkspace: '<Root>/To Workspace5' */
  {
    int_T dimensions[2] = { 1, 1 };

    subsystem_content_DW.ToWorkspace5_PWORK.LoggedData = rt_CreateLogVar(
      subsystem_content_M->rtwLogInfo,
      0.0,
      rtmGetTFinal(subsystem_content_M),
      subsystem_content_M->Timing.stepSize0,
      (&rtmGetErrorStatus(subsystem_content_M)),
      "Fby",
      SS_DOUBLE,
      0,
      0,
      1,
      1,
      2,
      dimensions,
      NO_LOGVALDIMS,
      (NULL),
      (NULL),
      0,
      1,
      0.01,
      1);
    if (subsystem_content_DW.ToWorkspace5_PWORK.LoggedData == (NULL))
      return;
  }

  /* SetupRuntimeResources for ToWorkspace: '<Root>/To Workspace6' */
  {
    int_T dimensions[2] = { 1, 1 };

    subsystem_content_DW.ToWorkspace6_PWORK.LoggedData = rt_CreateLogVar(
      subsystem_content_M->rtwLogInfo,
      0.0,
      rtmGetTFinal(subsystem_content_M),
      subsystem_content_M->Timing.stepSize0,
      (&rtmGetErrorStatus(subsystem_content_M)),
      "Fbz",
      SS_DOUBLE,
      0,
      0,
      1,
      1,
      2,
      dimensions,
      NO_LOGVALDIMS,
      (NULL),
      (NULL),
      0,
      1,
      0.01,
      1);
    if (subsystem_content_DW.ToWorkspace6_PWORK.LoggedData == (NULL))
      return;
  }

  /* SetupRuntimeResources for ToWorkspace: '<Root>/To Workspace7' */
  {
    int_T dimensions[2] = { 1, 1 };

    subsystem_content_DW.ToWorkspace7_PWORK.LoggedData = rt_CreateLogVar(
      subsystem_content_M->rtwLogInfo,
      0.0,
      rtmGetTFinal(subsystem_content_M),
      subsystem_content_M->Timing.stepSize0,
      (&rtmGetErrorStatus(subsystem_content_M)),
      "Mbx",
      SS_DOUBLE,
      0,
      0,
      1,
      1,
      2,
      dimensions,
      NO_LOGVALDIMS,
      (NULL),
      (NULL),
      0,
      1,
      0.01,
      1);
    if (subsystem_content_DW.ToWorkspace7_PWORK.LoggedData == (NULL))
      return;
  }

  /* SetupRuntimeResources for ToWorkspace: '<Root>/To Workspace8' */
  {
    int_T dimensions[2] = { 1, 1 };

    subsystem_content_DW.ToWorkspace8_PWORK.LoggedData = rt_CreateLogVar(
      subsystem_content_M->rtwLogInfo,
      0.0,
      rtmGetTFinal(subsystem_content_M),
      subsystem_content_M->Timing.stepSize0,
      (&rtmGetErrorStatus(subsystem_content_M)),
      "Mby",
      SS_DOUBLE,
      0,
      0,
      1,
      1,
      2,
      dimensions,
      NO_LOGVALDIMS,
      (NULL),
      (NULL),
      0,
      1,
      0.01,
      1);
    if (subsystem_content_DW.ToWorkspace8_PWORK.LoggedData == (NULL))
      return;
  }

  /* SetupRuntimeResources for ToWorkspace: '<Root>/To Workspace9' */
  {
    int_T dimensions[2] = { 1, 1 };

    subsystem_content_DW.ToWorkspace9_PWORK.LoggedData = rt_CreateLogVar(
      subsystem_content_M->rtwLogInfo,
      0.0,
      rtmGetTFinal(subsystem_content_M),
      subsystem_content_M->Timing.stepSize0,
      (&rtmGetErrorStatus(subsystem_content_M)),
      "Mbz",
      SS_DOUBLE,
      0,
      0,
      1,
      1,
      2,
      dimensions,
      NO_LOGVALDIMS,
      (NULL),
      (NULL),
      0,
      1,
      0.01,
      1);
    if (subsystem_content_DW.ToWorkspace9_PWORK.LoggedData == (NULL))
      return;
  }

  /* Start for If: '<S15>/if Height < Max low altitude  elseif Height > Min isotropic altitude ' */
  subsystem_content_DW.ifHeightMaxlowaltitudeelseifHei = -1;

  /* Start for If: '<S16>/if Height < Max low altitude  elseif Height > Min isotropic altitude ' */
  subsystem_content_DW.ifHeightMaxlowaltitudeelseifH_b = -1;
  subsystem_content_PrevZCX.Integrator_Reset_ZCE = UNINITIALIZED_ZCSIG;

  {
    real_T tmp;
    uint32_T r;
    uint32_T t;
    uint32_T tseed;

    /* InitializeConditions for Integrator: '<Root>/Integrator' */
    memcpy(&subsystem_content_X.Integrator_CSTATE[0], &subsystem_content_P.x0[0],
           12U * sizeof(real_T));

    /* InitializeConditions for Memory: '<Root>/Memory' */
    subsystem_content_DW.Memory_PreviousInput[0] =
      subsystem_content_P.Memory_InitialCondition;

    /* InitializeConditions for Memory: '<Root>/Memory1' */
    subsystem_content_DW.Memory1_PreviousInput[0] =
      subsystem_content_P.Memory1_InitialCondition;

    /* InitializeConditions for Memory: '<Root>/Memory' */
    subsystem_content_DW.Memory_PreviousInput[1] =
      subsystem_content_P.Memory_InitialCondition;

    /* InitializeConditions for Memory: '<Root>/Memory1' */
    subsystem_content_DW.Memory1_PreviousInput[1] =
      subsystem_content_P.Memory1_InitialCondition;

    /* InitializeConditions for Memory: '<Root>/Memory' */
    subsystem_content_DW.Memory_PreviousInput[2] =
      subsystem_content_P.Memory_InitialCondition;

    /* InitializeConditions for Memory: '<Root>/Memory1' */
    subsystem_content_DW.Memory1_PreviousInput[2] =
      subsystem_content_P.Memory1_InitialCondition;

    /* InitializeConditions for Integrator: '<Root>/Integrator1' */
    subsystem_content_X.Integrator1_CSTATE = subsystem_content_P.Integrator1_IC;

    /* InitializeConditions for RandomNumber: '<S1>/White Noise' */
    tmp = floor(subsystem_content_P.BandLimitedWhiteNoise_seed);
    if (rtIsNaN(tmp) || rtIsInf(tmp)) {
      tmp = 0.0;
    } else {
      tmp = fmod(tmp, 4.294967296E+9);
    }

    if (tmp < 0.0) {
      tseed = (uint32_T)-(int32_T)(uint32_T)-tmp;
    } else {
      tseed = (uint32_T)tmp;
    }

    r = tseed >> 16U;
    t = tseed & 32768U;
    tseed = ((((tseed - (r << 16U)) + t) << 16U) + t) + r;
    if (tseed < 1U) {
      tseed = 1144108930U;
    } else if (tseed > 2147483646U) {
      tseed = 2147483646U;
    }

    subsystem_content_DW.RandSeed = tseed;
    subsystem_content_DW.NextOutput = rt_nrand_Upu32_Yd_f_pw_snf
      (&subsystem_content_DW.RandSeed) * subsystem_content_P.WhiteNoise_StdDev +
      subsystem_content_P.WhiteNoise_Mean;

    /* End of InitializeConditions for RandomNumber: '<S1>/White Noise' */

    /* InitializeConditions for RandomNumber: '<S20>/White Noise' */
    tmp = floor(subsystem_content_P.DrydenWindTurbulenceModelCont_p[0]);
    if (rtIsNaN(tmp) || rtIsInf(tmp)) {
      tmp = 0.0;
    } else {
      tmp = fmod(tmp, 4.294967296E+9);
    }

    if (tmp < 0.0) {
      tseed = (uint32_T)-(int32_T)(uint32_T)-tmp;
    } else {
      tseed = (uint32_T)tmp;
    }

    r = tseed >> 16U;
    t = tseed & 32768U;
    tseed = ((((tseed - (r << 16U)) + t) << 16U) + t) + r;
    if (tseed < 1U) {
      tseed = 1144108930U;
    } else if (tseed > 2147483646U) {
      tseed = 2147483646U;
    }

    subsystem_content_DW.RandSeed_a[0] = tseed;
    subsystem_content_DW.NextOutput_g[0] = rt_nrand_Upu32_Yd_f_pw_snf
      (&subsystem_content_DW.RandSeed_a[0]) *
      subsystem_content_P.WhiteNoise_StdDev_a +
      subsystem_content_P.WhiteNoise_Mean_e;
    tmp = floor(subsystem_content_P.DrydenWindTurbulenceModelCont_p[1]);
    if (rtIsNaN(tmp) || rtIsInf(tmp)) {
      tmp = 0.0;
    } else {
      tmp = fmod(tmp, 4.294967296E+9);
    }

    if (tmp < 0.0) {
      tseed = (uint32_T)-(int32_T)(uint32_T)-tmp;
    } else {
      tseed = (uint32_T)tmp;
    }

    r = tseed >> 16U;
    t = tseed & 32768U;
    tseed = ((((tseed - (r << 16U)) + t) << 16U) + t) + r;
    if (tseed < 1U) {
      tseed = 1144108930U;
    } else if (tseed > 2147483646U) {
      tseed = 2147483646U;
    }

    subsystem_content_DW.RandSeed_a[1] = tseed;
    subsystem_content_DW.NextOutput_g[1] = rt_nrand_Upu32_Yd_f_pw_snf
      (&subsystem_content_DW.RandSeed_a[1]) *
      subsystem_content_P.WhiteNoise_StdDev_a +
      subsystem_content_P.WhiteNoise_Mean_e;
    tmp = floor(subsystem_content_P.DrydenWindTurbulenceModelCont_p[2]);
    if (rtIsNaN(tmp) || rtIsInf(tmp)) {
      tmp = 0.0;
    } else {
      tmp = fmod(tmp, 4.294967296E+9);
    }

    if (tmp < 0.0) {
      tseed = (uint32_T)-(int32_T)(uint32_T)-tmp;
    } else {
      tseed = (uint32_T)tmp;
    }

    r = tseed >> 16U;
    t = tseed & 32768U;
    tseed = ((((tseed - (r << 16U)) + t) << 16U) + t) + r;
    if (tseed < 1U) {
      tseed = 1144108930U;
    } else if (tseed > 2147483646U) {
      tseed = 2147483646U;
    }

    subsystem_content_DW.RandSeed_a[2] = tseed;
    subsystem_content_DW.NextOutput_g[2] = rt_nrand_Upu32_Yd_f_pw_snf
      (&subsystem_content_DW.RandSeed_a[2]) *
      subsystem_content_P.WhiteNoise_StdDev_a +
      subsystem_content_P.WhiteNoise_Mean_e;
    tmp = floor(subsystem_content_P.DrydenWindTurbulenceModelCont_p[3]);
    if (rtIsNaN(tmp) || rtIsInf(tmp)) {
      tmp = 0.0;
    } else {
      tmp = fmod(tmp, 4.294967296E+9);
    }

    if (tmp < 0.0) {
      tseed = (uint32_T)-(int32_T)(uint32_T)-tmp;
    } else {
      tseed = (uint32_T)tmp;
    }

    r = tseed >> 16U;
    t = tseed & 32768U;
    tseed = ((((tseed - (r << 16U)) + t) << 16U) + t) + r;
    if (tseed < 1U) {
      tseed = 1144108930U;
    } else if (tseed > 2147483646U) {
      tseed = 2147483646U;
    }

    subsystem_content_DW.RandSeed_a[3] = tseed;
    subsystem_content_DW.NextOutput_g[3] = rt_nrand_Upu32_Yd_f_pw_snf
      (&subsystem_content_DW.RandSeed_a[3]) *
      subsystem_content_P.WhiteNoise_StdDev_a +
      subsystem_content_P.WhiteNoise_Mean_e;

    /* End of InitializeConditions for RandomNumber: '<S20>/White Noise' */

    /* InitializeConditions for TransferFcn: '<Root>/Transfer Fcn1' */
    subsystem_content_X.TransferFcn1_CSTATE = 0.0;

    /* InitializeConditions for TransferFcn: '<Root>/Transfer Fcn' */
    subsystem_content_X.TransferFcn_CSTATE[0] = 0.0;

    /* SystemInitialize for Enabled SubSystem: '<S10>/Hpgw' */
    /* InitializeConditions for Integrator: '<S21>/pgw_p' */
    subsystem_content_X.pgw_p_CSTATE[0] = subsystem_content_P.pgw_p_IC;

    /* SystemInitialize for Product: '<S21>/sigma_w' incorporates:
     *  Outport: '<S21>/pgw'
     */
    subsystem_content_B.sigma_w[0] = subsystem_content_P.pgw_Y0;

    /* End of SystemInitialize for SubSystem: '<S10>/Hpgw' */

    /* SystemInitialize for Enabled SubSystem: '<S11>/Hwgw(s)' */
    /* InitializeConditions for Integrator: '<S26>/wg_p1' */
    subsystem_content_X.wg_p1_CSTATE[0] = subsystem_content_P.wg_p1_IC;

    /* InitializeConditions for Integrator: '<S26>/wg_p2' */
    subsystem_content_X.wg_p2_CSTATE[0] = subsystem_content_P.wg_p2_IC;

    /* SystemInitialize for Product: '<S26>/Lwg//V 1' incorporates:
     *  Outport: '<S26>/wgw'
     */
    subsystem_content_B.LwgV1[0] = subsystem_content_P.wgw_Y0;

    /* End of SystemInitialize for SubSystem: '<S11>/Hwgw(s)' */

    /* SystemInitialize for Enabled SubSystem: '<S10>/Hqgw' */
    /* InitializeConditions for Integrator: '<S22>/qgw_p' */
    subsystem_content_X.qgw_p_CSTATE[0] = subsystem_content_P.qgw_p_IC;

    /* SystemInitialize for UnaryMinus: '<S22>/Unary Minus' incorporates:
     *  Outport: '<S22>/qgw'
     */
    subsystem_content_B.UnaryMinus[0] = subsystem_content_P.qgw_Y0;

    /* End of SystemInitialize for SubSystem: '<S10>/Hqgw' */

    /* SystemInitialize for Enabled SubSystem: '<S11>/Hvgw(s)' */
    /* InitializeConditions for Integrator: '<S25>/vg_p1' */
    subsystem_content_X.vg_p1_CSTATE[0] = subsystem_content_P.vg_p1_IC;

    /* InitializeConditions for Integrator: '<S25>/vgw_p2' */
    subsystem_content_X.vgw_p2_CSTATE[0] = subsystem_content_P.vgw_p2_IC;

    /* SystemInitialize for Product: '<S25>/w 1' incorporates:
     *  Outport: '<S25>/vgw'
     */
    subsystem_content_B.w1[0] = subsystem_content_P.vgw_Y0;

    /* End of SystemInitialize for SubSystem: '<S11>/Hvgw(s)' */

    /* SystemInitialize for Enabled SubSystem: '<S10>/Hrgw' */
    /* InitializeConditions for Integrator: '<S23>/rgw_p' */
    subsystem_content_X.rgw_p_CSTATE[0] = subsystem_content_P.rgw_p_IC;

    /* SystemInitialize for Product: '<S23>/w' incorporates:
     *  Outport: '<S23>/rgw'
     */
    subsystem_content_B.w_i[0] = subsystem_content_P.rgw_Y0;

    /* End of SystemInitialize for SubSystem: '<S10>/Hrgw' */

    /* SystemInitialize for Enabled SubSystem: '<S11>/Hugw(s)' */
    /* InitializeConditions for Integrator: '<S24>/ug_p' */
    subsystem_content_X.ug_p_CSTATE[0] = subsystem_content_P.ug_p_IC;

    /* SystemInitialize for Product: '<S24>/w1' incorporates:
     *  Outport: '<S24>/ugw'
     */
    subsystem_content_B.w1_c[0] = subsystem_content_P.ugw_Y0;

    /* End of SystemInitialize for SubSystem: '<S11>/Hugw(s)' */

    /* InitializeConditions for TransferFcn: '<Root>/Transfer Fcn' */
    subsystem_content_X.TransferFcn_CSTATE[1] = 0.0;

    /* SystemInitialize for Enabled SubSystem: '<S10>/Hpgw' */
    /* InitializeConditions for Integrator: '<S21>/pgw_p' */
    subsystem_content_X.pgw_p_CSTATE[1] = subsystem_content_P.pgw_p_IC;

    /* SystemInitialize for Product: '<S21>/sigma_w' incorporates:
     *  Outport: '<S21>/pgw'
     */
    subsystem_content_B.sigma_w[1] = subsystem_content_P.pgw_Y0;

    /* End of SystemInitialize for SubSystem: '<S10>/Hpgw' */

    /* SystemInitialize for Enabled SubSystem: '<S11>/Hwgw(s)' */
    /* InitializeConditions for Integrator: '<S26>/wg_p1' */
    subsystem_content_X.wg_p1_CSTATE[1] = subsystem_content_P.wg_p1_IC;

    /* InitializeConditions for Integrator: '<S26>/wg_p2' */
    subsystem_content_X.wg_p2_CSTATE[1] = subsystem_content_P.wg_p2_IC;

    /* SystemInitialize for Product: '<S26>/Lwg//V 1' incorporates:
     *  Outport: '<S26>/wgw'
     */
    subsystem_content_B.LwgV1[1] = subsystem_content_P.wgw_Y0;

    /* End of SystemInitialize for SubSystem: '<S11>/Hwgw(s)' */

    /* SystemInitialize for Enabled SubSystem: '<S10>/Hqgw' */
    /* InitializeConditions for Integrator: '<S22>/qgw_p' */
    subsystem_content_X.qgw_p_CSTATE[1] = subsystem_content_P.qgw_p_IC;

    /* SystemInitialize for UnaryMinus: '<S22>/Unary Minus' incorporates:
     *  Outport: '<S22>/qgw'
     */
    subsystem_content_B.UnaryMinus[1] = subsystem_content_P.qgw_Y0;

    /* End of SystemInitialize for SubSystem: '<S10>/Hqgw' */

    /* SystemInitialize for Enabled SubSystem: '<S11>/Hvgw(s)' */
    /* InitializeConditions for Integrator: '<S25>/vg_p1' */
    subsystem_content_X.vg_p1_CSTATE[1] = subsystem_content_P.vg_p1_IC;

    /* InitializeConditions for Integrator: '<S25>/vgw_p2' */
    subsystem_content_X.vgw_p2_CSTATE[1] = subsystem_content_P.vgw_p2_IC;

    /* SystemInitialize for Product: '<S25>/w 1' incorporates:
     *  Outport: '<S25>/vgw'
     */
    subsystem_content_B.w1[1] = subsystem_content_P.vgw_Y0;

    /* End of SystemInitialize for SubSystem: '<S11>/Hvgw(s)' */

    /* SystemInitialize for Enabled SubSystem: '<S10>/Hrgw' */
    /* InitializeConditions for Integrator: '<S23>/rgw_p' */
    subsystem_content_X.rgw_p_CSTATE[1] = subsystem_content_P.rgw_p_IC;

    /* SystemInitialize for Product: '<S23>/w' incorporates:
     *  Outport: '<S23>/rgw'
     */
    subsystem_content_B.w_i[1] = subsystem_content_P.rgw_Y0;

    /* End of SystemInitialize for SubSystem: '<S10>/Hrgw' */

    /* SystemInitialize for Enabled SubSystem: '<S11>/Hugw(s)' */
    /* InitializeConditions for Integrator: '<S24>/ug_p' */
    subsystem_content_X.ug_p_CSTATE[1] = subsystem_content_P.ug_p_IC;

    /* SystemInitialize for Product: '<S24>/w1' incorporates:
     *  Outport: '<S24>/ugw'
     */
    subsystem_content_B.w1_c[1] = subsystem_content_P.ugw_Y0;

    /* End of SystemInitialize for SubSystem: '<S11>/Hugw(s)' */

    /* SystemInitialize for Enabled SubSystem: '<S5>/Enabled Subsystem' */
    subsystem_EnabledSubsystem_Init(&subsystem_content_B.EnabledSubsystem,
      &subsystem_content_P.EnabledSubsystem);

    /* End of SystemInitialize for SubSystem: '<S5>/Enabled Subsystem' */

    /* SystemInitialize for Enabled SubSystem: '<S6>/Enabled Subsystem' */
    subsystem_EnabledSubsystem_Init(&subsystem_content_B.EnabledSubsystem_p,
      &subsystem_content_P.EnabledSubsystem_p);

    /* End of SystemInitialize for SubSystem: '<S6>/Enabled Subsystem' */

    /* SystemInitialize for Enabled SubSystem: '<S7>/Enabled Subsystem' */
    subsyst_EnabledSubsystem_d_Init(&subsystem_content_B.EnabledSubsystem_o,
      &subsystem_content_P.EnabledSubsystem_o);

    /* End of SystemInitialize for SubSystem: '<S7>/Enabled Subsystem' */

    /* SystemInitialize for Enabled SubSystem: '<S8>/Enabled Subsystem' */
    subsyst_EnabledSubsystem_d_Init(&subsystem_content_B.EnabledSubsystem_k,
      &subsystem_content_P.EnabledSubsystem_k);

    /* End of SystemInitialize for SubSystem: '<S8>/Enabled Subsystem' */

    /* Start for MATLABSystem: '<S5>/SourceBlock' */
    subsystem_content_DW.obj_f.QOSAvoidROSNamespaceConventions = false;
    subsystem_content_DW.obj_f.matlabCodegenIsDeleted = false;
    subsystem_content_DW.objisempty_l = true;
    subsystem_content_DW.obj_f.isSetupComplete = false;
    subsystem_content_DW.obj_f.isInitialized = 1;
    subsystem__Subscriber_setupImpl(&subsystem_content_DW.obj_f);
    subsystem_content_DW.obj_f.isSetupComplete = true;

    /* Start for MATLABSystem: '<S6>/SourceBlock' */
    subsystem_content_DW.obj_m.QOSAvoidROSNamespaceConventions = false;
    subsystem_content_DW.obj_m.matlabCodegenIsDeleted = false;
    subsystem_content_DW.objisempty_k = true;
    subsystem_content_DW.obj_m.isSetupComplete = false;
    subsystem_content_DW.obj_m.isInitialized = 1;
    subsyste_Subscriber_setupImpl_g(&subsystem_content_DW.obj_m);
    subsystem_content_DW.obj_m.isSetupComplete = true;

    /* Start for MATLABSystem: '<S7>/SourceBlock' */
    subsystem_content_DW.obj_c.QOSAvoidROSNamespaceConventions = false;
    subsystem_content_DW.obj_c.matlabCodegenIsDeleted = false;
    subsystem_content_DW.objisempty_a = true;
    subsystem_content_DW.obj_c.isSetupComplete = false;
    subsystem_content_DW.obj_c.isInitialized = 1;
    subsyst_Subscriber_setupImpl_gr(&subsystem_content_DW.obj_c);
    subsystem_content_DW.obj_c.isSetupComplete = true;

    /* Start for MATLABSystem: '<S8>/SourceBlock' */
    subsystem_content_DW.obj.QOSAvoidROSNamespaceConventions = false;
    subsystem_content_DW.obj.matlabCodegenIsDeleted = false;
    subsystem_content_DW.objisempty = true;
    subsystem_content_DW.obj.isSetupComplete = false;
    subsystem_content_DW.obj.isInitialized = 1;
    subsys_Subscriber_setupImpl_gr0(&subsystem_content_DW.obj);
    subsystem_content_DW.obj.isSetupComplete = true;
  }
}

/* Model terminate function */
void subsystem_content_terminate(void)
{
  /* Terminate for MATLABSystem: '<S5>/SourceBlock' */
  if (!subsystem_content_DW.obj_f.matlabCodegenIsDeleted) {
    subsystem_content_DW.obj_f.matlabCodegenIsDeleted = true;
    if ((subsystem_content_DW.obj_f.isInitialized == 1) &&
        subsystem_content_DW.obj_f.isSetupComplete) {
      Sub_subsystem_content_58.resetSubscriberPtr();//();
    }
  }

  /* End of Terminate for MATLABSystem: '<S5>/SourceBlock' */

  /* Terminate for MATLABSystem: '<S6>/SourceBlock' */
  if (!subsystem_content_DW.obj_m.matlabCodegenIsDeleted) {
    subsystem_content_DW.obj_m.matlabCodegenIsDeleted = true;
    if ((subsystem_content_DW.obj_m.isInitialized == 1) &&
        subsystem_content_DW.obj_m.isSetupComplete) {
      Sub_subsystem_content_59.resetSubscriberPtr();//();
    }
  }

  /* End of Terminate for MATLABSystem: '<S6>/SourceBlock' */

  /* Terminate for MATLABSystem: '<S7>/SourceBlock' */
  if (!subsystem_content_DW.obj_c.matlabCodegenIsDeleted) {
    subsystem_content_DW.obj_c.matlabCodegenIsDeleted = true;
    if ((subsystem_content_DW.obj_c.isInitialized == 1) &&
        subsystem_content_DW.obj_c.isSetupComplete) {
      Sub_subsystem_content_60.resetSubscriberPtr();//();
    }
  }

  /* End of Terminate for MATLABSystem: '<S7>/SourceBlock' */

  /* Terminate for MATLABSystem: '<S8>/SourceBlock' */
  if (!subsystem_content_DW.obj.matlabCodegenIsDeleted) {
    subsystem_content_DW.obj.matlabCodegenIsDeleted = true;
    if ((subsystem_content_DW.obj.isInitialized == 1) &&
        subsystem_content_DW.obj.isSetupComplete) {
      Sub_subsystem_content_61.resetSubscriberPtr();//();
    }
  }

  /* End of Terminate for MATLABSystem: '<S8>/SourceBlock' */
}
