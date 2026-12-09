/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: x1669805216_simulink_rover_control_2_.c
 *
 * Code generated for Simulink model 'x1669805216_simulink_rover_control_2_'.
 *
 * Model version                  : 1.29
 * Simulink Coder version         : 25.2 (R2025b) 28-Jul-2025
 * C/C++ source code generated on : Tue Nov 24 12:09:41 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM Cortex
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "x1669805216_simulink_rover_control_2_.h"
#include "x1669805216_simulink_rover_control_2__types.h"
#include "rtwtypes.h"
#include <string.h>
#include "x1669805216_simulink_rover_control_2__private.h"
#include <stddef.h>
#include <math.h>

/* Block signals (default storage) */
B_x1669805216_simulink_rover__T x1669805216_simulink_rover_co_B;

/* Block states (default storage) */
DW_x1669805216_simulink_rover_T x1669805216_simulink_rover_c_DW;

/* Real-time model */
static RT_MODEL_x1669805216_simulink_T x1669805216_simulink_rover_c_M_;
RT_MODEL_x1669805216_simulink_T *const x1669805216_simulink_rover_c_M =
  &x1669805216_simulink_rover_c_M_;

/* Forward declaration for local functions */
static void mkrmotorcarrier_ServoMotor_Serv(const
  motorcarrier_blocks_mkrmo_iww_T *obj, int32_T b_value);
static void mkrmotorcarrier_ServoMotor_setu(motorcarrier_blocks_mkrmo_iww_T *obj);
static void x1669805216_si_SystemCore_setup(motorcarrier_blocks_mkrmoto_i_T *obj);
static void x1669805216__SystemCore_setup_i(motorcarrier_blocks_mkrmoto_i_T *obj);
static void mkrmotorcarrier_DCMotor_setup_i(motorcarrier_blocks_mkrmot_iw_T *obj);
static void mkrmotorcarrier_DCMotor_setupIm(motorcarrier_blocks_mkrmot_iw_T *obj);
void mul_wide_s32(int32_T in0, int32_T in1, uint32_T *ptrOutBitsHi, uint32_T
                  *ptrOutBitsLo)
{
  uint32_T absIn0;
  uint32_T absIn1;
  uint32_T in0Hi;
  uint32_T in0Lo;
  uint32_T in1Hi;
  uint32_T productHiLo;
  uint32_T productLoHi;
  absIn0 = in0 < 0 ? ~(uint32_T)/*MW:OvOk*/ in0 + 1U : (uint32_T)in0;
  absIn1 = in1 < 0 ? ~(uint32_T)/*MW:OvOk*/ in1 + 1U : (uint32_T)in1;
  in0Hi = absIn0 >> 16U;
  in0Lo = absIn0 & 65535U;
  in1Hi = absIn1 >> 16U;
  absIn0 = absIn1 & 65535U;
  productHiLo = in0Hi * absIn0;
  productLoHi = in0Lo * in1Hi;
  absIn0 *= in0Lo;
  absIn1 = 0U;
  in0Lo = (productLoHi << /*MW:OvBitwiseOk*/ 16U) + /*MW:OvCarryOk*/ absIn0;
  if (in0Lo < absIn0) {
    absIn1 = 1U;
  }

  absIn0 = in0Lo;
  in0Lo += /*MW:OvCarryOk*/ productHiLo << /*MW:OvBitwiseOk*/ 16U;
  if (in0Lo < absIn0) {
    absIn1++;
  }

  absIn0 = (((productLoHi >> 16U) + (productHiLo >> 16U)) + in0Hi * in1Hi) +
    absIn1;
  if ((in0 != 0) && ((in1 != 0) && ((in0 > 0) != (in1 > 0)))) {
    absIn0 = ~absIn0;
    in0Lo = ~in0Lo;
    in0Lo++;
    if (in0Lo == 0U) {
      absIn0++;
    }
  }

  *ptrOutBitsHi = absIn0;
  *ptrOutBitsLo = in0Lo;
}

int32_T mul_s32_sat(int32_T a, int32_T b)
{
  int32_T result;
  uint32_T u32_chi;
  uint32_T u32_clo;
  mul_wide_s32(a, b, &u32_chi, &u32_clo);
  if (((int32_T)u32_chi > 0) || ((u32_chi == 0U) && (u32_clo >= 2147483648U))) {
    result = MAX_int32_T;
  } else if (((int32_T)u32_chi < -1) || (((int32_T)u32_chi == -1) && (u32_clo <
               2147483648U))) {
    result = MIN_int32_T;
  } else {
    result = (int32_T)u32_clo;
  }

  return result;
}

real_T rt_roundd_snf(real_T u)
{
  real_T y;
  if (fabs(u) < 4.503599627370496E+15) {
    if (u >= 0.5) {
      y = floor(u + 0.5);
    } else if (u > -0.5) {
      y = u * 0.0;
    } else {
      y = ceil(u - 0.5);
    }
  } else {
    y = u;
  }

  return y;
}

static void mkrmotorcarrier_ServoMotor_Serv(const
  motorcarrier_blocks_mkrmo_iww_T *obj, int32_T b_value)
{
  int32_T x;
  int32_T z;
  uint32_T q;
  uint32_T y;
  uint8_T SwappedDataBytes[6];
  uint8_T final_data_to_write[6];
  uint8_T data_uint8[4];

  /* Start for MATLABSystem: '<S4>/ForkliftMotor' */
  x = mul_s32_sat(b_value, 21);
  if (x >= 0) {
    y = (uint32_T)x;
  } else if (x == MIN_int32_T) {
    y = 2147483648U;
  } else {
    y = (uint32_T)-x;
  }

  q = y / 180U;
  if (y - q * 180U >= 90U) {
    q++;
  }

  z = (int32_T)q;

  /* Start for MATLABSystem: '<S4>/ForkliftMotor' */
  if (x < 0) {
    z = -(int32_T)q;
  }

  x = z + 7;
  memcpy((void *)&data_uint8[0], (void *)&x, (size_t)4 * sizeof(uint8_T));

  /* Start for MATLABSystem: '<S4>/ForkliftMotor' */
  final_data_to_write[0] = 3U;
  final_data_to_write[1] = 2U;
  final_data_to_write[2] = data_uint8[0];
  final_data_to_write[3] = data_uint8[1];
  final_data_to_write[4] = data_uint8[2];
  final_data_to_write[5] = data_uint8[3];

  /* Start for MATLABSystem: '<S4>/ForkliftMotor' */
  memcpy((void *)&SwappedDataBytes[0], (void *)&final_data_to_write[0], (size_t)
         6 * sizeof(uint8_T));
  MW_I2C_MasterWrite(obj->i2cObj.I2CDriverObj.MW_I2C_HANDLE, 102U,
                     &SwappedDataBytes[0], 6U, false, false);
}

static void mkrmotorcarrier_ServoMotor_setu(motorcarrier_blocks_mkrmo_iww_T *obj)
{
  int32_T data;
  uint8_T SwappedDataBytes[6];
  uint8_T final_data_to_write[6];
  uint8_T data_uint8[4];

  /* Start for MATLABSystem: '<S4>/ForkliftMotor' */
  obj->i2cObj.I2CDriverObj.MW_I2C_HANDLE = MW_I2C_Open(0, MW_I2C_MASTER);
  obj->i2cObj.BusSpeed = 100000U;
  MW_I2C_SetBusSpeed(obj->i2cObj.I2CDriverObj.MW_I2C_HANDLE,
                     obj->i2cObj.BusSpeed);
  data = 100;

  /* Start for MATLABSystem: '<S4>/ForkliftMotor' */
  memcpy((void *)&data_uint8[0], (void *)&data, (size_t)4 * sizeof(uint8_T));
  final_data_to_write[0] = 4U;
  final_data_to_write[1] = 2U;
  final_data_to_write[2] = data_uint8[0];
  final_data_to_write[3] = data_uint8[1];
  final_data_to_write[4] = data_uint8[2];
  final_data_to_write[5] = data_uint8[3];

  /* Start for MATLABSystem: '<S4>/ForkliftMotor' */
  memcpy((void *)&SwappedDataBytes[0], (void *)&final_data_to_write[0], (size_t)
         6 * sizeof(uint8_T));
  MW_I2C_MasterWrite(obj->i2cObj.I2CDriverObj.MW_I2C_HANDLE, 102U,
                     &SwappedDataBytes[0], 6U, false, false);
}

static void x1669805216_si_SystemCore_setup(motorcarrier_blocks_mkrmoto_i_T *obj)
{
  int32_T data;
  uint8_T SwappedDataBytes[6];
  uint8_T final_data_to_write[6];
  uint8_T data_uint8[4];

  /* Start for MATLABSystem: '<S1>/Encoder1' */
  obj->isInitialized = 1;
  obj->i2cObj.I2CDriverObj.MW_I2C_HANDLE = MW_I2C_Open(0, MW_I2C_MASTER);
  obj->i2cObj.BusSpeed = 100000U;
  MW_I2C_SetBusSpeed(obj->i2cObj.I2CDriverObj.MW_I2C_HANDLE,
                     obj->i2cObj.BusSpeed);
  data = 0;

  /* Start for MATLABSystem: '<S1>/Encoder1' */
  memcpy((void *)&data_uint8[0], (void *)&data, (size_t)4 * sizeof(uint8_T));
  final_data_to_write[0] = 8U;
  final_data_to_write[1] = 0U;
  final_data_to_write[2] = data_uint8[0];
  final_data_to_write[3] = data_uint8[1];
  final_data_to_write[4] = data_uint8[2];
  final_data_to_write[5] = data_uint8[3];

  /* Start for MATLABSystem: '<S1>/Encoder1' */
  memcpy((void *)&SwappedDataBytes[0], (void *)&final_data_to_write[0], (size_t)
         6 * sizeof(uint8_T));
  MW_I2C_MasterWrite(obj->i2cObj.I2CDriverObj.MW_I2C_HANDLE, 102U,
                     &SwappedDataBytes[0], 6U, false, false);
  obj->isSetupComplete = true;
}

static void x1669805216__SystemCore_setup_i(motorcarrier_blocks_mkrmoto_i_T *obj)
{
  int32_T data;
  uint8_T SwappedDataBytes[6];
  uint8_T final_data_to_write[6];
  uint8_T data_uint8[4];

  /* Start for MATLABSystem: '<S1>/Encoder2' */
  obj->isInitialized = 1;
  obj->i2cObj.I2CDriverObj.MW_I2C_HANDLE = MW_I2C_Open(0, MW_I2C_MASTER);
  obj->i2cObj.BusSpeed = 100000U;
  MW_I2C_SetBusSpeed(obj->i2cObj.I2CDriverObj.MW_I2C_HANDLE,
                     obj->i2cObj.BusSpeed);
  data = 0;

  /* Start for MATLABSystem: '<S1>/Encoder2' */
  memcpy((void *)&data_uint8[0], (void *)&data, (size_t)4 * sizeof(uint8_T));
  final_data_to_write[0] = 8U;
  final_data_to_write[1] = 1U;
  final_data_to_write[2] = data_uint8[0];
  final_data_to_write[3] = data_uint8[1];
  final_data_to_write[4] = data_uint8[2];
  final_data_to_write[5] = data_uint8[3];

  /* Start for MATLABSystem: '<S1>/Encoder2' */
  memcpy((void *)&SwappedDataBytes[0], (void *)&final_data_to_write[0], (size_t)
         6 * sizeof(uint8_T));
  MW_I2C_MasterWrite(obj->i2cObj.I2CDriverObj.MW_I2C_HANDLE, 102U,
                     &SwappedDataBytes[0], 6U, false, false);
  obj->isSetupComplete = true;
}

static void mkrmotorcarrier_DCMotor_setup_i(motorcarrier_blocks_mkrmot_iw_T *obj)
{
  int32_T data;
  uint8_T SwappedDataBytes[6];
  uint8_T final_data_to_write[6];
  uint8_T data_uint8[4];

  /* Start for MATLABSystem: '<S3>/M1 M2 DC Motors4' */
  obj->i2cObj.I2CDriverObj.MW_I2C_HANDLE = MW_I2C_Open(0, MW_I2C_MASTER);
  obj->i2cObj.BusSpeed = 100000U;
  MW_I2C_SetBusSpeed(obj->i2cObj.I2CDriverObj.MW_I2C_HANDLE,
                     obj->i2cObj.BusSpeed);
  data = 100;

  /* Start for MATLABSystem: '<S3>/M1 M2 DC Motors4' */
  memcpy((void *)&data_uint8[0], (void *)&data, (size_t)4 * sizeof(uint8_T));
  final_data_to_write[0] = 6U;
  final_data_to_write[1] = 0U;
  final_data_to_write[2] = data_uint8[0];
  final_data_to_write[3] = data_uint8[1];
  final_data_to_write[4] = data_uint8[2];
  final_data_to_write[5] = data_uint8[3];

  /* Start for MATLABSystem: '<S3>/M1 M2 DC Motors4' */
  memcpy((void *)&SwappedDataBytes[0], (void *)&final_data_to_write[0], (size_t)
         6 * sizeof(uint8_T));
  MW_I2C_MasterWrite(obj->i2cObj.I2CDriverObj.MW_I2C_HANDLE, 102U,
                     &SwappedDataBytes[0], 6U, false, false);
}

static void mkrmotorcarrier_DCMotor_setupIm(motorcarrier_blocks_mkrmot_iw_T *obj)
{
  int32_T data;
  uint8_T SwappedDataBytes[6];
  uint8_T final_data_to_write[6];
  uint8_T data_uint8[4];

  /* Start for MATLABSystem: '<S2>/M1 M2 DC Motors4' */
  obj->i2cObj.I2CDriverObj.MW_I2C_HANDLE = MW_I2C_Open(0, MW_I2C_MASTER);
  obj->i2cObj.BusSpeed = 100000U;
  MW_I2C_SetBusSpeed(obj->i2cObj.I2CDriverObj.MW_I2C_HANDLE,
                     obj->i2cObj.BusSpeed);
  data = 100;

  /* Start for MATLABSystem: '<S2>/M1 M2 DC Motors4' */
  memcpy((void *)&data_uint8[0], (void *)&data, (size_t)4 * sizeof(uint8_T));
  final_data_to_write[0] = 6U;
  final_data_to_write[1] = 1U;
  final_data_to_write[2] = data_uint8[0];
  final_data_to_write[3] = data_uint8[1];
  final_data_to_write[4] = data_uint8[2];
  final_data_to_write[5] = data_uint8[3];

  /* Start for MATLABSystem: '<S2>/M1 M2 DC Motors4' */
  memcpy((void *)&SwappedDataBytes[0], (void *)&final_data_to_write[0], (size_t)
         6 * sizeof(uint8_T));
  MW_I2C_MasterWrite(obj->i2cObj.I2CDriverObj.MW_I2C_HANDLE, 102U,
                     &SwappedDataBytes[0], 6U, false, false);
}

/* Model step function */
void x1669805216_simulink_rover_control_2__step(void)
{
  int32_T In;
  uint32_T out;
  uint8_T out_raw[5];
  uint8_T output_raw[5];
  uint8_T data_uint8[4];
  uint8_T SwappedDataBytes[2];
  uint8_T final_data_to_write[2];
  uint8_T tmp;

  /* Reset subsysRan breadcrumbs */
  srClearBC(x1669805216_simulink_rover_c_DW.EnabledSubsystem_SubsysRanBC);

  /* Reset subsysRan breadcrumbs */
  srClearBC(x1669805216_simulink_rover_c_DW.Servo_Test_Enabled_Subsystem_Su);

  /* MATLABSystem: '<Root>/Battery Read' */
  final_data_to_write[0] = 13U;
  final_data_to_write[1] = 0U;
  memcpy((void *)&SwappedDataBytes[0], (void *)&final_data_to_write[0], (size_t)
         2 * sizeof(uint8_T));
  MW_I2C_MasterWrite
    (x1669805216_simulink_rover_c_DW.obj.i2cObj.I2CDriverObj.MW_I2C_HANDLE, 102U,
     &SwappedDataBytes[0], 2U, false, false);
  MW_I2C_MasterRead
    (x1669805216_simulink_rover_c_DW.obj.i2cObj.I2CDriverObj.MW_I2C_HANDLE, 102U,
     &output_raw[0], 5U, false, false);
  memcpy((void *)&out_raw[0], (void *)&output_raw[0], (size_t)5 * sizeof(uint8_T));
  memcpy((void *)&out, (void *)&out_raw[1], (size_t)1 * sizeof(uint32_T));
  if (out > 65535U) {
    out = 65535U;
  }

  /* MATLABSystem: '<Root>/Battery Read' */
  x1669805216_simulink_rover_co_B.BatteryRead = (uint16_T)out;

  /* Gain: '<Root>/ADC Value to Voltage Conversion' */
  x1669805216_simulink_rover_co_B.ADCValuetoVoltageConversion = (uint32_T)
    x1669805216_simulink_rover_co_P.ADCValuetoVoltageConversion_Gai *
    x1669805216_simulink_rover_co_B.BatteryRead;

  /* Constant: '<Root>/Constant' */
  x1669805216_simulink_rover_co_B.Constant =
    x1669805216_simulink_rover_co_P.Constant_Value;

  /* Outputs for Enabled SubSystem: '<Root>/Servo_Test_Enabled_Subsystem' incorporates:
   *  EnablePort: '<S4>/Enable'
   */
  /* Constant: '<Root>/Servo enable' */
  if (x1669805216_simulink_rover_co_P.Servoenable_Value > 0.0) {
    /* MATLABSystem: '<S4>/ForkliftMotor' */
    x1669805216_simulink_rover_co_B.Product = rt_roundd_snf
      (x1669805216_simulink_rover_co_B.Constant);
    if (x1669805216_simulink_rover_co_B.Product < 2.147483648E+9) {
      if (x1669805216_simulink_rover_co_B.Product >= -2.147483648E+9) {
        In = (int32_T)x1669805216_simulink_rover_co_B.Product;
      } else {
        In = MIN_int32_T;
      }
    } else {
      In = MAX_int32_T;
    }

    mkrmotorcarrier_ServoMotor_Serv(&x1669805216_simulink_rover_c_DW.obj_f, In);

    /* End of MATLABSystem: '<S4>/ForkliftMotor' */
    srUpdateBC(x1669805216_simulink_rover_c_DW.Servo_Test_Enabled_Subsystem_Su);
  }

  /* End of Constant: '<Root>/Servo enable' */
  /* End of Outputs for SubSystem: '<Root>/Servo_Test_Enabled_Subsystem' */

  /* Outputs for Enabled SubSystem: '<Root>/Enabled Subsystem' incorporates:
   *  EnablePort: '<S1>/Enable'
   */
  /* Constant: '<Root>/Encoder enable' */
  if (x1669805216_simulink_rover_co_P.Encoderenable_Value > 0.0) {
    /* MATLABSystem: '<S1>/Encoder1' */
    final_data_to_write[0] = 7U;
    final_data_to_write[1] = 0U;
    memcpy((void *)&SwappedDataBytes[0], (void *)&final_data_to_write[0],
           (size_t)2 * sizeof(uint8_T));
    MW_I2C_MasterWrite
      (x1669805216_simulink_rover_c_DW.obj_n.i2cObj.I2CDriverObj.MW_I2C_HANDLE,
       102U, &SwappedDataBytes[0], 2U, false, false);
    MW_I2C_MasterRead
      (x1669805216_simulink_rover_c_DW.obj_n.i2cObj.I2CDriverObj.MW_I2C_HANDLE,
       102U, &output_raw[0], 5U, false, false);
    memcpy((void *)&out_raw[0], (void *)&output_raw[0], (size_t)5 * sizeof
           (uint8_T));
    memcpy((void *)&x1669805216_simulink_rover_co_B.Encoder1, (void *)&out_raw[1],
           (size_t)1 * sizeof(int32_T));

    /* MATLABSystem: '<S1>/Encoder2' */
    final_data_to_write[0] = 7U;
    final_data_to_write[1] = 1U;
    memcpy((void *)&SwappedDataBytes[0], (void *)&final_data_to_write[0],
           (size_t)2 * sizeof(uint8_T));
    MW_I2C_MasterWrite
      (x1669805216_simulink_rover_c_DW.obj_l.i2cObj.I2CDriverObj.MW_I2C_HANDLE,
       102U, &SwappedDataBytes[0], 2U, false, false);
    MW_I2C_MasterRead
      (x1669805216_simulink_rover_c_DW.obj_l.i2cObj.I2CDriverObj.MW_I2C_HANDLE,
       102U, &output_raw[0], 5U, false, false);
    memcpy((void *)&out_raw[0], (void *)&output_raw[0], (size_t)5 * sizeof
           (uint8_T));
    memcpy((void *)&x1669805216_simulink_rover_co_B.Encoder2, (void *)&out_raw[1],
           (size_t)1 * sizeof(int32_T));
    srUpdateBC(x1669805216_simulink_rover_c_DW.EnabledSubsystem_SubsysRanBC);
  }

  /* End of Constant: '<Root>/Encoder enable' */
  /* End of Outputs for SubSystem: '<Root>/Enabled Subsystem' */
  /* Outputs for Atomic SubSystem: '<Root>/Run Motor' */
  /* Product: '<S3>/Product' incorporates:
   *  Constant: '<Root>/Motor enable'
   *  Constant: '<Root>/PWM'
   */
  x1669805216_simulink_rover_co_B.Product =
    x1669805216_simulink_rover_co_P.PWM_Value *
    x1669805216_simulink_rover_co_P.Motorenable_Value;

  /* MATLABSystem: '<S3>/M1 M2 DC Motors4' */
  if (x1669805216_simulink_rover_co_B.Product > 100.0) {
    In = 100;
  } else if (x1669805216_simulink_rover_co_B.Product < -100.0) {
    In = -100;
  } else {
    x1669805216_simulink_rover_co_B.Product = rt_roundd_snf
      (x1669805216_simulink_rover_co_B.Product);
    if (x1669805216_simulink_rover_co_B.Product < 2.147483648E+9) {
      In = (int32_T)x1669805216_simulink_rover_co_B.Product;
    } else {
      In = MAX_int32_T;
    }
  }

  memcpy((void *)&data_uint8[0], (void *)&In, (size_t)4 * sizeof(uint8_T));
  x1669805216_simulink_rover_co_B.final_data_to_write[0] = 5U;
  x1669805216_simulink_rover_co_B.final_data_to_write[1] = 0U;
  x1669805216_simulink_rover_co_B.final_data_to_write[2] = data_uint8[0];
  x1669805216_simulink_rover_co_B.final_data_to_write[3] = data_uint8[1];
  x1669805216_simulink_rover_co_B.final_data_to_write[4] = data_uint8[2];
  x1669805216_simulink_rover_co_B.final_data_to_write[5] = data_uint8[3];
  memcpy((void *)&x1669805216_simulink_rover_co_B.SwappedDataBytes[0], (void *)
         &x1669805216_simulink_rover_co_B.final_data_to_write[0], (size_t)6 *
         sizeof(uint8_T));
  MW_I2C_MasterWrite
    (x1669805216_simulink_rover_c_DW.obj_b.i2cObj.I2CDriverObj.MW_I2C_HANDLE,
     102U, &x1669805216_simulink_rover_co_B.SwappedDataBytes[0], 6U, false,
     false);

  /* End of MATLABSystem: '<S3>/M1 M2 DC Motors4' */
  /* End of Outputs for SubSystem: '<Root>/Run Motor' */

  /* Outputs for Atomic SubSystem: '<Root>/Run Innertial Wheel' */
  /* Product: '<S2>/Product' incorporates:
   *  Constant: '<Root>/Motor enable1'
   *  Constant: '<Root>/PWM1'
   */
  x1669805216_simulink_rover_co_B.Product =
    x1669805216_simulink_rover_co_P.PWM1_Value *
    x1669805216_simulink_rover_co_P.Motorenable1_Value;

  /* MATLABSystem: '<S2>/M1 M2 DC Motors4' */
  if (x1669805216_simulink_rover_co_B.Product > 100.0) {
    In = 100;
  } else if (x1669805216_simulink_rover_co_B.Product < -100.0) {
    In = -100;
  } else {
    x1669805216_simulink_rover_co_B.Product = rt_roundd_snf
      (x1669805216_simulink_rover_co_B.Product);
    if (x1669805216_simulink_rover_co_B.Product < 2.147483648E+9) {
      In = (int32_T)x1669805216_simulink_rover_co_B.Product;
    } else {
      In = MAX_int32_T;
    }
  }

  memcpy((void *)&data_uint8[0], (void *)&In, (size_t)4 * sizeof(uint8_T));
  x1669805216_simulink_rover_co_B.final_data_to_write[0] = 5U;
  x1669805216_simulink_rover_co_B.final_data_to_write[1] = 1U;
  x1669805216_simulink_rover_co_B.final_data_to_write[2] = data_uint8[0];
  x1669805216_simulink_rover_co_B.final_data_to_write[3] = data_uint8[1];
  x1669805216_simulink_rover_co_B.final_data_to_write[4] = data_uint8[2];
  x1669805216_simulink_rover_co_B.final_data_to_write[5] = data_uint8[3];
  memcpy((void *)&x1669805216_simulink_rover_co_B.SwappedDataBytes[0], (void *)
         &x1669805216_simulink_rover_co_B.final_data_to_write[0], (size_t)6 *
         sizeof(uint8_T));
  MW_I2C_MasterWrite
    (x1669805216_simulink_rover_c_DW.obj_p.i2cObj.I2CDriverObj.MW_I2C_HANDLE,
     102U, &x1669805216_simulink_rover_co_B.SwappedDataBytes[0], 6U, false,
     false);

  /* End of MATLABSystem: '<S2>/M1 M2 DC Motors4' */
  /* End of Outputs for SubSystem: '<Root>/Run Innertial Wheel' */

  /* Constant: '<Root>/On//Off LED' */
  x1669805216_simulink_rover_co_B.OnOffLED =
    x1669805216_simulink_rover_co_P.OnOffLED_Value;

  /* MATLABSystem: '<Root>/On-board LED' */
  x1669805216_simulink_rover_co_B.Product = rt_roundd_snf
    (x1669805216_simulink_rover_co_B.OnOffLED);
  if (x1669805216_simulink_rover_co_B.Product < 256.0) {
    if (x1669805216_simulink_rover_co_B.Product >= 0.0) {
      tmp = (uint8_T)x1669805216_simulink_rover_co_B.Product;
    } else {
      tmp = 0U;
    }
  } else {
    tmp = MAX_uint8_T;
  }

  writeDigitalPin(13, tmp);

  /* End of MATLABSystem: '<Root>/On-board LED' */

  /* Update absolute time for base rate */
  /* The "clockTick0" counts the number of times the code of this task has
   * been executed. The absolute time is the multiplication of "clockTick0"
   * and "Timing.stepSize0". Size of "clockTick0" ensures timer will not
   * overflow during the application lifespan selected.
   */
  x1669805216_simulink_rover_c_M->Timing.taskTime0 =
    ((time_T)(++x1669805216_simulink_rover_c_M->Timing.clockTick0)) *
    x1669805216_simulink_rover_c_M->Timing.stepSize0;
}

/* Model initialize function */
void x1669805216_simulink_rover_control_2__initialize(void)
{
  /* Registration code */
  rtmSetTFinal(x1669805216_simulink_rover_c_M, -1);
  x1669805216_simulink_rover_c_M->Timing.stepSize0 = 0.1;

  /* External mode info */
  x1669805216_simulink_rover_c_M->Sizes.checksums[0] = (3393474657U);
  x1669805216_simulink_rover_c_M->Sizes.checksums[1] = (2085834185U);
  x1669805216_simulink_rover_c_M->Sizes.checksums[2] = (843408246U);
  x1669805216_simulink_rover_c_M->Sizes.checksums[3] = (1074897691U);

  {
    static const sysRanDType rtAlwaysEnabled = SUBSYS_RAN_BC_ENABLE;
    static RTWExtModeInfo rt_ExtModeInfo;
    static const sysRanDType *systemRan[12];
    x1669805216_simulink_rover_c_M->extModeInfo = (&rt_ExtModeInfo);
    rteiSetSubSystemActiveVectorAddresses(&rt_ExtModeInfo, systemRan);
    systemRan[0] = &rtAlwaysEnabled;
    systemRan[1] = &rtAlwaysEnabled;
    systemRan[2] = (sysRanDType *)
      &x1669805216_simulink_rover_c_DW.EnabledSubsystem_SubsysRanBC;
    systemRan[3] = (sysRanDType *)
      &x1669805216_simulink_rover_c_DW.EnabledSubsystem_SubsysRanBC;
    systemRan[4] = (sysRanDType *)
      &x1669805216_simulink_rover_c_DW.EnabledSubsystem_SubsysRanBC;
    systemRan[5] = &rtAlwaysEnabled;
    systemRan[6] = &rtAlwaysEnabled;
    systemRan[7] = &rtAlwaysEnabled;
    systemRan[8] = &rtAlwaysEnabled;
    systemRan[9] = &rtAlwaysEnabled;
    systemRan[10] = (sysRanDType *)
      &x1669805216_simulink_rover_c_DW.Servo_Test_Enabled_Subsystem_Su;
    systemRan[11] = (sysRanDType *)
      &x1669805216_simulink_rover_c_DW.Servo_Test_Enabled_Subsystem_Su;
    rteiSetModelMappingInfoPtr(x1669805216_simulink_rover_c_M->extModeInfo,
      &x1669805216_simulink_rover_c_M->SpecialInfo.mappingInfo);
    rteiSetChecksumsPtr(x1669805216_simulink_rover_c_M->extModeInfo,
                        x1669805216_simulink_rover_c_M->Sizes.checksums);
    rteiSetTPtr(x1669805216_simulink_rover_c_M->extModeInfo, rtmGetTPtr
                (x1669805216_simulink_rover_c_M));
  }

  /* Start for MATLABSystem: '<S4>/ForkliftMotor' */
  x1669805216_simulink_rover_c_DW.obj_f.i2cObj.DefaultMaximumBusSpeedInHz =
    400000.0;
  x1669805216_simulink_rover_c_DW.obj_f.i2cObj.isInitialized = 0;
  x1669805216_simulink_rover_c_DW.obj_f.i2cObj.I2CDriverObj.MW_I2C_HANDLE = NULL;
  x1669805216_simulink_rover_c_DW.obj_f.i2cObj.matlabCodegenIsDeleted = false;
  x1669805216_simulink_rover_c_DW.obj_f.matlabCodegenIsDeleted = false;
  x1669805216_simulink_rover_c_DW.obj_f.isSetupComplete = false;
  x1669805216_simulink_rover_c_DW.obj_f.isInitialized = 1;
  mkrmotorcarrier_ServoMotor_setu(&x1669805216_simulink_rover_c_DW.obj_f);
  x1669805216_simulink_rover_c_DW.obj_f.isSetupComplete = true;

  /* End of SystemInitialize for SubSystem: '<Root>/Servo_Test_Enabled_Subsystem' */
  /* Start for MATLABSystem: '<S1>/Encoder1' */
  x1669805216_simulink_rover_c_DW.obj_n.isInitialized = 0;
  x1669805216_simulink_rover_c_DW.obj_n.i2cObj.DefaultMaximumBusSpeedInHz =
    400000.0;
  x1669805216_simulink_rover_c_DW.obj_n.i2cObj.isInitialized = 0;
  x1669805216_simulink_rover_c_DW.obj_n.i2cObj.I2CDriverObj.MW_I2C_HANDLE = NULL;
  x1669805216_simulink_rover_c_DW.obj_n.i2cObj.matlabCodegenIsDeleted = false;
  x1669805216_simulink_rover_c_DW.obj_n.matlabCodegenIsDeleted = false;
  x1669805216_si_SystemCore_setup(&x1669805216_simulink_rover_c_DW.obj_n);

  /* Start for MATLABSystem: '<S1>/Encoder2' */
  x1669805216_simulink_rover_c_DW.obj_l.isInitialized = 0;
  x1669805216_simulink_rover_c_DW.obj_l.i2cObj.DefaultMaximumBusSpeedInHz =
    400000.0;
  x1669805216_simulink_rover_c_DW.obj_l.i2cObj.isInitialized = 0;
  x1669805216_simulink_rover_c_DW.obj_l.i2cObj.I2CDriverObj.MW_I2C_HANDLE = NULL;
  x1669805216_simulink_rover_c_DW.obj_l.i2cObj.matlabCodegenIsDeleted = false;
  x1669805216_simulink_rover_c_DW.obj_l.matlabCodegenIsDeleted = false;
  x1669805216__SystemCore_setup_i(&x1669805216_simulink_rover_c_DW.obj_l);

  /* SystemInitialize for MATLABSystem: '<S1>/Encoder1' incorporates:
   *  Outport: '<S1>/Out1'
   */
  x1669805216_simulink_rover_co_B.Encoder1 =
    x1669805216_simulink_rover_co_P.Out1_Y0;

  /* SystemInitialize for MATLABSystem: '<S1>/Encoder2' incorporates:
   *  Outport: '<S1>/Out2'
   */
  x1669805216_simulink_rover_co_B.Encoder2 =
    x1669805216_simulink_rover_co_P.Out2_Y0;

  /* End of SystemInitialize for SubSystem: '<Root>/Enabled Subsystem' */

  /* SystemInitialize for Atomic SubSystem: '<Root>/Run Motor' */
  /* Start for MATLABSystem: '<S3>/M1 M2 DC Motors4' */
  x1669805216_simulink_rover_c_DW.obj_b.i2cObj.DefaultMaximumBusSpeedInHz =
    400000.0;
  x1669805216_simulink_rover_c_DW.obj_b.i2cObj.isInitialized = 0;
  x1669805216_simulink_rover_c_DW.obj_b.i2cObj.I2CDriverObj.MW_I2C_HANDLE = NULL;
  x1669805216_simulink_rover_c_DW.obj_b.i2cObj.matlabCodegenIsDeleted = false;
  x1669805216_simulink_rover_c_DW.obj_b.matlabCodegenIsDeleted = false;
  x1669805216_simulink_rover_c_DW.obj_b.isSetupComplete = false;
  x1669805216_simulink_rover_c_DW.obj_b.isInitialized = 1;
  mkrmotorcarrier_DCMotor_setup_i(&x1669805216_simulink_rover_c_DW.obj_b);
  x1669805216_simulink_rover_c_DW.obj_b.isSetupComplete = true;

  /* End of SystemInitialize for SubSystem: '<Root>/Run Motor' */

  /* SystemInitialize for Atomic SubSystem: '<Root>/Run Innertial Wheel' */
  /* Start for MATLABSystem: '<S2>/M1 M2 DC Motors4' */
  x1669805216_simulink_rover_c_DW.obj_p.i2cObj.DefaultMaximumBusSpeedInHz =
    400000.0;
  x1669805216_simulink_rover_c_DW.obj_p.i2cObj.isInitialized = 0;
  x1669805216_simulink_rover_c_DW.obj_p.i2cObj.I2CDriverObj.MW_I2C_HANDLE = NULL;
  x1669805216_simulink_rover_c_DW.obj_p.i2cObj.matlabCodegenIsDeleted = false;
  x1669805216_simulink_rover_c_DW.obj_p.matlabCodegenIsDeleted = false;
  x1669805216_simulink_rover_c_DW.obj_p.isSetupComplete = false;
  x1669805216_simulink_rover_c_DW.obj_p.isInitialized = 1;
  mkrmotorcarrier_DCMotor_setupIm(&x1669805216_simulink_rover_c_DW.obj_p);
  x1669805216_simulink_rover_c_DW.obj_p.isSetupComplete = true;

  /* End of SystemInitialize for SubSystem: '<Root>/Run Innertial Wheel' */

  /* Start for MATLABSystem: '<Root>/Battery Read' */
  x1669805216_simulink_rover_c_DW.obj.i2cObj.DefaultMaximumBusSpeedInHz =
    400000.0;
  x1669805216_simulink_rover_c_DW.obj.i2cObj.isInitialized = 0;
  x1669805216_simulink_rover_c_DW.obj.i2cObj.matlabCodegenIsDeleted = false;
  x1669805216_simulink_rover_c_DW.obj.matlabCodegenIsDeleted = false;
  x1669805216_simulink_rover_c_DW.obj.isInitialized = 1;
  x1669805216_simulink_rover_c_DW.obj.i2cObj.I2CDriverObj.MW_I2C_HANDLE =
    MW_I2C_Open(0, MW_I2C_MASTER);
  x1669805216_simulink_rover_c_DW.obj.i2cObj.BusSpeed = 100000U;
  MW_I2C_SetBusSpeed
    (x1669805216_simulink_rover_c_DW.obj.i2cObj.I2CDriverObj.MW_I2C_HANDLE,
     100000U);
  x1669805216_simulink_rover_c_DW.obj.isSetupComplete = true;

  /* Start for MATLABSystem: '<Root>/On-board LED' */
  x1669805216_simulink_rover_c_DW.obj_j.matlabCodegenIsDeleted = false;
  x1669805216_simulink_rover_c_DW.obj_j.isInitialized = 1;
  digitalIOSetup(13, 1);
  x1669805216_simulink_rover_c_DW.obj_j.isSetupComplete = true;
}

/* Model terminate function */
void x1669805216_simulink_rover_control_2__terminate(void)
{
  int32_T b_value;
  uint8_T SwappedDataBytes[6];
  uint8_T final_data_to_write[6];
  uint8_T data_uint8[4];

  /* Terminate for MATLABSystem: '<Root>/Battery Read' */
  if (!x1669805216_simulink_rover_c_DW.obj.matlabCodegenIsDeleted) {
    x1669805216_simulink_rover_c_DW.obj.matlabCodegenIsDeleted = true;
    if ((x1669805216_simulink_rover_c_DW.obj.isInitialized == 1) &&
        x1669805216_simulink_rover_c_DW.obj.isSetupComplete) {
      MW_I2C_Close
        (x1669805216_simulink_rover_c_DW.obj.i2cObj.I2CDriverObj.MW_I2C_HANDLE);
    }
  }

  if (!x1669805216_simulink_rover_c_DW.obj.i2cObj.matlabCodegenIsDeleted) {
    x1669805216_simulink_rover_c_DW.obj.i2cObj.matlabCodegenIsDeleted = true;
    if (x1669805216_simulink_rover_c_DW.obj.i2cObj.isInitialized == 1) {
      x1669805216_simulink_rover_c_DW.obj.i2cObj.isInitialized = 2;
    }
  }

  /* End of Terminate for MATLABSystem: '<Root>/Battery Read' */
  /* Terminate for Enabled SubSystem: '<Root>/Servo_Test_Enabled_Subsystem' */
  /* Terminate for MATLABSystem: '<S4>/ForkliftMotor' */
  if (!x1669805216_simulink_rover_c_DW.obj_f.matlabCodegenIsDeleted) {
    x1669805216_simulink_rover_c_DW.obj_f.matlabCodegenIsDeleted = true;
    if ((x1669805216_simulink_rover_c_DW.obj_f.isInitialized == 1) &&
        x1669805216_simulink_rover_c_DW.obj_f.isSetupComplete) {
      mkrmotorcarrier_ServoMotor_Serv(&x1669805216_simulink_rover_c_DW.obj_f, 0);
      MW_I2C_Close
        (x1669805216_simulink_rover_c_DW.obj_f.i2cObj.I2CDriverObj.MW_I2C_HANDLE);
    }
  }

  if (!x1669805216_simulink_rover_c_DW.obj_f.i2cObj.matlabCodegenIsDeleted) {
    x1669805216_simulink_rover_c_DW.obj_f.i2cObj.matlabCodegenIsDeleted = true;
    if (x1669805216_simulink_rover_c_DW.obj_f.i2cObj.isInitialized == 1) {
      x1669805216_simulink_rover_c_DW.obj_f.i2cObj.isInitialized = 2;
    }
  }

  /* End of Terminate for MATLABSystem: '<S4>/ForkliftMotor' */
  /* Terminate for Enabled SubSystem: '<Root>/Enabled Subsystem' */
  /* Terminate for MATLABSystem: '<S1>/Encoder1' */
  if (!x1669805216_simulink_rover_c_DW.obj_n.matlabCodegenIsDeleted) {
    x1669805216_simulink_rover_c_DW.obj_n.matlabCodegenIsDeleted = true;
    if ((x1669805216_simulink_rover_c_DW.obj_n.isInitialized == 1) &&
        x1669805216_simulink_rover_c_DW.obj_n.isSetupComplete) {
      MW_I2C_Close
        (x1669805216_simulink_rover_c_DW.obj_n.i2cObj.I2CDriverObj.MW_I2C_HANDLE);
    }
  }

  if (!x1669805216_simulink_rover_c_DW.obj_n.i2cObj.matlabCodegenIsDeleted) {
    x1669805216_simulink_rover_c_DW.obj_n.i2cObj.matlabCodegenIsDeleted = true;
    if (x1669805216_simulink_rover_c_DW.obj_n.i2cObj.isInitialized == 1) {
      x1669805216_simulink_rover_c_DW.obj_n.i2cObj.isInitialized = 2;
    }
  }

  /* End of Terminate for MATLABSystem: '<S1>/Encoder1' */
  /* Terminate for MATLABSystem: '<S1>/Encoder2' */
  if (!x1669805216_simulink_rover_c_DW.obj_l.matlabCodegenIsDeleted) {
    x1669805216_simulink_rover_c_DW.obj_l.matlabCodegenIsDeleted = true;
    if ((x1669805216_simulink_rover_c_DW.obj_l.isInitialized == 1) &&
        x1669805216_simulink_rover_c_DW.obj_l.isSetupComplete) {
      MW_I2C_Close
        (x1669805216_simulink_rover_c_DW.obj_l.i2cObj.I2CDriverObj.MW_I2C_HANDLE);
    }
  }

  if (!x1669805216_simulink_rover_c_DW.obj_l.i2cObj.matlabCodegenIsDeleted) {
    x1669805216_simulink_rover_c_DW.obj_l.i2cObj.matlabCodegenIsDeleted = true;
    if (x1669805216_simulink_rover_c_DW.obj_l.i2cObj.isInitialized == 1) {
      x1669805216_simulink_rover_c_DW.obj_l.i2cObj.isInitialized = 2;
    }
  }

  /* End of Terminate for MATLABSystem: '<S1>/Encoder2' */
  /* Terminate for Atomic SubSystem: '<Root>/Run Motor' */
  /* Terminate for MATLABSystem: '<S3>/M1 M2 DC Motors4' */
  if (!x1669805216_simulink_rover_c_DW.obj_b.matlabCodegenIsDeleted) {
    x1669805216_simulink_rover_c_DW.obj_b.matlabCodegenIsDeleted = true;
    if ((x1669805216_simulink_rover_c_DW.obj_b.isInitialized == 1) &&
        x1669805216_simulink_rover_c_DW.obj_b.isSetupComplete) {
      b_value = 0;
      memcpy((void *)&data_uint8[0], (void *)&b_value, (size_t)4 * sizeof
             (uint8_T));
      final_data_to_write[0] = 5U;
      final_data_to_write[1] = 0U;
      final_data_to_write[2] = data_uint8[0];
      final_data_to_write[3] = data_uint8[1];
      final_data_to_write[4] = data_uint8[2];
      final_data_to_write[5] = data_uint8[3];
      memcpy((void *)&SwappedDataBytes[0], (void *)&final_data_to_write[0],
             (size_t)6 * sizeof(uint8_T));
      MW_I2C_MasterWrite
        (x1669805216_simulink_rover_c_DW.obj_b.i2cObj.I2CDriverObj.MW_I2C_HANDLE,
         102U, &SwappedDataBytes[0], 6U, false, false);
    }
  }

  if (!x1669805216_simulink_rover_c_DW.obj_b.i2cObj.matlabCodegenIsDeleted) {
    x1669805216_simulink_rover_c_DW.obj_b.i2cObj.matlabCodegenIsDeleted = true;
    if (x1669805216_simulink_rover_c_DW.obj_b.i2cObj.isInitialized == 1) {
      x1669805216_simulink_rover_c_DW.obj_b.i2cObj.isInitialized = 2;
    }
  }

  /* End of Terminate for MATLABSystem: '<S3>/M1 M2 DC Motors4' */
  /* End of Terminate for SubSystem: '<Root>/Run Motor' */

  /* Terminate for Atomic SubSystem: '<Root>/Run Innertial Wheel' */
  /* Terminate for MATLABSystem: '<S2>/M1 M2 DC Motors4' */
  if (!x1669805216_simulink_rover_c_DW.obj_p.matlabCodegenIsDeleted) {
    x1669805216_simulink_rover_c_DW.obj_p.matlabCodegenIsDeleted = true;
    if ((x1669805216_simulink_rover_c_DW.obj_p.isInitialized == 1) &&
        x1669805216_simulink_rover_c_DW.obj_p.isSetupComplete) {
      b_value = 0;
      memcpy((void *)&data_uint8[0], (void *)&b_value, (size_t)4 * sizeof
             (uint8_T));
      final_data_to_write[0] = 5U;
      final_data_to_write[1] = 1U;
      final_data_to_write[2] = data_uint8[0];
      final_data_to_write[3] = data_uint8[1];
      final_data_to_write[4] = data_uint8[2];
      final_data_to_write[5] = data_uint8[3];
      memcpy((void *)&SwappedDataBytes[0], (void *)&final_data_to_write[0],
             (size_t)6 * sizeof(uint8_T));
      MW_I2C_MasterWrite
        (x1669805216_simulink_rover_c_DW.obj_p.i2cObj.I2CDriverObj.MW_I2C_HANDLE,
         102U, &SwappedDataBytes[0], 6U, false, false);
    }
  }

  if (!x1669805216_simulink_rover_c_DW.obj_p.i2cObj.matlabCodegenIsDeleted) {
    x1669805216_simulink_rover_c_DW.obj_p.i2cObj.matlabCodegenIsDeleted = true;
    if (x1669805216_simulink_rover_c_DW.obj_p.i2cObj.isInitialized == 1) {
      x1669805216_simulink_rover_c_DW.obj_p.i2cObj.isInitialized = 2;
    }
  }

  /* End of Terminate for MATLABSystem: '<S2>/M1 M2 DC Motors4' */
  /* End of Terminate for SubSystem: '<Root>/Run Innertial Wheel' */

  /* Terminate for MATLABSystem: '<Root>/On-board LED' */
  if (!x1669805216_simulink_rover_c_DW.obj_j.matlabCodegenIsDeleted) {
    x1669805216_simulink_rover_c_DW.obj_j.matlabCodegenIsDeleted = true;
  }

  /* End of Terminate for MATLABSystem: '<Root>/On-board LED' */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
