/*
 * Copyright (c) 2025 HiSilicon (Shanghai) Technologies Co., Ltd.
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * as published by the Free Software Foundation; either version 2
 * of the License, or (at your option) any later version.
 * 
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 * 
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, see
 * <https://www.gnu.org/licenses/>.
 */

#ifndef __PLAT_DEF_H__
#define __PLAT_DEF_H__

/* Special value used to verify platform parameters from BL2 to BL3-1 */
#define VENDOR_BL31_PLAT_PARAM_VAL	0x0f1e2d3c4b5a6978ULL

/*******************************************************************************
 * Platform memory map related constants
 ******************************************************************************/
#define DEVICE_BASE             0x00000000
#define DEVICE_SIZE             0x40000000

#define DRAM_NS_BASE            0x40000000
#define DRAM_NS_SIZE            0x40000000

#define TEE_SEC_MEM_BASE	0x90000000
#define TEE_SEC_MEM_SIZE	0x10000000

#define FCM_CLUSTER_REG_BASE    0x11020000
#define	CPU_CTRL_RANGE			0x10
#define	CPU_CTRL2			    0x4248
#define	CPU_CTRL4			    0x4250
#define	MISC_REG_CPU_CTRL2	    (FCM_CLUSTER_REG_BASE + CPU_CTRL2)
#define	MISC_REG_CPU_CTRL4		(FCM_CLUSTER_REG_BASE + CPU_CTRL4)
#define	MISC_REG_ENABLE_CPU0	MISC_REG_CPU_CTRL2
#define CPU_HW_STATE_MACHINE	(1 << 6)
#define	CPU_PSTATE_MASK			(CPU_HW_STATE_MACHINE - 1)
/*******************************************************************************
 * UART related constants
 ******************************************************************************/
#define VENDOR_UART0_BASE		(0x11040000)
#define VENDOR_BAUDRATE		(115200)
#define VENDOR_UART_CLOCK		(24000000)

/*******************************************************************************
 * System counter frequency related constants
 ******************************************************************************/
#define SYS_COUNTER_FREQ_IN_TICKS	25000000
#define SYS_COUNTER_FREQ_IN_MHZ		25

/* Base MTK_platform compatible GIC memory map */
#define VENDOR_GICD_BASE		(0x12400000) /*  */
#define VENDOR_GICR_BASE		(0x12440000) /*  */

/* VENDOR no secure IRQS */
#define VENDOR_IRQ_RESERVED	(156 + 32)
/*
 * Define a list of Group 1 Secure and Group 0 interrupts as per GICv3
 * terminology. On a GICv2 system or mode, the lists will be merged and treated
 * as Group 0 interrupts.
 */
#define VENDOR_IRQ_SEC_PHY_TIMER           29
#define VENDOR_IRQ_NS_PHY_TIMER		30

#define VENDOR_IRQ_SEC_SGI_0               8
#define VENDOR_IRQ_SEC_SGI_1               9
#define VENDOR_IRQ_SEC_SGI_2               10
#define VENDOR_IRQ_SEC_SGI_3               11
#define VENDOR_IRQ_SEC_SGI_4               12
#define VENDOR_IRQ_SEC_SGI_5               13
#define VENDOR_IRQ_SEC_SGI_6               14
#define VENDOR_IRQ_SEC_SGI_7               15

/* Priority levels for ARM platforms */
#define PLAT_RAS_PRI                    0x10
#define PLAT_SDEI_CRITICAL_PRI          0x60
#define PLAT_SDEI_NORMAL_PRI            0x70

#define MISC_REG_BASE	        0x11024000
#define MISC_CTRL0              (MISC_REG_BASE + 0x0)

#define REG_PERI_CPU_RVBARADDR		0x11024004

/* cci registers */
#define CLUSTER0_CPU_CTRL		0x1102411C
#define CLUSTER1_CPU_CTRL		0x11024120

#define SYS_CTRL_BASE	0x11020000
#define REG_SC_SYSRES	0x0004
#define REG_SYSSTAT	0x008c

#define CPU_CLST0_CORE0_SET		0x11012048
#define CPU_CLST0_CORE1_SET		0x1101204c
#define CPU_CLST0_CORE2_SET		0x11012050
#define CPU_CLST0_CORE3_SET		0x11012054

/* Slave system security attribute control register */
#define MISC_REG_SEC_BASE    0x11020000
#define SEC_CTRL0            0x6000
#define SEC_CTRL1            0x6004
#define SEC_CTRL2            0x6008
#define SEC_CTRL3            0x600c
#define SEC_BOOTRAM_CTRL     0x6080
/* SEC_CTRL0 register */
#define SEC_TIMER01_SLV_SEC_ACC_DISABLE  (0x1 << 0)
#define SEC_TIMER01_SLV_SEC_ACC_CTRL     (0x1 << 1)
#define SEC_TIMER23_SLV_SEC_ACC_DISABLE  (0x1 << 4)
#define SEC_TIMER23_SLV_SEC_ACC_CTRL     (0x1 << 5)
#define SEC_IPC_SLV_SEC_ACC_DISABLE      (0x1 << 8)
#define SEC_IPC_SLV_SEC_ACC_CTRL         (0x1 << 9)
#define SVB_PWM_SLV_SEC_ACC_DISABLE      (0x1 << 12)
#define SVB_PWM_SLV_SEC_ACC_CTRL         (0x1 << 13)
#define HPM_CTRL_SLV_SEC_ACC_DISABLE     (0x1 << 16)
#define HPM_CTRL_SLV_SEC_ACC_CTRL        (0x1 << 17)
#define EDMA_SLV_SEC_ACC_DISABLE         (0x1 << 24)
#define EDMA_SLV_SEC_ACC_CTRL            (0x1 << 25)
#define VEDU_SLV_SEC_ACC_DISABLE         (0x1 << 28)
#define VEDU_SLV_SEC_ACC_CTRL            (0x1 << 29)

/* SEC_CTRL1 register */
#define VICAP_SLV_SEC_ACC_DISABLE       (0x1 << 0)
#define VICAP_SLV_SEC_ACC_CTRL          (0x1 << 1)
#define VIPROC_PRE_SLV_SEC_ACC_DISABLE  (0x1 << 4)
#define VIPROC_PRE_SLV_SEC_ACC_CTRL     (0x1 << 5)
#define VIPROC_POST_SLV_SEC_ACC_DISABLE (0x1 << 8)
#define VIPROC_POST_SLV_SEC_ACC_CTRL    (0x1 << 9)
#define VDP_SLV_SEC_ACC_DISABLE         (0x1 << 12)
#define VDP_SLV_SEC_ACC_CTRL            (0x1 << 13)
#define DSP0_SLV_SEC_AR_MODE            (0x1 << 20)
#define DSP0_SLV_SEC_AW_MODE            (0x1 << 21)
#define DSP1_SLV_SEC_AR_MODE            (0x1 << 24)
#define DSP1_SLV_SEC_AW_MODE            (0x1 << 25)
#define IVE_SLV_SEC_ACC_DISABLE         (0x1 << 28)
#define IVE_SLV_SEC_ACC_CTRL            (0x1 << 29)

/* SEC_CTRL2 register */
#define DPU_SLV_SEC_ACC_DISABLE         (0x1 << 0)
#define DPU_SLV_SEC_ACC_CTRL            (0x1 << 1)
#define JPGE_SLV_SEC_ACC_DISABLE        (0x1 << 4)
#define JPGE_SLV_SEC_ACC_CTRL           (0x1 << 5)
#define JPGD_SLV_SEC_ACC_DISABLE        (0x1 << 8)
#define JPGD_SLV_SEC_ACC_CTRL           (0x1 << 9)
#define VGS0_SLV_SEC_ACC_DISABLE        (0x1 << 12)
#define VGS0_SLV_SEC_ACC_CTRL           (0x1 << 13)
#define VGS1_SLV_SEC_ACC_DISABLE        (0x1 << 16)
#define VGS1_SLV_SEC_ACC_CTRL           (0x1 << 17)
#define GDC_SLV_SEC_ACC_DISABLE         (0x1 << 24)
#define GDC_SLV_SEC_ACC_CTRL            (0x1 << 25)
#define VDH_SLV_SEC_ACC_DISABLE         (0x1 << 28)
#define VDH_SLV_SEC_ACC_CTRL            (0x1 << 29)

/* SEC_CTRL3 register */
#define VPSS_SLV_SEC_ACC_DISABLE        (0x1 << 0)
#define VPSS_SLV_SEC_ACC_CTRL           (0x1 << 1)
#define AVSP_SLV_SEC_ACC_DISABLE        (0x1 << 4)
#define AVSP_SLV_SEC_ACC_CTRL           (0x1 << 5)
#define ANR_SLV_SEC_ACC_DISABLE         (0x1 << 8)
#define ANR_SLV_SEC_ACC_CTRL            (0x1 << 9)
#define DDRC_SLV_SEC_ACC_DISABLE        (0x1 << 11)
#define DDRC_SLV_SEC_ACC_CTRL           (0x1 << 12)

#define BOOTRAM_RAM_SEL                 (0x1 << 0)
#endif /* __PLAT_DEF_H__ */
