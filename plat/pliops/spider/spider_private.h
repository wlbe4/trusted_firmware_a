/*
 * Copyright (c) 2015-2022, ARM Limited and Contributors. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef SPIDER_PRIVATE_H
#define SPIDER_PRIVATE_H

#include <stdint.h>
#include <lib/xlat_tables/xlat_tables_v2.h>
void spider_configure_mmu_svc_mon(unsigned long total_base,
			unsigned long total_size,
			unsigned long code_start, unsigned long code_limit,
			unsigned long ro_start, unsigned long ro_limit,
			unsigned long coh_start, unsigned long coh_limit);

void spider_configure_mmu_el1(unsigned long total_base, unsigned long total_size,
			unsigned long code_start, unsigned long code_limit,
			unsigned long ro_start, unsigned long ro_limit,
			unsigned long coh_start, unsigned long coh_limit);

void spider_configure_mmu_el3(unsigned long total_base, unsigned long total_size,
			unsigned long code_start, unsigned long code_limit,
			unsigned long ro_start, unsigned long ro_limit,
			unsigned long coh_start, unsigned long coh_limit);

const mmap_region_t *plat_spider_get_mmap(void);

void plat_spider_io_setup(void);
unsigned int plat_spider_calc_core_pos(u_register_t mpidr);

void spider_console_init(void);

void plat_spider_gic_init(void);
void spider_pwr_gic_on_finish(void);
void spider_pwr_gic_off(void);

int spider_set_tos_fw_info(uintptr_t config_base, uintptr_t log_addr,
			size_t log_size);

int spider_set_nt_fw_info(
/*
 * Currently OP-TEE does not support reading DTBs from Secure memory
 * and this option should be removed when feature is supported.
 */
#ifdef SPD_opteed
			uintptr_t log_addr,
#endif
			size_t log_size,
			uintptr_t *ns_log_addr);

#endif /* SPIDER_PRIVATE_H */
