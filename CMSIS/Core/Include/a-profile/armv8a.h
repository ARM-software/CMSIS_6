/*
 * Copyright (c) 2009-2024 ARM Limited. All rights reserved.
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Licensed under the Apache License, Version 2.0 (the License); you may
 * not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an AS IS BASIS, WITHOUT
 * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#if   defined ( __ICCARM__ )
  #pragma system_include         /* treat file as system include file for MISRA check */
#elif defined (__clang__)
  #pragma clang system_header   /* treat file as system include file */
#endif

#ifndef __ARM_V8A_GENERIC
#define __ARM_V8A_GENERIC

#ifdef __cplusplus
 extern "C" {
#endif

/*******************************************************************************
 *                 CMSIS definitions
 ******************************************************************************/
/**
  \ingroup ARMv8-A
  @{
 */

#include "cmsis_version.h"

/** __FPU_USED indicates whether an FPU is used or not.
    For this, __FPU_PRESENT has to be checked prior to making use of FPU specific registers and functions.
*/
#if defined ( __CC_ARM )
  #if defined (__TARGET_FPU_VFP)
    #if defined (__FPU_PRESENT) && (__FPU_PRESENT == 1U)
      #define __FPU_USED       1U
    #else
      #error "Compiler generates FPU instructions for a device without an FPU (check __FPU_PRESENT)"
      #define __FPU_USED       0U
    #endif
  #else
    #define __FPU_USED         0U
  #endif

  #if defined (__ARM_FEATURE_DSP) && (__ARM_FEATURE_DSP == 1U)
    #if defined (__DSP_PRESENT) && (__DSP_PRESENT == 1U)
      #define __DSP_USED       1U
    #else
      #error "Compiler generates DSP (SIMD) instructions for a devices without DSP extensions (check __DSP_PRESENT)"
      #define __DSP_USED         0U
    #endif
  #else
    #define __DSP_USED         0U
  #endif

#elif defined (__ARMCC_VERSION) && (__ARMCC_VERSION >= 6010050)
  #if defined (__ARM_FP)
    #if defined (__FPU_PRESENT) && (__FPU_PRESENT == 1U)
      #define __FPU_USED       1U
    #else
      #error "Compiler generates FPU instructions for a device without an FPU (check __FPU_PRESENT)"
      #define __FPU_USED       0U
    #endif
  #else
    #define __FPU_USED         0U
  #endif

  #if defined (__ARM_FEATURE_DSP) && (__ARM_FEATURE_DSP == 1U)
    #if defined (__DSP_PRESENT) && (__DSP_PRESENT == 1U)
      #define __DSP_USED       1U
    #else
      #error "Compiler generates DSP (SIMD) instructions for a devices without DSP extensions (check __DSP_PRESENT)"
      #define __DSP_USED         0U
    #endif
  #else
    #define __DSP_USED         0U
  #endif

#elif defined ( __ICCARM__ )
  #if defined (__ARMVFP__)
    #if defined (__FPU_PRESENT) && (__FPU_PRESENT == 1U)
      #define __FPU_USED       1U
    #else
      #error "Compiler generates FPU instructions for a device without an FPU (check __FPU_PRESENT)"
      #define __FPU_USED       0U
    #endif
  #else
    #define __FPU_USED         0U
  #endif

  #if defined (__ARM_FEATURE_DSP) && (__ARM_FEATURE_DSP == 1U)
    #if defined (__DSP_PRESENT) && (__DSP_PRESENT == 1U)
      #define __DSP_USED       1U
    #else
      #error "Compiler generates DSP (SIMD) instructions for a devices without DSP extensions (check __DSP_PRESENT)"
      #define __DSP_USED         0U
    #endif
  #else
    #define __DSP_USED         0U
  #endif

#elif defined ( __TMS470__ )
  #if defined __TI_VFP_SUPPORT__
    #if defined (__FPU_PRESENT) && (__FPU_PRESENT == 1U)
      #define __FPU_USED       1U
    #else
      #error "Compiler generates FPU instructions for a device without an FPU (check __FPU_PRESENT)"
      #define __FPU_USED       0U
    #endif
  #else
    #define __FPU_USED         0U
  #endif

#elif defined ( __GNUC__ )
  #if defined (__ARM_FP) && (__ARM_FP==0xE)
    #if defined (__FPU_PRESENT) && (__FPU_PRESENT == 1U)
      #define __FPU_USED       1U
    #else
      #error "Compiler generates FPU instructions for a device without an FPU (check __FPU_PRESENT)"
      #define __FPU_USED       0U
    #endif
  #else
    #define __FPU_USED         0U
  #endif

  #if defined (__ARM_FEATURE_DSP) && (__ARM_FEATURE_DSP == 1U)
    #if defined (__DSP_PRESENT) && (__DSP_PRESENT == 1U)
      #define __DSP_USED       1U
    #else
      #error "Compiler generates DSP (SIMD) instructions for a devices without DSP extensions (check __DSP_PRESENT)"
      #define __DSP_USED         0U
    #endif
  #else
    #define __DSP_USED         0U
  #endif

#elif defined ( __TI_ARM__ )
  #if defined (__TI_VFP_SUPPORT__)
    #if defined (__FPU_PRESENT) && (__FPU_PRESENT == 1U)
      #define __FPU_USED       1U
    #else
      #error "Compiler generates FPU instructions for a device without an FPU (check __FPU_PRESENT)"
      #define __FPU_USED       0U
    #endif
  #else
    #define __FPU_USED         0U
  #endif

#elif defined ( __TASKING__ )
  #if defined (__FPU_VFP__)
    #if defined (__FPU_PRESENT) && (__FPU_PRESENT == 1U)
      #define __FPU_USED       1U
    #else
      #error "Compiler generates FPU instructions for a device without an FPU (check __FPU_PRESENT)"
      #define __FPU_USED       0U
    #endif
  #else
    #define __FPU_USED         0U
  #endif

#elif defined ( __CSMC__ )
  #if ( __CSMC__ & 0x400U)
    #if defined (__FPU_PRESENT) && (__FPU_PRESENT == 1U)
      #define __FPU_USED       1U
    #else
      #error "Compiler generates FPU instructions for a device without an FPU (check __FPU_PRESENT)"
      #define __FPU_USED       0U
    #endif
  #else
    #define __FPU_USED         0U
  #endif

#endif

#include "cmsis_compiler.h"               /* CMSIS compiler specific defines */
#if defined (__aarch64__)
  #include "armv8a_cp15.h"
#else
  #include "armv7a_cp15.h"
#endif

#ifdef __cplusplus
}
#endif

#endif /* __ARM_V8A_GENERIC */

#ifndef __CMSIS_GENERIC

#ifndef __ARM_V8A_DEPENDANT
#define __ARM_V8A_DEPENDANT

#ifdef __cplusplus
 extern "C" {
#endif

 /* check device defines and use defaults */
#if defined __CHECK_DEVICE_DEFINES
  #ifndef __FPU_PRESENT
    #define __FPU_PRESENT             0U
    #warning "__FPU_PRESENT not defined in device header file; using default!"
  #endif

  #ifndef __GIC_PRESENT
    #define __GIC_PRESENT             1U
    #warning "__GIC_PRESENT not defined in device header file; using default!"
  #endif

  #ifndef __TIM_PRESENT
    #define __TIM_PRESENT             1U
    #warning "__TIM_PRESENT not defined in device header file; using default!"
  #endif

  #ifndef __L2C_PRESENT
    #define __L2C_PRESENT             0U
    #warning "__L2C_PRESENT not defined in device header file; using default!"
  #endif

  #ifndef __L3C_PRESENT
    #define __L3C_PRESENT             0U
    #warning "__L3C_PRESENT not defined in device header file; using default!"
  #endif
#endif

/* IO definitions (access restrictions to peripheral registers) */
/**
    \defgroup CMSIS_glob_defs CMSIS Global Defines

    <strong>IO Type Qualifiers</strong> are used
    \li to specify the access to peripheral variables.
    \li for automatic generation of peripheral register debug information.
*/
#ifdef __cplusplus
  #define   __I     volatile             /*!< \brief Defines 'read only' permissions */
#else
  #define   __I     volatile const       /*!< \brief Defines 'read only' permissions */
#endif
#define     __O     volatile             /*!< \brief Defines 'write only' permissions */
#define     __IO    volatile             /*!< \brief Defines 'read / write' permissions */

/* following defines should be used for structure members */
#define     __IM     volatile const      /*!< \brief Defines 'read only' structure member permissions */
#define     __OM     volatile            /*!< \brief Defines 'write only' structure member permissions */
#define     __IOM    volatile            /*!< \brief Defines 'read / write' structure member permissions */
#define RESERVED(N, T) T RESERVED##N;    // placeholder struct members used for "reserved" areas

/** @} end of group ARMv8-A */



 /*******************************************************************************
  *                 Register Abstraction
   Core Register contain:
   - CPSR
   - CP15 Registers
   - L2C-310 Cache Controller
   - Generic Interrupt Controller Distributor
   - Generic Interrupt Controller Interface
  ******************************************************************************/

/* Core Register CPSR */
typedef union
{
  struct
  {
    uint32_t M:5;                        /*!< \brief bit:  0.. 4  Mode encoding, including RES1 bit 4 */
    RESERVED(0:1, uint32_t)              /*          bit:      5  Reserved */
    uint32_t F:1;                        /*!< \brief bit:      6  FIQ mask bit */
    uint32_t I:1;                        /*!< \brief bit:      7  IRQ mask bit */
    uint32_t A:1;                        /*!< \brief bit:      8  Asynchronous abort mask bit */
    uint32_t E:1;                        /*!< \brief bit:      9  Endianness execution state bit */
    RESERVED(1:6, uint32_t)              /*          bit: 10..15  Reserved */
    uint32_t GE:4;                       /*!< \brief bit: 16..19  Greater than or Equal flags */
    RESERVED(2:1, uint32_t)              /*          bit:     20  Reserved */
    uint32_t DIT:1;                      /*!< \brief bit:     21  Data Independent Timing */
    uint32_t PAN:1;                      /*!< \brief bit:     22  Privileged Access Never */
    uint32_t SSBS:1;                     /*!< \brief bit:     23  Speculative Store Bypass Safe */
    RESERVED(3:3, uint32_t)              /*          bit: 24..26  Reserved */
    uint32_t Q:1;                        /*!< \brief bit:     27  Saturation condition flag */
    uint32_t V:1;                        /*!< \brief bit:     28  Overflow condition code flag */
    uint32_t C:1;                        /*!< \brief bit:     29  Carry condition code flag */
    uint32_t Z:1;                        /*!< \brief bit:     30  Zero condition code flag */
    uint32_t N:1;                        /*!< \brief bit:     31  Negative condition code flag */
  } b;                                   /*!< \brief Structure used for bit  access */
  uint32_t w;                            /*!< \brief Type      used for word access */
} CPSR_Type;



/* CPSR Register Definitions */
#define CPSR_N_Pos                       31U                                    /*!< \brief CPSR: N Position */
#define CPSR_N_Msk                       (1UL << CPSR_N_Pos)                    /*!< \brief CPSR: N Mask */

#define CPSR_Z_Pos                       30U                                    /*!< \brief CPSR: Z Position */
#define CPSR_Z_Msk                       (1UL << CPSR_Z_Pos)                    /*!< \brief CPSR: Z Mask */

#define CPSR_C_Pos                       29U                                    /*!< \brief CPSR: C Position */
#define CPSR_C_Msk                       (1UL << CPSR_C_Pos)                    /*!< \brief CPSR: C Mask */

#define CPSR_V_Pos                       28U                                    /*!< \brief CPSR: V Position */
#define CPSR_V_Msk                       (1UL << CPSR_V_Pos)                    /*!< \brief CPSR: V Mask */

#define CPSR_Q_Pos                       27U                                    /*!< \brief CPSR: Q Position */
#define CPSR_Q_Msk                       (1UL << CPSR_Q_Pos)                    /*!< \brief CPSR: Q Mask */

#define CPSR_SSBS_Pos                    23U                                    /*!< \brief CPSR: SSBS Position */
#define CPSR_SSBS_Msk                    (0x1UL << CPSR_SSBS_Pos)               /*!< \brief CPSR: SSBS Mask */

#define CPSR_PAN_Pos                     22U                                    /*!< \brief CPSR: PAN Position */
#define CPSR_PAN_Msk                     (0x1UL << CPSR_PAN_Pos)                /*!< \brief CPSR: PAN Mask */

#define CPSR_DIT_Pos                     21U                                    /*!< \brief CPSR: DIT Position */
#define CPSR_DIT_Msk                     (0x1UL << CPSR_DIT_Pos)                /*!< \brief CPSR: DIT Mask */

#define CPSR_GE_Pos                      16U                                    /*!< \brief CPSR: GE Position */
#define CPSR_GE_Msk                      (0xFUL << CPSR_GE_Pos)                 /*!< \brief CPSR: GE Mask */

#define CPSR_E_Pos                       9U                                     /*!< \brief CPSR: E Position */
#define CPSR_E_Msk                       (1UL << CPSR_E_Pos)                    /*!< \brief CPSR: E Mask */

#define CPSR_A_Pos                       8U                                     /*!< \brief CPSR: A Position */
#define CPSR_A_Msk                       (1UL << CPSR_A_Pos)                    /*!< \brief CPSR: A Mask */

#define CPSR_I_Pos                       7U                                     /*!< \brief CPSR: I Position */
#define CPSR_I_Msk                       (1UL << CPSR_I_Pos)                    /*!< \brief CPSR: I Mask */

#define CPSR_F_Pos                       6U                                     /*!< \brief CPSR: F Position */
#define CPSR_F_Msk                       (1UL << CPSR_F_Pos)                    /*!< \brief CPSR: F Mask */

#define CPSR_M_Pos                       0U                                     /*!< \brief CPSR: M Position */
#define CPSR_M_Msk                       (0x1FUL << CPSR_M_Pos)                 /*!< \brief CPSR: M Mask */

#define CPSR_M_USR                       0x10U                                  /*!< \brief CPSR: M User mode (PL0) */
#define CPSR_M_FIQ                       0x11U                                  /*!< \brief CPSR: M Fast Interrupt mode (PL1) */
#define CPSR_M_IRQ                       0x12U                                  /*!< \brief CPSR: M Interrupt mode (PL1) */
#define CPSR_M_SVC                       0x13U                                  /*!< \brief CPSR: M Supervisor mode (PL1) */
#define CPSR_M_MON                       0x16U                                  /*!< \brief CPSR: M Monitor mode (PL1) */
#define CPSR_M_ABT                       0x17U                                  /*!< \brief CPSR: M Abort mode (PL1) */
#define CPSR_M_HYP                       0x1AU                                  /*!< \brief CPSR: M Hypervisor mode (PL2) */
#define CPSR_M_UND                       0x1BU                                  /*!< \brief CPSR: M Undefined mode (PL1) */
#define CPSR_M_SYS                       0x1FU                                  /*!< \brief CPSR: M System mode (PL1) */

/* Register SCTLR */
typedef union
{
  struct
  {
    uint64_t M:1;                        /*!< \brief bit:     0  MMU enable */
    uint64_t A:1;                        /*!< \brief bit:     1  Alignment check enable */
    uint64_t C:1;                        /*!< \brief bit:     2  Cache enable */
    uint64_t SA:1;                       /*!< \brief bit:     3  SP Alignment check enable */
    RESERVED(1:2, uint64_t)              //[5:4]
    uint64_t nAA:1;                      /*!< \brief bit:     6  Non-aligned access */
    RESERVED(2:4, uint64_t)              //[10:7]
    uint64_t EOS:1;                      /*!< \brief bit:    11  Exception Exit is Context Synchronizing */
    uint64_t I:1;                        /*!< \brief bit:    12  Instruction cache enable */
    uint64_t EnDB:1;                     //13
    RESERVED(3:2, uint64_t)              //[15:14]
    RESERVED(4:1, uint64_t)              //[16]
    RESERVED(5:1, uint64_t)              //[17]
    RESERVED(6:1, uint64_t)              //[18]
    uint64_t WXN:1;                      /*!< \brief bit:    19  Write permission implies XN */
    RESERVED(7:1, uint64_t)              //[20]
    uint64_t IESB:1;                     //21
    uint64_t EIS:1;                      //22
    RESERVED(8:1, uint64_t)              //[23]
    RESERVED(9:1, uint64_t)              //[24]
    uint64_t EE:1;                       /*!< \brief bit:    25  Exception Endianness */
    RESERVED(10:1, uint64_t)             //[26]
    uint64_t EnDA:1;                     //27
    RESERVED(11:2, uint64_t)             //[29:28]
    uint64_t EnIB:1;                     //30
    uint64_t EnIA:1;                     //31
    RESERVED(12:4, uint64_t)             //[35:32]
    uint64_t BT:1;                       //36
    uint64_t ITFSB:1;                    //37
    RESERVED(13:2, uint64_t)             //[39:38]
    uint64_t TCF:2;                      //[41:40]
    RESERVED(14:1, uint64_t)             //[42]
    uint64_t ATA:1;                      //43
    uint64_t DSSBS:1;                    //44
    RESERVED(15:19, uint64_t)            //[63:45]
  } b;                                   /*!< \brief Structure used for bit  access */
  uint64_t w;                            /*!< \brief Type      used for word access */
} SCTLR_Type;

#define SCTLR_TE_Pos                     30U                                    /*!< \brief SCTLR: TE Position */
#define SCTLR_TE_Msk                     (1UL << SCTLR_TE_Pos)                  /*!< \brief SCTLR: TE Mask */

#define SCTLR_AFE_Pos                    29U                                    /*!< \brief SCTLR: AFE Position */
#define SCTLR_AFE_Msk                    (1UL << SCTLR_AFE_Pos)                 /*!< \brief SCTLR: AFE Mask */

#define SCTLR_TRE_Pos                    28U                                    /*!< \brief SCTLR: TRE Position */
#define SCTLR_TRE_Msk                    (1UL << SCTLR_TRE_Pos)                 /*!< \brief SCTLR: TRE Mask */

#define SCTLR_EE_Pos                     25U                                    /*!< \brief SCTLR: EE Position */
#define SCTLR_EE_Msk                     (1UL << SCTLR_EE_Pos)                  /*!< \brief SCTLR: EE Mask */

#define SCTLR_UWXN_Pos                   20U                                    /*!< \brief SCTLR: UWXN Position */
#define SCTLR_UWXN_Msk                   (1UL << SCTLR_UWXN_Pos)                /*!< \brief SCTLR: UWXN Mask */

#define SCTLR_WXN_Pos                    19U                                    /*!< \brief SCTLR: WXN Position */
#define SCTLR_WXN_Msk                    (1UL << SCTLR_WXN_Pos)                 /*!< \brief SCTLR: WXN Mask */

#define SCTLR_nTWE_Pos                   18U                                    /*!< \brief SCTLR: nTWE Position */
#define SCTLR_nTWE_Msk                   (1UL << SCTLR_nTWE_Pos)                /*!< \brief SCTLR: nTWE Mask */

#define SCTLR_nTWI_Pos                   16U                                    /*!< \brief SCTLR: nTWI Position */
#define SCTLR_nTWI_Msk                   (1UL << SCTLR_nTWI_Pos)                /*!< \brief SCTLR: nTWI Mask */

#define SCTLR_V_Pos                      13U                                    /*!< \brief SCTLR: V Position */
#define SCTLR_V_Msk                      (1UL << SCTLR_V_Pos)                   /*!< \brief SCTLR: V Mask */

#define SCTLR_I_Pos                      12U                                    /*!< \brief SCTLR: I Position */
#define SCTLR_I_Msk                      (1UL << SCTLR_I_Pos)                   /*!< \brief SCTLR: I Mask */

#define SCTLR_SED_Pos                    8U                                     /*!< \brief SCTLR: SED Position */
#define SCTLR_SED_Msk                    (1UL << SCTLR_SED_Pos)                 /*!< \brief SCTLR: SED Mask */

#define SCTLR_ITD_Pos                    7U                                     /*!< \brief SCTLR: ITD Position */
#define SCTLR_ITD_Msk                    (1UL << SCTLR_ITD_Pos)                 /*!< \brief SCTLR: ITD Mask */

#define SCTLR_THEE_Pos                   6U                                     /*!< \brief SCTLR: THEE Position */
#define SCTLR_THEE_Msk                   (1UL << SCTLR_THEE_Pos)                /*!< \brief SCTLR: THEE Mask */

#define SCTLR_CP15BEN_Pos                5U                                     /*!< \brief SCTLR: CP15BEN Position */
#define SCTLR_CP15BEN_Msk                (1UL << SCTLR_CP15BEN_Pos)             /*!< \brief SCTLR: CP15BEN Mask */

#define SCTLR_C_Pos                      2U                                     /*!< \brief SCTLR: C Position */
#define SCTLR_C_Msk                      (1UL << SCTLR_C_Pos)                   /*!< \brief SCTLR: C Mask */

#define SCTLR_A_Pos                      1U                                     /*!< \brief SCTLR: A Position */
#define SCTLR_A_Msk                      (1UL << SCTLR_A_Pos)                   /*!< \brief SCTLR: A Mask */

#define SCTLR_M_Pos                      0U                                     /*!< \brief SCTLR: M Position */
#define SCTLR_M_Msk                      (1UL << SCTLR_M_Pos)                   /*!< \brief SCTLR: M Mask */


/* Register TCR_EL3 */
typedef union
{
  struct
  {
    uint64_t T0SZ:6;                     //[5:0]
    RESERVED(1:2, uint64_t)              //[7:6]
    uint64_t IRGN0:2;                    //[9:8]
    uint64_t ORGN0:2;                    //[11:10]
    uint64_t SH0:2;                      //[13:12]
    uint64_t TG0:2;                      //[15:14]
    uint64_t PS:3;                       //[18:16]
    RESERVED(2:1, uint64_t)              //[19]
    uint64_t TBI:1;                      //[20]
    uint64_t HA:1;                       //[21]
    uint64_t HD:1;                       //[22]
    RESERVED(3:1, uint64_t)              //[23]
    uint64_t HPD:1;                      //[24]
    uint64_t HWU59:1;                    //[25]
    uint64_t HWU60:1;                    //[26]
    uint64_t HWU61:1;                    //[27]
    uint64_t HWU62:1;                    //[28]
    uint64_t TBID:1;                     //[29]
    uint64_t TCMA:1;                     //[30]
    RESERVED(4:1, uint64_t)              //[31]
    RESERVED(5:32, uint64_t)             //[63:32]
  } b;
  uint64_t w;                            /*!< \brief Type      used for word access */
} TCR_EL3_Type;


/* Register MPIDR_EL1 */
typedef union
{
  struct
  {
    uint64_t Aff0:8;
    uint64_t Aff1:8;
    uint64_t Aff2:8;
    uint64_t MT:1;
    RESERVED(0:5, uint64_t)
    uint64_t U:1;
    RESERVED(1:1, uint64_t)
    uint64_t Aff3:8;
    RESERVED(2:24, uint64_t)
  } b;                                   /*!< \brief Structure used for bit  access */
  uint64_t w;                            /*!< \brief Type      used for word access */
} MPIDR_EL1_Type;

#define MPIDR_AFFLVL_MASK (0xffULL)
#define MPIDR_AFF0_SHIFT     (0ULL)
#define MPIDR_AFF1_SHIFT     (8ULL)
#define MPIDR_AFF2_SHIFT    (16ULL)
#define MPIDR_AFF3_SHIFT    (32ULL)
#define MPIDR_MT_MASK      (0x1ULL)
#define MPIDR_MT_SHIFT	    (24ULL)

#define MPIDR_SUPPORT_MT(mpidr) (((mpidr) >> MPIDR_MT_SHIFT) & MPIDR_MT_MASK)


#define MPIDR_TO_AFF_LEVEL(mpidr, aff_level) (((mpidr) >> MPIDR_AFF##aff_level##_SHIFT) & MPIDR_AFFLVL_MASK)

#define MPIDR_AFFINITY_MASK                   \
  ((MPIDR_AFFLVL_MASK << MPIDR_AFF3_SHIFT)  | \
   (MPIDR_AFFLVL_MASK << MPIDR_AFF2_SHIFT)  | \
   (MPIDR_AFFLVL_MASK << MPIDR_AFF1_SHIFT)  | \
   (MPIDR_AFFLVL_MASK << MPIDR_AFF0_SHIFT))



 /*******************************************************************************
  *                Hardware Abstraction Layer
   Core Function Interface contains:
   - L1 Cache Functions
   - L2C-310 Cache Controller Functions 
   - PL1 Timer Functions
   - GIC Functions
   - MMU Functions
  ******************************************************************************/
 
/* ##########################  L1 Cache functions  ################################# */

#if defined (__aarch64__)
/** \brief Enable Caches by setting I and C bits in SCTLR register.
*/
__STATIC_FORCEINLINE void L1C_EnableCaches(void) {
  __set_SCTLR_EL3( __get_SCTLR_EL3() | SCTLR_I_Msk | SCTLR_C_Msk);
  __ISB();
}

/** \brief Disable Caches by clearing I and C bits in SCTLR register.
*/
__STATIC_FORCEINLINE void L1C_DisableCaches(void) {
  __set_SCTLR_EL3( __get_SCTLR_EL3() & (~SCTLR_I_Msk) & (~SCTLR_C_Msk));
  __ISB();
}
#endif

/** \brief  Enable Branch Prediction by setting Z bit in SCTLR register.
*/
__STATIC_FORCEINLINE void L1C_EnableBTAC(void) {

}

/** \brief  Disable Branch Prediction by clearing Z bit in SCTLR register.
*/
__STATIC_FORCEINLINE void L1C_DisableBTAC(void) {

}

/** \brief  Invalidate entire branch predictor array
*/
__STATIC_FORCEINLINE void L1C_InvalidateBTAC(void) {

}

#if defined (__aarch64__)
/** \brief  Invalidate the whole instruction cache
*/
__STATIC_FORCEINLINE void L1C_InvalidateICacheAll(void) {

}

/** \brief  Invalidate the whole data cache.
*/
__STATIC_FORCEINLINE void L1C_InvalidateDCacheAll(void) {

}
#else
#include "l1_cache.h"
#endif


/* ##########################  L2 Cache functions  ################################# */
#if (__L2C_PRESENT == 1U) || defined(DOXYGEN)

/** \brief Enable Level 2 Cache
*/
__STATIC_INLINE void L2C_Enable(void)
{

}
#endif

/* ##########################  L3 Cache functions  ################################# */
#if (__L3C_PRESENT == 1U) || defined(DOXYGEN)

#endif

/* ##########################  GIC functions  ###################################### */
#if (defined(__GIC_PRESENT) && (__GIC_PRESENT == 1U)) || \
    defined(DOXYGEN)
  #include "gicv2.h"
#endif

/* ##########################  Generic Timer functions  ############################ */
#if (__TIM_PRESENT == 1U) || defined(DOXYGEN)

#endif

/* ##########################  MMU functions  ###################################### */

/** \brief  Enable MMU
*/
__STATIC_INLINE void MMU_Enable(void)
{
#if defined (__aarch64__)
  __set_SCTLR_EL3( __get_SCTLR_EL3() | SCTLR_M_Msk);
#else
  __set_SCTLR( __get_SCTLR() | SCTLR_M_Msk);
#endif
  __ISB();
}

/** \brief  Disable MMU
*/
__STATIC_INLINE void MMU_Disable(void)
{
#if defined (__aarch64__)
  __set_SCTLR_EL3( __get_SCTLR_EL3() & (~SCTLR_M_Msk));
#else
  __set_SCTLR( __get_SCTLR() & (~SCTLR_M_Msk));
#endif
  __ISB();
}

/** \brief  Invalidate entire unified TLB
*/

__STATIC_INLINE void MMU_InvalidateTLB(void)
{
#if defined (__aarch64__)
  __DSB();
  __ASM volatile("tlbi vmalle1is");
  __DSB();
  __ISB();
#else
  __set_TLBIALL(0);
  __DSB();
  __ISB();
#endif
}



/** \brief  Enable Floating Point Unit */
__STATIC_INLINE void __FPU_Enable(void)
{
#if defined (__aarch64__)
  uint32_t temp=0;
  __ASM volatile
  (
    // In AArch64, you do not need to enable access to the NEON and FP registers.
    // However, access to  the NEON and FP registers can still be trapped.

    // Disable trapping of   accessing in EL3 and EL2.
    "        MSR    CPTR_EL3, XZR    \n"
    "        MSR    CPTR_EL2, XZR    \n"

    // Disable access trapping in EL1 and EL0.
    "        MOV    %0, #(0x3 << 20) \n"

    // FPEN disables trapping to EL1.
    "        MSR    CPACR_EL1, %0    \n"

    //Ensure that subsequent instructions occur in the context of VFP/NEON access permitted
    "        ISB                       "

    : : "r"(temp): "cc"
  );
#else
  // Permit access to VFP/NEON, registers by modifying CPACR
  const uint32_t cpacr = __get_CPACR();
  __set_CPACR(cpacr | 0x00F00000u);
  __ISB();

  // Enable VFP/NEON
  const uint32_t fpexc = __get_FPEXC();
  __set_FPEXC(fpexc | 0x40000000u);

  __ASM volatile(
    // Initialise VFP/NEON registers to 0
    "        MOV     R2,#0             \n"

    // Initialise D16 registers to 0
    "        VMOV    D0, R2,R2         \n"
    "        VMOV    D1, R2,R2         \n"
    "        VMOV    D2, R2,R2         \n"
    "        VMOV    D3, R2,R2         \n"
    "        VMOV    D4, R2,R2         \n"
    "        VMOV    D5, R2,R2         \n"
    "        VMOV    D6, R2,R2         \n"
    "        VMOV    D7, R2,R2         \n"
    "        VMOV    D8, R2,R2         \n"
    "        VMOV    D9, R2,R2         \n"
    "        VMOV    D10,R2,R2         \n"
    "        VMOV    D11,R2,R2         \n"
    "        VMOV    D12,R2,R2         \n"
    "        VMOV    D13,R2,R2         \n"
    "        VMOV    D14,R2,R2         \n"
    "        VMOV    D15,R2,R2         \n"

#if (defined(__ARM_NEON) && (__ARM_NEON == 1))
    // Initialise D32 registers to 0
    "        VMOV    D16,R2,R2         \n"
    "        VMOV    D17,R2,R2         \n"
    "        VMOV    D18,R2,R2         \n"
    "        VMOV    D19,R2,R2         \n"
    "        VMOV    D20,R2,R2         \n"
    "        VMOV    D21,R2,R2         \n"
    "        VMOV    D22,R2,R2         \n"
    "        VMOV    D23,R2,R2         \n"
    "        VMOV    D24,R2,R2         \n"
    "        VMOV    D25,R2,R2         \n"
    "        VMOV    D26,R2,R2         \n"
    "        VMOV    D27,R2,R2         \n"
    "        VMOV    D28,R2,R2         \n"
    "        VMOV    D29,R2,R2         \n"
    "        VMOV    D30,R2,R2         \n"
    "        VMOV    D31,R2,R2         \n"
#endif
    : : : "cc", "r2"
  );

  // Initialise FPSCR to a known state
  const uint32_t fpscr = __get_FPSCR();
  __set_FPSCR(fpscr & 0x00086060ul);
#endif
}

#ifdef __cplusplus
}
#endif

#endif /* __ARM_V8A_DEPENDANT */

#endif /* __CMSIS_GENERIC */
