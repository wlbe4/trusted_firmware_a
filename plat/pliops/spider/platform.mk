#
# Copyright (c) 2013-2022, ARM Limited and Contributors. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#

PLAT_SPIDER_PATH    :=  plat/pliops/spider
PLAT_INCLUDES		:=	-Iinclude/plat/arm/common/		\
						-I${PLAT_SPIDER_PATH}/include	\
						-Iinclude/common/tbbr			\
						-Iinclude/plat/arm/common/${ARCH}


PLAT_BL_COMMON_SOURCES	:=	${PLAT_SPIDER_PATH}/spider_common.c	  \
							${PLAT_SPIDER_PATH}/spider_console.c  \

#							drivers/arm/pl011/${ARCH}/pl011_console.S

include lib/xlat_tables_v2/xlat_tables.mk
PLAT_BL_COMMON_SOURCES	+=	${XLAT_TABLES_LIB_SRCS}

BL1_SOURCES		+=	drivers/io/io_semihosting.c		\
				drivers/io/io_storage.c			\
				drivers/io/io_fip.c			\
				drivers/io/io_memmap.c			\
				lib/semihosting/semihosting.c		\
				lib/semihosting/${ARCH}/semihosting_call.S \
				${PLAT_SPIDER_PATH}/spider_bl1_setup.c \
				${PLAT_SPIDER_PATH}/spider_io_storage.c

BL1_SOURCES		+=	lib/cpus/aarch64/aem_generic.S		\
				${PLAT_SPIDER_PATH}/spider_helpers.S 	\
				lib/cpus/aarch64/cortex_a53.S

SEPARATE_CODE_AND_RODATA := 1

# The bootloader is guaranteed to only run on CPU 0 by the boot ROM.
COLD_BOOT_SINGLE_CPU		:=	1

# Flag to Enable Position Independant support (PIE)
#ENABLE_PIE			:= 0
#USE_COHERENT_MEM	:= 0

# Enable workarounds for Cortex-A53 errata. Pliops uses at least r0p4?
ERRATA_A53_835769		:=	1
ERRATA_A53_843419		:=	1
ERRATA_A53_855873		:=	1
ERRATA_A53_1530924		:=	1
# Other erratas:
#ERRATA_A53_819472		:=  1
#

# Tune compiler for Cortex-A53
#ifeq ($(notdir $(CC)),armclang)
#    TF_CFLAGS_aarch64	+=	-mcpu=cortex-a53
#else ifneq ($(findstring clang,$(notdir $(CC))),)
#    TF_CFLAGS_aarch64	+=	-mcpu=cortex-a53
#else
#    TF_CFLAGS_aarch64	+=	-mtune=cortex-a53
#endif
## For more options see: https://gcc.gnu.org/onlinedocs/gcc/AArch64-Options.html
## -mcmodel=large
#TF_CFLAGS_aarch64	+= -g
#TF_CFLAGS_aarch64	+= -DSPIDER_VIRT=$(VIRT)
TF_CFLAGS_aarch64 = -march=armv8-a -mgeneral-regs-only -mstrict-align -mcpu=cortex-a53 -g -DSPIDER_VIRT=$(VIRT)

BL2_SOURCES		+=	drivers/io/io_semihosting.c		\
				drivers/io/io_storage.c			\
				drivers/io/io_fip.c			\
				drivers/io/io_memmap.c			\
				lib/semihosting/semihosting.c		\
				lib/semihosting/${ARCH}/semihosting_call.S \
				${PLAT_SPIDER_PATH}/spider_bl2_setup.c \
				${PLAT_SPIDER_PATH}/spider_bl2_mem_params_desc.c \
				${PLAT_SPIDER_PATH}/spider_image_load.c \
				common/desc_image_load.c \
				${PLAT_SPIDER_PATH}/spider_io_storage.c

BL2_SOURCES		+=	lib/cpus/aarch64/aem_generic.S		\
				${PLAT_SPIDER_PATH}/spider_helpers.S 	\
				lib/cpus/aarch64/cortex_a53.S

# Allow detection of GIC-600
GICV3_SUPPORT_GIC600	:=	1
ENABLE_PIE				:=	1
USE_COHERENT_MEM		:=	1
RESET_TO_BL31			:=	1

# Include GICv3 driver files
include drivers/arm/gic/v3/gicv3.mk
SPIDER_BL31_SOURCES	:=  ${PLAT_SPIDER_PATH}/spider_bl31_setup.c \
						${PLAT_SPIDER_PATH}/spider_topology.c	\
						${PLAT_SPIDER_PATH}/spider_psci.c	\
						${PLAT_SPIDER_PATH}/plat_spider_gic.c 	\
						${PLAT_SPIDER_PATH}/spider_helpers.S \
						lib/cpus/aarch64/cortex_a53.S
#PSCI Sources.
PSCI_SOURCES		:=	plat/common/plat_psci_common.c				\

#Timer sources
TIMER_SOURCES		:=	drivers/delay_timer/generic_delay_timer.c	\
						drivers/delay_timer/delay_timer.c		\

#GIC sources.
GIC_SOURCES		:=	plat/common/plat_gicv3.c		\
					${GICV3_SOURCES}				\

BL31_SOURCES	+=	${SPIDER_BL31_SOURCES}				\
				${PSCI_SOURCES}						\
				${GIC_SOURCES}						\
				${TIMER_SOURCES}					\


