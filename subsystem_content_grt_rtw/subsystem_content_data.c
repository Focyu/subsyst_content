/*
 * subsystem_content_data.c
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

/* Block parameters (default storage) */
P_subsystem_content_T subsystem_content_P = {
  /* Variable: Cp
   * Referenced by: '<Root>/thrust efficiency Cp?'
   */
  0.57,

  /* Variable: x0
   * Referenced by: '<Root>/Integrator'
   */
  { 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -0.5 },

  /* Mask Parameter: BandLimitedWhiteNoise_Cov
   * Referenced by: '<S1>/Output'
   */
  1.0,

  /* Mask Parameter: DrydenWindTurbulenceModelContin
   * Referenced by: '<S46>/Medium//High Altitude'
   */
  533.4,

  /* Mask Parameter: DrydenWindTurbulenceModelCont_p
   * Referenced by: '<S20>/White Noise'
   */
  { 23341.0, 23342.0, 23343.0, 23344.0 },

  /* Mask Parameter: DrydenWindTurbulenceModelCont_l
   * Referenced by:
   *   '<S10>/Constant1'
   *   '<S10>/Constant2'
   *   '<S10>/Constant3'
   *   '<S11>/Constant'
   */
  1.0,

  /* Mask Parameter: WhiteNoise_Ts
   * Referenced by: '<S20>/Constant1'
   */
  0.01,

  /* Mask Parameter: DrydenWindTurbulenceModelCont_c
   * Referenced by: '<S27>/Probability of  Exceedance'
   */
  3.0,

  /* Mask Parameter: DrydenWindTurbulenceModelCont_f
   * Referenced by: '<S3>/Windspeed at 20ft (6m)'
   */
  1.0,

  /* Mask Parameter: DrydenWindTurbulenceModelCont_o
   * Referenced by: '<S3>/Wind direction'
   */
  0.0,

  /* Mask Parameter: DrydenWindTurbulenceModelCon_cf
   * Referenced by: '<S3>/Wingspan'
   */
  5.02,

  /* Mask Parameter: CompareToConstant_const
   * Referenced by: '<S2>/Constant'
   */
  0.04,

  /* Mask Parameter: WhiteNoise_pwr
   * Referenced by: '<S20>/Constant'
   */
  { 3.1415926535897931, 3.1415926535897931, 3.1415926535897931,
    3.1415926535897931 },

  /* Mask Parameter: BandLimitedWhiteNoise_seed
   * Referenced by: '<S1>/White Noise'
   */
  23341.0,

  /* Computed Parameter: Constant_Value
   * Referenced by: '<S5>/Constant'
   */
  {
    false                              /* data */
  },

  /* Computed Parameter: Constant_Value_e
   * Referenced by: '<S6>/Constant'
   */
  {
    false                              /* data */
  },

  /* Computed Parameter: Constant_Value_m
   * Referenced by: '<S7>/Constant'
   */
  {
    0.0                                /* data */
  },

  /* Computed Parameter: Constant_Value_c
   * Referenced by: '<S8>/Constant'
   */
  {
    0.0                                /* data */
  },

  /* Expression: 0
   * Referenced by: '<S21>/pgw'
   */
  0.0,

  /* Expression: 1/3
   * Referenced by: '<S21>/Constant1'
   */
  0.33333333333333331,

  /* Expression: 1/6
   * Referenced by: '<S21>/Constant2'
   */
  0.16666666666666666,

  /* Expression: pi/4
   * Referenced by: '<S21>/Constant3'
   */
  0.78539816339744828,

  /* Expression: 0
   * Referenced by: '<S21>/pgw_p'
   */
  0.0,

  /* Expression: 0
   * Referenced by: '<S22>/qgw'
   */
  0.0,

  /* Expression: 0
   * Referenced by: '<S22>/qgw_p'
   */
  0.0,

  /* Expression: pi/4
   * Referenced by: '<S22>/pi//4'
   */
  0.78539816339744828,

  /* Expression: 0
   * Referenced by: '<S23>/rgw'
   */
  0.0,

  /* Expression: 0
   * Referenced by: '<S23>/rgw_p'
   */
  0.0,

  /* Expression: pi/3
   * Referenced by: '<S23>/pi//3'
   */
  1.0471975511965976,

  /* Expression: 0
   * Referenced by: '<S24>/ugw'
   */
  0.0,

  /* Expression: 2/pi
   * Referenced by: '<S24>/(2//pi)'
   */
  0.63661977236758138,

  /* Expression: 0
   * Referenced by: '<S24>/ug_p'
   */
  0.0,

  /* Expression: 0
   * Referenced by: '<S25>/vgw'
   */
  0.0,

  /* Expression: 1/pi
   * Referenced by: '<S25>/(1//pi)'
   */
  0.31830988618379069,

  /* Expression: 0
   * Referenced by: '<S25>/vg_p1'
   */
  0.0,

  /* Expression: 0
   * Referenced by: '<S25>/vgw_p2'
   */
  0.0,

  /* Expression: sqrt(3)
   * Referenced by: '<S25>/sqrt(3)'
   */
  1.7320508075688772,

  /* Expression: 0
   * Referenced by: '<S26>/wgw'
   */
  0.0,

  /* Expression: 1/pi
   * Referenced by: '<S26>/1//pi'
   */
  0.31830988618379069,

  /* Expression: 3
   * Referenced by: '<S26>/Constant'
   */
  3.0,

  /* Expression: 0
   * Referenced by: '<S26>/wg_p1'
   */
  0.0,

  /* Expression: 0
   * Referenced by: '<S26>/wg_p2'
   */
  0.0,

  /* Expression: 1
   * Referenced by: '<S31>/Gain'
   */
  1.0,

  /* Expression: max_height_low
   * Referenced by: '<S29>/max_height_low'
   */
  1000.0,

  /* Expression: min_height_high
   * Referenced by: '<S29>/min_height_high'
   */
  2000.0,

  /* Expression: 1
   * Referenced by: '<S39>/Gain'
   */
  1.0,

  /* Expression: max_height_low
   * Referenced by: '<S37>/max_height_low'
   */
  1000.0,

  /* Expression: min_height_high
   * Referenced by: '<S37>/min_height_high'
   */
  2000.0,

  /* Expression: 0.05
   * Referenced by: '<Root>/Saturation'
   */
  0.05,

  /* Expression: -inf
   * Referenced by: '<Root>/Saturation'
   */
  -INFINITY,

  /* Expression: 0
   * Referenced by: '<Root>/Memory'
   */
  0.0,

  /* Expression: 0
   * Referenced by: '<Root>/Memory1'
   */
  0.0,

  /* Expression: 1/1000
   * Referenced by: '<Root>/Gain3'
   */
  0.001,

  /* Expression: 0
   * Referenced by: '<Root>/Integrator1'
   */
  0.0,

  /* Expression: 1/1000/3600
   * Referenced by: '<Root>/Gain1'
   */
  2.7777777777777776E-7,

  /* Expression: 7329
   * Referenced by: '<Root>/RPM'
   */
  7329.0,

  /* Expression: pi/30
   * Referenced by: '<Root>/Gain2'
   */
  0.10471975511965977,

  /* Expression: 0
   * Referenced by: '<S1>/White Noise'
   */
  0.0,

  /* Computed Parameter: WhiteNoise_StdDev
   * Referenced by: '<S1>/White Noise'
   */
  1.0,

  /* Expression: 0
   * Referenced by: '<Root>/Constant'
   */
  0.0,

  /* Expression: 0
   * Referenced by: '<Root>/Constant2'
   */
  0.0,

  /* Expression: 0
   * Referenced by: '<Root>/Constant3'
   */
  0.0,

  /* Expression: 0
   * Referenced by: '<Root>/Constant4'
   */
  0.0,

  /* Expression: 0
   * Referenced by: '<Root>/Constant5'
   */
  0.0,

  /* Expression: 0
   * Referenced by: '<Root>/Constant6'
   */
  0.0,

  /* Expression: 0
   * Referenced by: '<Root>/Constant7'
   */
  0.0,

  /* Expression: 0
   * Referenced by: '<Root>/Constant8'
   */
  0.0,

  /* Expression: -1
   * Referenced by: '<Root>/Gain4'
   */
  -1.0,

  /* Expression: max_height_low
   * Referenced by: '<S45>/Limit Function 10ft to 1000ft'
   */
  1000.0,

  /* Expression: 10
   * Referenced by: '<S45>/Limit Function 10ft to 1000ft'
   */
  10.0,

  /* Expression: 1
   * Referenced by: '<S17>/Lw'
   */
  1.0,

  /* Expression: 0.1
   * Referenced by: '<S28>/sigma_wg '
   */
  0.1,

  /* Expression: h_vec
   * Referenced by: '<S27>/PreLook-Up Index Search  (altitude)'
   */
  { 500.0, 1750.0, 3750.0, 7500.0, 15000.0, 25000.0, 35000.0, 45000.0, 55000.0,
    65000.0, 75000.0, 80000.0 },

  /* Expression: [1:7]
   * Referenced by: '<S27>/PreLook-Up Index Search  (prob of exceed)'
   */
  { 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0 },

  /* Expression: sigma_vec'
   * Referenced by: '<S27>/Medium//High Altitude Intensity'
   */
  { 3.2, 2.2, 1.5, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 4.2, 3.6, 3.3,
    1.6, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 6.6, 6.9, 7.4, 6.7, 4.6, 2.7,
    0.4, 0.0, 0.0, 0.0, 0.0, 0.0, 8.6, 9.6, 10.6, 10.1, 8.0, 6.6, 5.0, 4.2, 2.7,
    0.0, 0.0, 0.0, 11.8, 13.0, 16.0, 15.1, 11.6, 9.7, 8.1, 8.2, 7.9, 4.9, 3.2,
    2.1, 15.6, 17.6, 23.0, 23.6, 22.1, 20.0, 16.0, 15.1, 12.1, 7.9, 6.2, 5.1,
    18.7, 21.5, 28.4, 30.2, 30.7, 31.0, 25.2, 23.1, 17.5, 10.7, 8.4, 7.2 },

  /* Expression: 0
   * Referenced by: '<S20>/White Noise'
   */
  0.0,

  /* Computed Parameter: WhiteNoise_StdDev_a
   * Referenced by: '<S20>/White Noise'
   */
  1.0,

  /* Expression: max_height_low
   * Referenced by: '<S28>/Limit Height h<1000ft'
   */
  1000.0,

  /* Expression: 0
   * Referenced by: '<S28>/Limit Height h<1000ft'
   */
  0.0,

  /* Expression: 1
   * Referenced by: '<S17>/Lv'
   */
  1.0,

  /* Computed Parameter: TransferFcn_A
   * Referenced by: '<Root>/Transfer Fcn'
   */
  { -0.898, -0.806 },

  /* Computed Parameter: TransferFcn_C
   * Referenced by: '<Root>/Transfer Fcn'
   */
  { 0.5303, 0.0 },

  /* Computed Parameter: TransferFcn1_A
   * Referenced by: '<Root>/Transfer Fcn1'
   */
  -0.01,

  /* Computed Parameter: TransferFcn1_C
   * Referenced by: '<Root>/Transfer Fcn1'
   */
  -0.0003571,

  /* Computed Parameter: TransferFcn1_D
   * Referenced by: '<Root>/Transfer Fcn1'
   */
  0.03571,

  /* Computed Parameter: MediumHighAltitudeIntensity_max
   * Referenced by: '<S27>/Medium//High Altitude Intensity'
   */
  { 11U, 6U },

  /* Start of '<S8>/Enabled Subsystem' */
  {
    /* Computed Parameter: Out1_Y0
     * Referenced by: '<S51>/Out1'
     */
    {
      0.0                              /* data */
    }
  }
  ,

  /* End of '<S8>/Enabled Subsystem' */

  /* Start of '<S7>/Enabled Subsystem' */
  {
    /* Computed Parameter: Out1_Y0
     * Referenced by: '<S50>/Out1'
     */
    {
      0.0                              /* data */
    }
  }
  ,

  /* End of '<S7>/Enabled Subsystem' */

  /* Start of '<S6>/Enabled Subsystem' */
  {
    /* Computed Parameter: Out1_Y0
     * Referenced by: '<S49>/Out1'
     */
    {
      false                            /* data */
    }
  }
  ,

  /* End of '<S6>/Enabled Subsystem' */

  /* Start of '<S5>/Enabled Subsystem' */
  {
    /* Computed Parameter: Out1_Y0
     * Referenced by: '<S48>/Out1'
     */
    {
      false                            /* data */
    }
  }
  /* End of '<S5>/Enabled Subsystem' */
};
