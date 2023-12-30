/*
 * Copyright (c) 2015-2020, ARM Limited and Contributors. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <assert.h>

#include <arch.h>
#include <arch_helpers.h>
#include <common/bl_common.h>
#include <common/debug.h>
#include <lib/utils.h>
#include <plat/common/platform.h>
#include <platform_def.h>
#include "spider_private.h"
#include "plat_spider_gic.h"

//void fw_print(const char * msg);
void console_spider_core_putc(uint32_t c, uint64_t uart_base_add);
#define UARTBASE        (0xD000307000)
//// Using >>2 to get the uint32_t* index
//#define OFFSET_THR      (0x00>>2)    // Transmit Holding Register
//#define OFFSET_FCR      (0x08>>2)    // FIFO Control Register
//#define OFFSET_LSR      (0x14>>2)    // Line Status Register
//void console_spider_core_putc(uint32_t c, uint64_t uart_base_add)
//{
//    volatile uint32_t *p_uart = (volatile uint32_t *)(uart_base_add);
//    while(p_uart[OFFSET_FCR] == 0xc7){}
//    p_uart[OFFSET_THR] = c;
//}

//void fw_print(const char * msg)
//{
//    while (*msg)
//    {
//        console_spider_core_putc(*msg++,UARTBASE);
//    }
//}

/*
 * Placeholder variables for copying the arguments that have been passed to
 * BL31 from BL2.
 */
static entry_point_info_t bl32_image_ep_info;
static entry_point_info_t bl33_image_ep_info;

/* get SPSR for BL33 entry */
static uint32_t get_spsr_for_bl33_entry(void)
{
	unsigned long mode = MODE_EL1;
	uint32_t spsr;
#ifdef EL2_IS_SUPPORTED
	unsigned long el_status;

	/* figure out what mode we enter the non-secure world */
	el_status = read_id_aa64pfr0_el1() >> ID_AA64PFR0_EL2_SHIFT;
	el_status &= ID_AA64PFR0_ELX_MASK;

	mode = (el_status) ? MODE_EL2 : MODE_EL1;
#endif
	spsr = SPSR_64(mode, MODE_SP_ELX, DISABLE_ALL_EXCEPTIONS);
	return spsr;
}

/*******************************************************************************
 * Return a pointer to the 'entry_point_info' structure of the next image for
 * the security state specified. BL33 corresponds to the non-secure image type
 * while BL32 corresponds to the secure image type. A NULL pointer is returned
 * if the image does not exist.
 ******************************************************************************/
struct entry_point_info *bl31_plat_get_next_image_ep_info(uint32_t type)
{
	if (type == NON_SECURE)
		return &bl33_image_ep_info;
	if (type == SECURE)
		return &bl32_image_ep_info;
    return NULL;
}
void fw_print(const char *fmt, ...);
void bl31_early_platform_setup2(u_register_t arg0, u_register_t arg1,
		u_register_t arg2, u_register_t arg3)
{
  	/* Initialize the console to provide early debug support */

    fw_print("Entered on bl31_early_platform_setup2\n");
	/*
	 * tell BL3-1 where the non-secure software image is located
	 * and the entry state information.
	 */
	bl33_image_ep_info.pc = SPIDER_NS_IMAGE_OFFSET;
	bl33_image_ep_info.spsr = get_spsr_for_bl33_entry();
	SET_SECURITY_STATE(bl33_image_ep_info.h.attr, NON_SECURE);
}

void bl31_platform_setup(void)
{
	plat_gic_driver_init();
	plat_gic_init();
}

void bl31_plat_runtime_setup(void)
{

}

#define MAP_BL31_TOTAL		MAP_REGION_FLAT(			\
					BL31_BASE,			\
					BL31_END - BL31_BASE,		\
					MT_MEMORY | MT_RW | EL3_PAS)
#define MAP_BL31_RO		MAP_REGION_FLAT(			\
					BL_CODE_BASE,			\
					BL_CODE_END - BL_CODE_BASE,	\
					MT_CODE | EL3_PAS),		\
				MAP_REGION_FLAT(			\
					BL_RO_DATA_BASE,		\
					BL_RO_DATA_END			\
						- BL_RO_DATA_BASE,	\
					MT_RO_DATA | EL3_PAS)

void __init bl31_plat_arch_setup(void)
{
//	spider_configure_mmu_el3(
//        0,             4*1024*1024*1024ULL,
//        256*1024*1024, 256*1024*1024 + 0x6000,
//        0xC004000000, 128*1024,
//        0xC000000000, 2*1024*1024);
	const mmap_region_t bl_regions[] = {
		MAP_BL31_TOTAL,
		MAP_BL31_RO,
		{0}
	};

	setup_page_tables(bl_regions, plat_spider_get_mmap());

	enable_mmu_el3(0);

}
