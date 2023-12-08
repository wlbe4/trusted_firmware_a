/*
 * Copyright (c) 2015-2018, ARM Limited and Contributors. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <platform_def.h>

#include <drivers/console.h>
//#include <drivers/arm/pl011.h>

static console_t console;
// Using >>2 to get the uint32_t* index
#define OFFSET_THR      (0x00>>2)    // Transmit Holding Register
#define OFFSET_FCR      (0x08>>2)    // FIFO Control Register
#define OFFSET_LSR      (0x14>>2)    // Line Status Register
void console_spider_core_putc(uint32_t c, uint64_t uart_base_add)
{
    volatile uint32_t *p_uart = (volatile uint32_t *)(uart_base_add);
#if !defined(QEMU_RUN)
	while ((p_uart[OFFSET_LSR]&0x20)==0) {
		asm volatile ("nop");
    }
#endif
    p_uart[OFFSET_THR] = c;
}

void console_spider_core_init(uint64_t uart_base_add)
{

}

void console_spider_core_flush(uint64_t uart_base_add)
{
//  volatile uint32_t *p_uart = (volatile uint32_t *)(uart_base_add);
//	while ((p_uart[OFFSET_LSR]&0x20)==0) {
//		asm volatile ("nop");
//    }
}

/* In: x0 - UART register base address
*     w1 - UART clock in Hz
*     w2 - Baud rate
*     x3 - pointer to empty console_t struct
*/
int console_spider_register(uintptr_t baseaddr, uint32_t clock, uint32_t baud, console_t *con)
{
    return 0;
}

void spider_console_init(void)
{
	(void)console_spider_register(PLAT_SPIDER_BOOT_UART_BASE,
			       PLAT_SPIDER_BOOT_UART_CLK_IN_HZ,
			       PLAT_SPIDER_CONSOLE_BAUDRATE, &console);

	console_set_scope(&console, CONSOLE_FLAG_BOOT |
			  CONSOLE_FLAG_RUNTIME);
}

