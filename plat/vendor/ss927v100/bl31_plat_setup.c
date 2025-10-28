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

#include <assert.h>
#include <common/bl_common.h>
#include <plat/common/common_def.h>
#include <drivers/console.h>
#include <common/debug.h>
#include <drivers/generic_delay_timer.h>
#include <lib/mmio.h>
#include <drivers/arm/pl011.h>
#include <plat_private.h>
#include <plat/common/platform.h>


struct bl31_params {
	param_header_t h;
	image_info_t *bl31_image_info;
	entry_point_info_t *bl32_ep_info;
	image_info_t *bl32_image_info;
	entry_point_info_t *bl33_ep_info;
	image_info_t *bl33_image_info;
};

static entry_point_info_t bl33_image_ep_info, bl32_image_ep_info;

/*******************************************************************************
 * Return a pointer to the 'entry_point_info' structure of the next image for
 * security state specified. BL33 corresponds to the non-secure image type
 * while BL32 corresponds to the secure image type.
 ******************************************************************************/
#if DISABLE_TEE == 1
entry_point_info_t *bl31_plat_get_next_image_ep_info(uint32_t type)
{
	return &bl33_image_ep_info;
}
#else
entry_point_info_t *bl31_plat_get_next_image_ep_info(uint32_t type)
{
	if (type == NON_SECURE)
		return &bl33_image_ep_info;

	if (type == SECURE)
		return &bl32_image_ep_info;

	return NULL;
}
#endif

#define readl(addr) (*(volatile unsigned int *)(long)(addr))
#define writel(val, addr) (*(volatile unsigned *) (long)(addr)) = (val)

/* Set System security attribute control register 0 */
static void set_sec_ctrl0_reg(void)
{
	unsigned int val;
	val = readl(MISC_REG_SEC_BASE + SEC_CTRL0);
	val |= SEC_TIMER01_SLV_SEC_ACC_DISABLE;
	val &= ~SEC_TIMER01_SLV_SEC_ACC_CTRL;
	val |= SEC_TIMER23_SLV_SEC_ACC_DISABLE;
	val &= ~SEC_TIMER23_SLV_SEC_ACC_CTRL;
	val |= SEC_IPC_SLV_SEC_ACC_DISABLE;
	val &= ~SEC_IPC_SLV_SEC_ACC_CTRL;
	val |= SVB_PWM_SLV_SEC_ACC_DISABLE;
	val &= ~SVB_PWM_SLV_SEC_ACC_CTRL;
	val |= HPM_CTRL_SLV_SEC_ACC_DISABLE;
	val &= ~HPM_CTRL_SLV_SEC_ACC_CTRL;
	val |= EDMA_SLV_SEC_ACC_DISABLE;
	val &= ~EDMA_SLV_SEC_ACC_CTRL;
	val |= VEDU_SLV_SEC_ACC_DISABLE;
	val &= ~VEDU_SLV_SEC_ACC_CTRL;
	writel(val, MISC_REG_SEC_BASE + SEC_CTRL0);
}

/* Set System security attribute control register 1 */
static void set_sec_ctrl1_reg(void)
{
	unsigned int val;
	val = readl(MISC_REG_SEC_BASE + SEC_CTRL1);
	val |= VICAP_SLV_SEC_ACC_DISABLE;
	val &= ~VICAP_SLV_SEC_ACC_CTRL;
	val |= VIPROC_PRE_SLV_SEC_ACC_DISABLE;
	val &= ~VIPROC_PRE_SLV_SEC_ACC_CTRL;
	val |= VIPROC_POST_SLV_SEC_ACC_DISABLE;
	val &= ~VIPROC_POST_SLV_SEC_ACC_CTRL;
	val |= VDP_SLV_SEC_ACC_DISABLE;
	val &= ~VDP_SLV_SEC_ACC_CTRL;
	val |= DSP0_SLV_SEC_AR_MODE;
	val |= DSP0_SLV_SEC_AW_MODE;
	val |= DSP1_SLV_SEC_AR_MODE;
	val |= DSP1_SLV_SEC_AW_MODE;
	val |= IVE_SLV_SEC_ACC_DISABLE;
	val &= ~IVE_SLV_SEC_ACC_CTRL;
	writel(val, MISC_REG_SEC_BASE + SEC_CTRL1);
}

/* Set System security attribute control register 2 */
static void set_sec_ctrl2_reg(void)
{
	unsigned int val;
	val = readl(MISC_REG_SEC_BASE + SEC_CTRL2);
	val |= DPU_SLV_SEC_ACC_DISABLE;
	val &= ~DPU_SLV_SEC_ACC_CTRL;
	val |= JPGE_SLV_SEC_ACC_DISABLE;
	val &= ~JPGE_SLV_SEC_ACC_CTRL;
	val |= JPGD_SLV_SEC_ACC_DISABLE;
	val &= ~JPGD_SLV_SEC_ACC_CTRL;
	val |= VGS0_SLV_SEC_ACC_DISABLE;
	val &= ~VGS0_SLV_SEC_ACC_CTRL;
	val |= VGS1_SLV_SEC_ACC_DISABLE;
	val &= ~VGS1_SLV_SEC_ACC_CTRL;
	val |= GDC_SLV_SEC_ACC_DISABLE;
	val &= ~GDC_SLV_SEC_ACC_CTRL;
	val |= VDH_SLV_SEC_ACC_DISABLE;
	val &= ~VDH_SLV_SEC_ACC_CTRL;
	writel(val, MISC_REG_SEC_BASE + SEC_CTRL2);
}

/* Set System security attribute control register 3 */
static void set_sec_ctrl3_reg(void)
{
	unsigned int val;
	val = readl(MISC_REG_SEC_BASE + SEC_CTRL3);
	val |= VPSS_SLV_SEC_ACC_DISABLE;
	val &= ~VPSS_SLV_SEC_ACC_CTRL;
	val |= AVSP_SLV_SEC_ACC_DISABLE;
	val &= ~AVSP_SLV_SEC_ACC_CTRL;
	val |= ANR_SLV_SEC_ACC_DISABLE;
	val &= ~ANR_SLV_SEC_ACC_CTRL;
	val |= DDRC_SLV_SEC_ACC_DISABLE;
	val &= ~DDRC_SLV_SEC_ACC_CTRL;
	writel(val, MISC_REG_SEC_BASE + SEC_CTRL3);
}

static void confiure_system_security_control_reg(void)
{
	set_sec_ctrl0_reg();
	set_sec_ctrl1_reg();
	set_sec_ctrl2_reg();
	set_sec_ctrl3_reg();
}

/*******************************************************************************
 * Perform any BL31 specific platform actions. Populate the BL33 and BL32 image
 * info.
 ******************************************************************************/
void bl31_early_platform_setup2(u_register_t arg0, u_register_t arg1,
				u_register_t arg2, u_register_t arg3)
{
	struct bl31_params *from_bl2 = (struct bl31_params *)arg0;
	static console_pl011_t console;
	/*
	 * Configure the UART port to be used as the console
	 */
	(void)console_pl011_register(PLAT_VENDOR_UART_BASE,
				     PLAT_VENDOR_UART_CLOCK,
				     PLAT_VENDOR_UART_BAUDRATE, &console);
	/* Initialise crash console */
	plat_crash_console_init();
	/*
	 * Copy BL3-3, BL3-2 entry point information.
	 * They are stored in Secure RAM, in BL2's address space.
	 */
	bl33_image_ep_info = *from_bl2->bl33_ep_info;
	bl32_image_ep_info = *from_bl2->bl32_ep_info;
	confiure_system_security_control_reg();
	SET_SECURITY_STATE(bl33_image_ep_info.h.attr, NON_SECURE);
}

/*******************************************************************************
 * Initialize the gic, configure the SCR.
 ******************************************************************************/
#if DISABLE_TEE == 1
void bl31_platform_setup(void)
{
	plat_pmc_init();
	plat_gic_driver_init();
	plat_gic_init();
	plat_delay_timer_init();
}
#else
void bl31_platform_setup(void)
{
	plat_delay_timer_init();
	/* Initialize the gic cpu and distributor interfaces */
	plat_gic_driver_init();
	plat_gic_init();
	plat_pmc_init();
}
#endif

/*******************************************************************************
 * Perform the very early platform specific architectural setup here. At the
 * moment this only intializes the mmu in a quick and dirty way.
 ******************************************************************************/
void bl31_plat_arch_setup(void)
{
	configure_mmu_el3(BL_CODE_BASE,
			  (BL_COHERENT_RAM_END - BL_CODE_BASE),
			  BL_CODE_BASE,
			  BL_CODE_END,
			  BL_COHERENT_RAM_BASE,
			  BL_COHERENT_RAM_END);
}

