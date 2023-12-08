/*
 * Copyright (c) 2017-2020, ARM Limited and Contributors. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <arch.h>
#include <asm_macros.S>
#include <cortex_a53.h>
#include <cpu_macros.S>
#include <platform_def.h>

	.globl	plat_get_my_entrypoint
    .global plat_my_core_pos
    .globl	platform_mem_init
    .global plat_crash_console_putc
    .global plat_crash_console_init
    .global plat_crash_console_flush

func plat_get_my_entrypoint
	mov	x0, #0
	ret
endfunc plat_get_my_entrypoint

func plat_my_core_pos
	mov	x0, #0
	ret
endfunc plat_my_core_pos

/* -----------------------------------------------------
* void platform_mem_init(void);
*
* We don't need to carry out any memory initialization
* on SPIDER. The Secure RAM is accessible straight away.
* -----------------------------------------------------
*/
func platform_mem_init
	ret
endfunc platform_mem_init

func plat_crash_console_putc
	mov_imm	x1, PLAT_SPIDER_BOOT_UART_BASE
	b	console_spider_core_putc
endfunc plat_crash_console_putc

func plat_crash_console_init
	mov_imm	x0, PLAT_SPIDER_BOOT_UART_BASE
	b	console_spider_core_init
endfunc plat_crash_console_init

func plat_crash_console_flush
	mov_imm	x0, PLAT_SPIDER_BOOT_UART_BASE
	b	console_spider_core_flush
endfunc plat_crash_console_flush
