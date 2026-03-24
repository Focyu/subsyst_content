/*
 * subsystem_content_types.h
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

#ifndef subsystem_content_types_h_
#define subsystem_content_types_h_
#include "rtwtypes.h"
#ifndef DEFINED_TYPEDEF_FOR_SL_Bus_std_msgs_Bool_
#define DEFINED_TYPEDEF_FOR_SL_Bus_std_msgs_Bool_

typedef struct {
  boolean_T data;
} SL_Bus_std_msgs_Bool;

#endif

#ifndef DEFINED_TYPEDEF_FOR_SL_Bus_std_msgs_Float64_
#define DEFINED_TYPEDEF_FOR_SL_Bus_std_msgs_Float64_

typedef struct {
  real_T data;
} SL_Bus_std_msgs_Float64;

#endif

#ifndef struct_tag_sJ4ih70VmKcvCeguWN0mNVF
#define struct_tag_sJ4ih70VmKcvCeguWN0mNVF

struct tag_sJ4ih70VmKcvCeguWN0mNVF
{
  real_T sec;
  real_T nsec;
};

#endif                                 /* struct_tag_sJ4ih70VmKcvCeguWN0mNVF */

#ifndef typedef_sJ4ih70VmKcvCeguWN0mNVF
#define typedef_sJ4ih70VmKcvCeguWN0mNVF

typedef struct tag_sJ4ih70VmKcvCeguWN0mNVF sJ4ih70VmKcvCeguWN0mNVF;

#endif                                 /* typedef_sJ4ih70VmKcvCeguWN0mNVF */

#ifndef struct_tag_F1N0U29FA8BcY9i2BZipy
#define struct_tag_F1N0U29FA8BcY9i2BZipy

struct tag_F1N0U29FA8BcY9i2BZipy
{
  boolean_T matlabCodegenIsDeleted;
  int32_T isInitialized;
  boolean_T isSetupComplete;
  boolean_T QOSAvoidROSNamespaceConventions;
};

#endif                                 /* struct_tag_F1N0U29FA8BcY9i2BZipy */

#ifndef typedef_ros_slros2_internal_block_Sub_T
#define typedef_ros_slros2_internal_block_Sub_T

typedef struct tag_F1N0U29FA8BcY9i2BZipy ros_slros2_internal_block_Sub_T;

#endif                             /* typedef_ros_slros2_internal_block_Sub_T */

/* Parameters for system: '<S5>/Enabled Subsystem' */
typedef struct P_EnabledSubsystem_subsystem__T_ P_EnabledSubsystem_subsystem__T;

/* Parameters for system: '<S7>/Enabled Subsystem' */
typedef struct P_EnabledSubsystem_subsyste_m_T_ P_EnabledSubsystem_subsyste_m_T;

/* Parameters (default storage) */
typedef struct P_subsystem_content_T_ P_subsystem_content_T;

/* Forward declaration for rtModel */
typedef struct tag_RTM_subsystem_content_T RT_MODEL_subsystem_content_T;

#endif                                 /* subsystem_content_types_h_ */
