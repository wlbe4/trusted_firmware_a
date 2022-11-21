/*
 * Copyright (c) 2015-2018, ARM Limited and Contributors. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <platform_def.h>

#include <drivers/console.h>
#include <drivers/arm/pl011.h>

static console_t console;

void spider_console_init(void)
{
	(void)console_pl011_register(PLAT_SPIDER_BOOT_UART_BASE,
			       PLAT_SPIDER_BOOT_UART_CLK_IN_HZ,
			       PLAT_SPIDER_CONSOLE_BAUDRATE, &console);

	console_set_scope(&console, CONSOLE_FLAG_BOOT |
			  CONSOLE_FLAG_RUNTIME);
}

