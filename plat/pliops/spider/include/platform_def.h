/*
 * Copyright (c) 2015-2022, ARM Limited and Contributors. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef PLATFORM_DEF_H
#define PLATFORM_DEF_H

#include <arch.h>
#include <common/tbbr/tbbr_img_def.h>
#include <lib/utils_def.h>
#include <plat/common/common_def.h>

/* Special value used to verify platform parameters from BL2 to BL3-1 */
#define SPIDER_BL31_PLAT_PARAM_VAL	0x0f1e2d3c4b5a6978ULL

#define PLATFORM_STACK_SIZE 0x1000

#if ARM_ARCH_MAJOR == 7
#define PLATFORM_MAX_CPUS_PER_CLUSTER	U(4)
#define PLATFORM_CLUSTER_COUNT		U(1)
#define PLATFORM_CLUSTER0_CORE_COUNT	PLATFORM_MAX_CPUS_PER_CLUSTER
#define PLATFORM_CLUSTER1_CORE_COUNT	U(0)
#else
#define PLATFORM_MAX_CPUS_PER_CLUSTER	U(4)
/*
 * Define the number of cores per cluster used in calculating core position.
 * The cluster number is shifted by this value and added to the core ID,
 * so its value represents log2(cores/cluster).
 * Default is 2**(2) = 4 cores per cluster.
 */
#define PLATFORM_CPU_PER_CLUSTER_SHIFT	U(2)

#define PLATFORM_CLUSTER_COUNT		U(2)
#define PLATFORM_CLUSTER0_CORE_COUNT	PLATFORM_MAX_CPUS_PER_CLUSTER
#define PLATFORM_CLUSTER1_CORE_COUNT	PLATFORM_MAX_CPUS_PER_CLUSTER
#endif
#define PLATFORM_CORE_COUNT		1 //(PLATFORM_CLUSTER0_CORE_COUNT + PLATFORM_CLUSTER1_CORE_COUNT)

#define SPIDER_PRIMARY_CPU		U(0)

#define PLAT_NUM_PWR_DOMAINS		(PLATFORM_CLUSTER_COUNT + \
					PLATFORM_CORE_COUNT)
#define PLAT_MAX_PWR_LVL		MPIDR_AFFLVL1

#define PLAT_MAX_RET_STATE		U(1)
#define PLAT_MAX_OFF_STATE		U(2)

/* Local power state for power domains in Run state. */
#define PLAT_LOCAL_STATE_RUN		U(0)
/* Local power state for retention. Valid only for CPU power domains */
#define PLAT_LOCAL_STATE_RET		U(1)
/*
 * Local power state for OFF/power-down. Valid for CPU and cluster power
 * domains.
 */
#define PLAT_LOCAL_STATE_OFF		2

/*
 * Macros used to parse state information from State-ID if it is using the
 * recommended encoding for State-ID.
 */
#define PLAT_LOCAL_PSTATE_WIDTH		4
#define PLAT_LOCAL_PSTATE_MASK		((1 << PLAT_LOCAL_PSTATE_WIDTH) - 1)

/*
 * Some data must be aligned on the biggest cache line size in the platform.
 * This is known only to the platform as it might have a combination of
 * integrated and external caches.
 */
#define CACHE_WRITEBACK_SHIFT		6
#define CACHE_WRITEBACK_GRANULE		(1 << CACHE_WRITEBACK_SHIFT)

#if SPIDER_VIRT // virt platform
#define SPIDER_ROM_ADD      0x00000000
#define SPIDER_GPRAM_ADD    0x0e000000
#define SPIDER_UART_ADD     0x09000000
#else   // spider-soc
#define SPIDER_ROM_ADD      0xC004000000
#define SPIDER_GPRAM_ADD    0xC000000000
#define SPIDER_UART_ADD     0xD000817000
#endif
/*
 * Partition memory into secure ROM, non-secure DRAM, secure "SRAM",
 * and secure DRAM.
 */
#define SEC_ROM_BASE			SPIDER_ROM_ADD
#define SEC_ROM_SIZE			0x00020000

#define NS_DRAM0_BASE			ULL(0x40000000)
#define NS_DRAM0_SIZE			ULL(0xc0000000)

#define SEC_SRAM_BASE			SPIDER_GPRAM_ADD
#define SEC_SRAM_SIZE			0x00200000  // 2MB

#define SEC_DRAM_BASE			0x0e100000
#define SEC_DRAM_SIZE			0x00f00000

#define SECURE_GPIO_BASE		0x090b0000
#define SECURE_GPIO_SIZE		0x00001000
#define SECURE_GPIO_POWEROFF		0
#define SECURE_GPIO_RESET		1

/* Load pageable part of OP-TEE 2MB above secure DRAM base */
#define SPIDER_OPTEE_PAGEABLE_LOAD_BASE	(SEC_DRAM_BASE + 0x00200000)
#define SPIDER_OPTEE_PAGEABLE_LOAD_SIZE	0x00400000

/*
 * ARM-TF lives in SRAM, partition it here
 */

#define SHARED_RAM_BASE			SEC_SRAM_BASE
#define SHARED_RAM_SIZE			0x00001000

#define PLAT_SPIDER_TRUSTED_MAILBOX_BASE	SHARED_RAM_BASE
#define PLAT_SPIDER_TRUSTED_MAILBOX_SIZE	(8 + PLAT_SPIDER_HOLD_SIZE)
#define PLAT_SPIDER_HOLD_BASE		(PLAT_SPIDER_TRUSTED_MAILBOX_BASE + 8)
#define PLAT_SPIDER_HOLD_SIZE		(PLATFORM_CORE_COUNT * \
					 PLAT_SPIDER_HOLD_ENTRY_SIZE)
#define PLAT_SPIDER_HOLD_ENTRY_SHIFT	3
#define PLAT_SPIDER_HOLD_ENTRY_SIZE	(1 << PLAT_SPIDER_HOLD_ENTRY_SHIFT)
#define PLAT_SPIDER_HOLD_STATE_WAIT	0
#define PLAT_SPIDER_HOLD_STATE_GO		1

#define BL_RAM_BASE			(SHARED_RAM_BASE + SHARED_RAM_SIZE)
#define BL_RAM_SIZE			(SEC_SRAM_SIZE - SHARED_RAM_SIZE)

/*
 * BL1 specific defines.
 *
 * BL1 RW data is relocated from ROM to RAM at runtime so we need 2 sets of
 * addresses.
 * Put BL1 RW at the top of the Secure SRAM. BL1_RW_BASE is calculated using
 * the current BL1 RW debug size plus a little space for growth.
 */
#define BL1_RO_BASE			SEC_ROM_BASE
#define BL1_RO_LIMIT			(SEC_ROM_BASE + SEC_ROM_SIZE)
#define BL1_RW_BASE			(BL1_RW_LIMIT - 0x12000)
#define BL1_RW_LIMIT			(BL_RAM_BASE + BL_RAM_SIZE)

/*
 * BL2 specific defines.
 *
 * Put BL2 just below BL3-1. BL2_BASE is calculated using the current BL2 debug
 * size plus a little space for growth.
 */
#define BL2_BASE			(BL31_BASE - 0x25000)
#define BL2_LIMIT			BL31_BASE

/*
 * BL3-1 specific defines.
 *
 * Put BL3-1 at the top of the Trusted SRAM. BL31_BASE is calculated using the
 * current BL3-1 debug size plus a little space for growth.
 */
#define BL31_BASE			    (0x10000000)            // Offset 256MB on DRAM // (BL31_LIMIT - 0x60000)
#define BL31_LIMIT			    (BL31_BASE+128*1024)    // (BL_RAM_BASE + BL_RAM_SIZE)
#define BL31_PROGBITS_LIMIT		BL1_RW_BASE


/*
 * BL3-2 specific defines.
 *
 * BL3-2 can execute from Secure SRAM, or Secure DRAM.
 */
#define BL32_SRAM_BASE			BL_RAM_BASE
#define BL32_SRAM_LIMIT			BL31_BASE
#define BL32_DRAM_BASE			SEC_DRAM_BASE
#define BL32_DRAM_LIMIT			(SEC_DRAM_BASE + SEC_DRAM_SIZE)

#define SEC_SRAM_ID			0
#define SEC_DRAM_ID			1

#if BL32_RAM_LOCATION_ID == SEC_SRAM_ID
# define BL32_MEM_BASE			BL_RAM_BASE
# define BL32_MEM_SIZE			BL_RAM_SIZE
# define BL32_BASE			BL32_SRAM_BASE
# define BL32_LIMIT			BL32_SRAM_LIMIT
#elif BL32_RAM_LOCATION_ID == SEC_DRAM_ID
# define BL32_MEM_BASE			SEC_DRAM_BASE
# define BL32_MEM_SIZE			SEC_DRAM_SIZE
# define BL32_BASE			BL32_DRAM_BASE
# define BL32_LIMIT			BL32_DRAM_LIMIT
#else
# error "Unsupported BL32_RAM_LOCATION_ID value"
#endif
/* non-secure uboot\barebox base */
#define SPIDER_NS_IMAGE_OFFSET	0x8000 // U(0x00000000 + 128*1024*1024) // 128MB from start of DRAM
#define NS_IMAGE_OFFSET			(NS_DRAM0_BASE + 0x20000000)
#define NS_IMAGE_MAX_SIZE		(NS_DRAM0_SIZE - 0x20000000)

#define PLAT_PHY_ADDR_SPACE_SIZE	(1ULL << 40)
#define PLAT_VIRT_ADDR_SPACE_SIZE	(1ULL << 40)
#define MAX_MMAP_REGIONS		11
#define MAX_XLAT_TABLES			6
#define MAX_IO_DEVICES			4
#define MAX_IO_HANDLES			4

/*
 * PL011 related constants
 */
#define UART0_BASE			SPIDER_UART_ADD
#define UART1_BASE			0x09040000
#define UART0_CLK_IN_HZ			1
#define UART1_CLK_IN_HZ			1

#define PLAT_SPIDER_BOOT_UART_BASE	UART0_BASE
#define PLAT_SPIDER_BOOT_UART_CLK_IN_HZ	UART0_CLK_IN_HZ

#define PLAT_SPIDER_CRASH_UART_BASE	UART1_BASE
#define PLAT_SPIDER_CRASH_UART_CLK_IN_HZ	UART1_CLK_IN_HZ

#define PLAT_SPIDER_CONSOLE_BAUDRATE	115200

#define SPIDER_FLASH0_BASE		0x00000000
#define SPIDER_FLASH0_SIZE		0x04000000
#define SPIDER_FLASH1_BASE		0x04000000
#define SPIDER_FLASH1_SIZE		0x04000000

#define PLAT_SPIDER_FIP_BASE		0x00040000
#define PLAT_SPIDER_FIP_MAX_SIZE		0x00400000

#define DEVICE0_BASE			0xD000000000    // APB registers
#define DEVICE0_SIZE			0x04000000      // 64MB space
#define DEVICE1_BASE			0xE000000000    // GIC area
#define DEVICE1_SIZE			0x04000000      // 64MB space

/*
 * GIC related constants
 */

#define PLAT_GICD_BASE			0xE000000000ULL
// The GICC_BASE is only relevant for GICv2.
// The code in arm_print_gic_regs checks the the version and will ignore it when in GICv3
//#define PLAT_GICC_BASE			0
#define PLAT_GICR_BASE			0xE000060000ULL
#define SPIDER_GIC_BASE			PLAT_GICD_BASE
#define SPIDER_GIC_SIZE			U(0x200000)

//#define SPIDER_IRQ_SEC_SGI_0		8
//#define SPIDER_IRQ_SEC_SGI_1		9
//#define SPIDER_IRQ_SEC_SGI_2		10
//#define SPIDER_IRQ_SEC_SGI_3		11
//#define SPIDER_IRQ_SEC_SGI_4		12
//#define SPIDER_IRQ_SEC_SGI_5		13
//#define SPIDER_IRQ_SEC_SGI_6		14
//#define SPIDER_IRQ_SEC_SGI_7		15

/******************************************************************************
 * On a GICv2 system, the Group 1 secure interrupts are treated as Group 0
 * interrupts.
 *****************************************************************************/
/*
#define PLATFORM_G1S_PROPS(grp)						\
	INTR_PROP_DESC(SPIDER_IRQ_SEC_SGI_0, GIC_HIGHEST_SEC_PRIORITY,	\
					   grp, GIC_INTR_CFG_EDGE),	\
	INTR_PROP_DESC(SPIDER_IRQ_SEC_SGI_1, GIC_HIGHEST_SEC_PRIORITY,	\
					   grp, GIC_INTR_CFG_EDGE),	\
	INTR_PROP_DESC(SPIDER_IRQ_SEC_SGI_2, GIC_HIGHEST_SEC_PRIORITY,	\
					   grp, GIC_INTR_CFG_EDGE),	\
	INTR_PROP_DESC(SPIDER_IRQ_SEC_SGI_3, GIC_HIGHEST_SEC_PRIORITY,	\
					   grp, GIC_INTR_CFG_EDGE),	\
	INTR_PROP_DESC(SPIDER_IRQ_SEC_SGI_4, GIC_HIGHEST_SEC_PRIORITY,	\
					   grp, GIC_INTR_CFG_EDGE),	\
	INTR_PROP_DESC(SPIDER_IRQ_SEC_SGI_5, GIC_HIGHEST_SEC_PRIORITY,	\
					   grp, GIC_INTR_CFG_EDGE),	\
	INTR_PROP_DESC(SPIDER_IRQ_SEC_SGI_6, GIC_HIGHEST_SEC_PRIORITY,	\
					   grp, GIC_INTR_CFG_EDGE),	\
	INTR_PROP_DESC(SPIDER_IRQ_SEC_SGI_7, GIC_HIGHEST_SEC_PRIORITY,	\
					   grp, GIC_INTR_CFG_EDGE)

#define PLATFORM_G0_PROPS(grp)
*/

/*
 * DT related constants
 */
#define PLAT_SPIDER_DT_BASE		NS_DRAM0_BASE
#define PLAT_SPIDER_DT_MAX_SIZE		0x100000

/*
 * System counter
 */
#ifdef QEMU_RUN
#define SYS_COUNTER_FREQ_IN_TICKS	((1000 * 1000 * 1000) / 16)
#else
// Setting a low number makes the Linux boot very slow and then (after 2 hours) getting an exception.
//#define SYS_COUNTER_FREQ_IN_TICKS	(2800000) // Running on Zebu with 2.8MHz so CPU runs at
//#define SYS_COUNTER_FREQ_IN_TICKS	(2800000*4) // Try 11.2MHz
#define SYS_COUNTER_FREQ_IN_TICKS	((1300 * 1000 * 1000) / 16)
#endif

/*
 * Maximum size of Event Log buffer used in Measured Boot Event Log driver
 */
#define	PLAT_EVENT_LOG_MAX_SIZE		UL(0x400)

#endif /* PLATFORM_DEF_H */
