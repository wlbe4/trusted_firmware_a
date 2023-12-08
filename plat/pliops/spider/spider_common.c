
/*
 * Copyright (c) 2015-2022, ARM Limited and Contributors. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <platform_def.h>

#include <arch_helpers.h>
#include <common/bl_common.h>
#include <lib/xlat_tables/xlat_tables_v2.h>

#include <plat/common/platform.h>
#include "spider_private.h"


#define MAP_BAREBOX	MAP_REGION_FLAT(0x08000000,			        \
					                512*1024,			        \
					                MT_MEMORY | MT_RO | MT_NS)

#define MAP_DEVICE0	MAP_REGION_FLAT(DEVICE0_BASE,			\
					DEVICE0_SIZE,			\
					MT_DEVICE | MT_RW | MT_NS | MT_USER | MT_SHAREABILITY_NSH)

#ifdef DEVICE1_BASE
#define MAP_DEVICE1	MAP_REGION_FLAT(DEVICE1_BASE,			\
					DEVICE1_SIZE,			\
					MT_DEVICE | MT_RW | MT_NS | MT_USER | MT_SHAREABILITY_NSH)
#endif

#ifdef DEVICE2_BASE
#error This is not expected to be defined!
#define MAP_DEVICE2	MAP_REGION_FLAT(DEVICE2_BASE,			\
					DEVICE2_SIZE,			\
					MT_DEVICE | MT_RW | MT_SECURE)
#endif

#define MAP_SHARED_RAM	MAP_REGION_FLAT(SHARED_RAM_BASE,		\
					SHARED_RAM_SIZE,		\
					MT_DEVICE  | MT_RW | MT_SECURE)

#define MAP_BL32_MEM	MAP_REGION_FLAT(BL32_MEM_BASE, BL32_MEM_SIZE,	\
					MT_MEMORY | MT_RW | MT_SECURE)

#define MAP_NS_DRAM0	MAP_REGION_FLAT(NS_DRAM0_BASE, NS_DRAM0_SIZE,	\
					MT_MEMORY | MT_RW | MT_NS)

#define MAP_FLASH0	MAP_REGION_FLAT(SPIDER_FLASH0_BASE, SPIDER_FLASH0_SIZE, \
					MT_MEMORY | MT_RO | MT_SECURE)

#define MAP_FLASH1	MAP_REGION_FLAT(SPIDER_FLASH1_BASE, SPIDER_FLASH1_SIZE, \
					MT_MEMORY | MT_RO | MT_SECURE)

/*
 * Table of regions for various BL stages to map using the MMU.
 * This doesn't include TZRAM as the 'mem_layout' argument passed to
 * arm_configure_mmu_elx() will give the available subset of that,
 */
#ifdef IMAGE_BL1
static const mmap_region_t plat_spider_mmap[] = {
	MAP_FLASH0,
	MAP_FLASH1,
	MAP_SHARED_RAM,
	MAP_DEVICE0,    // CPU Registers
#ifdef MAP_DEVICE1
	MAP_DEVICE1,    // UART
#endif
#ifdef MAP_DEVICE2
//	MAP_DEVICE2,
#endif
	{0}
};
#endif
#ifdef IMAGE_BL2
static const mmap_region_t plat_spider_mmap[] = {
	MAP_FLASH0,
	MAP_FLASH1,
	MAP_SHARED_RAM,
	MAP_DEVICE0,
#ifdef MAP_DEVICE1
	MAP_DEVICE1,
#endif
#ifdef MAP_DEVICE2
	MAP_DEVICE2,
#endif
	MAP_NS_DRAM0,
#if SPM_MM
	SPIDER_SP_IMAGE_MMAP,
#else
	MAP_BL32_MEM,
#endif
	{0}
};
#endif
#ifdef IMAGE_BL31
static const mmap_region_t plat_spider_mmap[] = {
	MAP_SHARED_RAM,
    MAP_BAREBOX,
	MAP_DEVICE0,
#ifdef MAP_DEVICE1
	MAP_DEVICE1,
#endif
#ifdef MAP_DEVICE2
	MAP_DEVICE2,
#endif
#if SPM_MM
	MAP_NS_DRAM0,
	SPIDER_SPM_BUF_EL3_MMAP,
#else
	MAP_BL32_MEM,
#endif
	{0}
};
#endif
#ifdef IMAGE_BL32
static const mmap_region_t plat_spider_mmap[] = {
	MAP_SHARED_RAM,
	MAP_DEVICE0,
#ifdef MAP_DEVICE1
	MAP_DEVICE1,
#endif
#ifdef MAP_DEVICE2
	MAP_DEVICE2,
#endif
	{0}
};
#endif

/*******************************************************************************
 * Macro generating the code for the function setting up the pagetables as per
 * the platform memory map & initialize the mmu, for the given exception level
 ******************************************************************************/

#define DEFINE_CONFIGURE_MMU_EL(_el)					\
	void spider_configure_mmu_##_el(unsigned long total_base,	\
				   unsigned long total_size,		\
				   unsigned long code_start,		\
				   unsigned long code_limit,		\
				   unsigned long ro_start,		\
				   unsigned long ro_limit,		\
				   unsigned long coh_start,		\
				   unsigned long coh_limit)		\
	{								\
		mmap_add_region(total_base, total_base,			\
				total_size,				\
				MT_MEMORY | MT_RW | MT_SECURE);		\
		mmap_add_region(code_start, code_start,			\
				code_limit - code_start,		\
				MT_CODE | MT_SECURE);			\
		mmap_add_region(ro_start, ro_start,			\
				ro_limit - ro_start,			\
				MT_RO_DATA | MT_SECURE);		\
		mmap_add_region(coh_start, coh_start,			\
				coh_limit - coh_start,			\
				MT_DEVICE | MT_RW | MT_SECURE);		\
		mmap_add(plat_spider_mmap);				\
		init_xlat_tables();					\
									\
		enable_mmu_##_el(0);					\
	}

/* Define EL1 and EL3 variants of the function initialising the MMU */
#ifdef __aarch64__
DEFINE_CONFIGURE_MMU_EL(el1)
DEFINE_CONFIGURE_MMU_EL(el3)
#else
DEFINE_CONFIGURE_MMU_EL(svc_mon)
#endif

#if MEASURED_BOOT || TRUSTED_BOARD_BOOT
int plat_get_mbedtls_heap(void **heap_addr, size_t *heap_size)
{
	return get_mbedtls_heap_helper(heap_addr, heap_size);
}
#endif

unsigned int plat_get_syscnt_freq2(void)
{
	/* Returning the Generic Timer Frequency */
	return SYS_COUNTER_FREQ_IN_TICKS;
}

/*******************************************************************************
 * Returns Spider platform specific memory map regions.
 ******************************************************************************/
const mmap_region_t *plat_spider_get_mmap(void)
{
	return plat_spider_mmap;
}

void fw_print(const char *fmt, ...);

// #define MMU_WALKTHROUGH
#ifdef MMU_WALKTHROUGH
// Level of table |  4KB granule                         | 16KB granule                        | 64KB granule
//                |  Size per entry | Bits used to index | Size per entry | Bits used to index | Size per entry | Bits used to index
// 0              |  512GB          | 47:39              | 128TB          | 47                 | –              | –
// 1              |  1GB            | 38:30              | 64GB           | 46:36              | 4TB            | 51:42
// 2              |  2MB            | 29:21              | 32MB           | 35:25              | 512MB          | 41:29
// 3              |  4KB            | 20:12              | 16KB           | 24:14              | 64KB           | 28:16

#define TCR_EL3_IPS_SHIFT 16
#define TCR_EL3_IPS_MASK (0x7ull << TCR_EL3_IPS_SHIFT)
#define TCR_EL3_TG0_SHIFT 14
#define TCR_EL3_TG0_MASK (0x3ull << TCR_EL3_TG0_SHIFT)
#define TCR_EL3_ASID_16_SHIFT 36
#define TCR_EL3_ASID_16_MASK (0x1ull << TCR_EL3_ASID_16_SHIFT)
#define TCR_EL3_T0SZ_SHIFT 0
#define TCR_EL3_T0SZ_MASK (0x3Full << TCR_EL3_T0SZ_SHIFT)
#define TCR_EL3_IRGN0_SHIFT 8
#define TCR_EL3_IRGN0_MASK (0x3ull << TCR_EL3_IRGN0_SHIFT)
#define TCR_EL3_ORGN0_SHIFT 10
#define TCR_EL3_ORGN0_MASK (0x3ull << TCR_EL3_ORGN0_SHIFT)
#define TCR_EL3_SH0_SHIFT 12
#define TCR_EL3_SH0_MASK (0x3ull << TCR_EL3_SH0_SHIFT)

#define L0_TABLE_DESCRIPTOR 0x3
#define L1_TABLE_DESCRIPTOR 0x3
#define L2_TABLE_DESCRIPTOR 0x3

#define L1_BLOCK_DESCRIPTOR 0x1
#define L2_BLOCK_DESCRIPTOR 0x1

#define L3_PAGE_DESCRIPTOR  0x3


typedef struct {
    uint64_t va; // Virtual address
    uint64_t pa; // Physical address
    uint64_t size; // Total Size in bytes
    uint64_t attr; // Region attributes
    uint64_t next_va; // Next Virtual address
    uint64_t next_pa; // Next Physical address
} mem_block_info_t;

#define MAX_MEM_BLOCKS  32 // Hold up to 32 unique memory blocks
//#define PRINT_DETAILED_INFO

typedef struct {
    uint64_t ttbr0;
    uint64_t tcr;
    uint64_t mair;
    uint64_t pa_mask;
    uint64_t block_mask;
    uint64_t va;
    uint64_t block_size[4];
    uint32_t total_entries[4];
    uint32_t bits_level_boundary[4];
    mem_block_info_t mem_block_info[MAX_MEM_BLOCKS];
    uint32_t mbi_idx;
} mmu_context_t;

void read_mmu_context(mmu_context_t *ctx) {
    uint64_t elx = get_current_el();
    fw_print("Running from EL%llu\n",elx);
    switch (elx)
    {
        case 1:
            asm volatile("mrs %0, ttbr0_el1" : "=r"(ctx->ttbr0));
            asm volatile("mrs %0, tcr_el1" : "=r"(ctx->tcr));
            asm volatile("mrs %0, mair_el1" : "=r"(ctx->mair));
            break;
        case 2:
            asm volatile("mrs %0, ttbr0_el2" : "=r"(ctx->ttbr0));
            asm volatile("mrs %0, tcr_el2" : "=r"(ctx->tcr));
            asm volatile("mrs %0, mair_el2" : "=r"(ctx->mair));
            break;
        case 3:
            asm volatile("mrs %0, ttbr0_el3" : "=r"(ctx->ttbr0));
            asm volatile("mrs %0, tcr_el3" : "=r"(ctx->tcr));
            asm volatile("mrs %0, mair_el3" : "=r"(ctx->mair));
            break;
    }
}

typedef struct 
{
    uint64_t type : 2;
    uint64_t Indx : 3;
    uint64_t NS_ : 1;
    uint64_t AP : 2;
    uint64_t SH : 2;
    uint64_t AF : 1;
    uint64_t nG : 1;
    uint64_t block_address : 40;
    uint64_t Contiguous : 1;
    uint64_t PXN_ : 1;
    uint64_t UXN_ : 1;
    uint64_t sw_use : 4;
    uint64_t reserved : 5;
}ttb_entry_st;

void print_attributes(uint64_t entry, uint64_t mair)
{
    ttb_entry_st *p_entry = (ttb_entry_st *)&entry;
    if (p_entry->NS_)   fw_print("Non Sec| ");
    else                fw_print("Secure | ");
    switch(p_entry->AP)
    {
        case 0: fw_print("EL3/2/1: RW EL0: -- | "); break;
        case 1: fw_print("EL3/2/1: RW EL0: RW | "); break;
        case 2: fw_print("EL3/2/1: RO EL0: -- | "); break;
        case 3: fw_print("EL3/2/1: RO EL0: RO | "); break;
    }
    if (p_entry->PXN_ && p_entry->UXN_)
    {
        fw_print("Non Executable ");
    } else {
        fw_print("Exec ");
        if (p_entry->PXN_) fw_print("PXN "); // No executable from previlidge mode
        else              fw_print("PX  "); // Executable from previlidge mode
        if (p_entry->UXN_) fw_print("UXN "); // No executable from user mode
        else              fw_print("UX  "); // Executable from user mode
        fw_print("| ");
    }
    switch(p_entry->SH)
    {
        case 0: fw_print("Non Shareable "); break;
        case 2: fw_print("Outer Shareable "); break;
        case 3: fw_print("Inner Shareable "); break;
    }
    uint64_t attr = (mair>>(p_entry->Indx*8))&0xFF;
    if((attr>>4)&0xF) fw_print("Normal memory, Outer ");
    switch ((attr>>4)&0xF)
    {
        case 0: // Device memory
            fw_print("Device-");
            switch(attr&0xF)
            {
                case 0:  fw_print("nGnRnE "); break;
                case 4:  fw_print("nGnRE  "); break;
                case 8:  fw_print("nGRE   "); break;
                case 12: fw_print("GRE    "); break;
                default: fw_print("UNPREDICTABLE "); break;
            }
        break;
        case 1:
        case 2:
        case 3: fw_print("Write-Through Transient "); break;
        case 4: fw_print("Non-cacheable "); break;
        case 5:
        case 6:
        case 7: fw_print("Write-Back Transient "); break;
        case 8:
        case 9:
        case 10:
        case 11: fw_print("Write-Through Non-transient "); break;
        case 12:
        case 13:
        case 14:
        case 15: fw_print("Write-Back Non-transient "); break;
    }
    if((attr>>4)&0xF) {
        switch(attr&0xF)
        {
            case 0: fw_print("UNPREDICTABLE "); break;
            case 1:
            case 2:
            case 3: fw_print("Inner Write-Through Transient "); break;
            case 4: fw_print("Inner Non-cacheable "); break;
            case 5:
            case 6:
            case 7: fw_print("Inner Write-Back Transient "); break;
            case 8:
            case 9:
            case 10:
            case 11: fw_print("Inner Write-Through Non-transient "); break;
            case 12:
            case 13:
            case 14:
            case 15: fw_print("Inner Write-Back Non-transient "); break;
        }
    }
    fw_print("\n");
}
void add_mem_block_info(mmu_context_t *ctx, uint64_t entry, uint32_t level)
{
    uint64_t va = ctx->va;
    uint64_t pa = entry & ctx->pa_mask;
    uint64_t size = ctx->block_size[level];
    uint64_t attr = entry & ~(ctx->pa_mask | 0x3); // Mask also 2 lower bits of "Table Descriptor Type" because it doesn't affect the memory type
    uint32_t i;
    // Find a suitable location
    for (i=0;i<MAX_MEM_BLOCKS;i++)
    {
        if( ctx->mem_block_info[i].size > 0     &&
            ctx->mem_block_info[i].attr == attr &&
            ctx->mem_block_info[i].next_va == va &&
            ctx->mem_block_info[i].next_pa == pa )
        { // Update the current block
            ctx->mem_block_info[i].size += size;
            ctx->mem_block_info[i].next_va += size;
            ctx->mem_block_info[i].next_pa += size;
            return;
        }
    }
    // Could not find a match, add a new block if there is enough space
    if (ctx->mbi_idx < MAX_MEM_BLOCKS)
    {
        i = ctx->mbi_idx++;
        ctx->mem_block_info[i].size = size;
        ctx->mem_block_info[i].attr = attr;
        ctx->mem_block_info[i].va = va;
        ctx->mem_block_info[i].pa = pa;
        ctx->mem_block_info[i].next_va = va + size;
        ctx->mem_block_info[i].next_pa = pa + size;
    } else {
        fw_print("Error: No more room to add the following memory block:\n");
        fw_print("L%d Block Descriptor: VA: 0x%011lx -> PA: 0x%011lx, Size 0x%lx Attr 0x%lx ",level, va, pa, size, attr);
        print_attributes(entry,ctx->mair);
    }
}

void print_mem_blocks_info(mmu_context_t *ctx)
{
    uint32_t i;
    for (i=0;i<MAX_MEM_BLOCKS;i++)
    {
        if (ctx->mem_block_info[i].size) {
            fw_print("VA: 0x%011lx -> PA: 0x%011lx, Size 0x%011lx " ,ctx->mem_block_info[i].va
                                                                    ,ctx->mem_block_info[i].pa
                                                                    ,ctx->mem_block_info[i].size);
            print_attributes(ctx->mem_block_info[i].attr, ctx->mair);
        }
    }
}

void parse_level3_table(mmu_context_t *ctx, uint64_t *p_table, uint32_t num_entries)
{
    int i;
    if (((uint64_t)p_table) & ~ctx->block_mask)
        fw_print("Error: %p is not aligned to block size (%dKB)\n",p_table,ctx->block_size[3] / 1024);

    for(i=0;i<num_entries;i++)
    {
        uint64_t l3_desc = p_table[i];
        if ((l3_desc & 0x3) == L3_PAGE_DESCRIPTOR)
        {
            add_mem_block_info(ctx,l3_desc,3);
#ifdef PRINT_DETAILED_INFO
            uint64_t page_base = l3_desc & ctx->pa_mask;
            fw_print("\t\tL3 Page Descriptor: VA: 0x%011lx -> PA: 0x%011lx, Size 0x%lx ", ctx->va, page_base, ctx->block_size[3]);
            print_attributes(l3_desc,ctx->mair);
#endif
        }
        ctx->va += ctx->block_size[3];
    }
}

void parse_level2_table(mmu_context_t *ctx, uint64_t *p_table, uint32_t num_entries)
{
    int i;
    if (((uint64_t)p_table) & ~ctx->block_mask)
        fw_print("Error: %p is not aligned to block size (%dKB)\n",p_table,ctx->block_size[3] / 1024);

    for(i=0;i<num_entries;i++)
    {
        uint64_t l2_desc = p_table[i];
        if ((l2_desc & 0x3) == L2_BLOCK_DESCRIPTOR)
        {
            add_mem_block_info(ctx,l2_desc,2);
#ifdef PRINT_DETAILED_INFO
            uint64_t page_base = l2_desc & ctx->pa_mask;
            fw_print("\tL2 Block Descriptor: VA: 0x%011lx -> PA: 0x%011lx, Size 0x%lx ", ctx->va, page_base, ctx->block_size[2]);
            print_attributes(l2_desc,ctx->mair);
#endif
        } else if ((l2_desc & 0x3) == L2_TABLE_DESCRIPTOR) {
            parse_level3_table(ctx,(uint64_t*)(l2_desc&ctx->block_mask),ctx->total_entries[3]);
        }

        if ((l2_desc & 0x3) != L2_TABLE_DESCRIPTOR) {
            // Either block or "zero"
            ctx->va += ctx->block_size[2];
        }
    }
}

void parse_level1_table(mmu_context_t *ctx, uint64_t *p_table, uint32_t num_entries)
{
    int i;
    if (((uint64_t)p_table) & ~ctx->block_mask)
        fw_print("Error: %p is not aligned to block size (%dKB)\n",p_table,ctx->block_size[3] / 1024);

    for(i=0;i<num_entries;i++)
    {
        uint64_t l1_desc = p_table[i];
        if ((l1_desc & 0x3) == L1_BLOCK_DESCRIPTOR)
        {
            add_mem_block_info(ctx,l1_desc,1);
#ifdef PRINT_DETAILED_INFO
            uint64_t page_base = l1_desc & ctx->pa_mask;
            fw_print("L1 Block Descriptor: VA: 0x%011lx -> PA: 0x%011lx, Size 0x%lx ", ctx->va, page_base, ctx->block_size[1]);
            print_attributes(l1_desc,ctx->mair);
#endif
        } else if ((l1_desc & 0x3) == L1_TABLE_DESCRIPTOR) {
            parse_level2_table(ctx,(uint64_t*)(l1_desc&ctx->block_mask),ctx->total_entries[2]);
        }
        if ((l1_desc & 0x3) != L1_TABLE_DESCRIPTOR) {
            // Either block or "zero"
            ctx->va += ctx->block_size[1];
        }
    }
}

void parse_level0_table(mmu_context_t *ctx, uint64_t *p_table, uint32_t num_entries)
{
    int i;
    //if (((uint64_t)p_table)&~ctx->block_mask)
    //    fw_print("Error: %p is not aligned to block size (%dKB)\n",p_table,ctx->block_size);
    for(i=0;i<num_entries;i++)
    {
        uint64_t l0_desc = p_table[i];
        //uint64_t page_base = l0_desc & ctx->pa_mask;
        if ((l0_desc & 0x3) == L0_TABLE_DESCRIPTOR) {
            parse_level1_table(ctx,(uint64_t*)(l0_desc&ctx->block_mask),ctx->total_entries[1]);
        } else {
            //fw_print("Error: L0 table cannot have block entry!\n");
        }
    }
}

void print_memory_mapping(mmu_context_t *ctx)
{
    uint64_t ttb_base;
    uint32_t tg = (ctx->tcr & TCR_EL3_TG0_MASK) >> TCR_EL3_TG0_SHIFT;
    uint32_t ips = (ctx->tcr & TCR_EL3_IPS_MASK) >> TCR_EL3_IPS_SHIFT;
    uint32_t asid_16 = (ctx->tcr & TCR_EL3_ASID_16_MASK) >> TCR_EL3_ASID_16_SHIFT;
    uint32_t t0sz = (ctx->tcr & TCR_EL3_T0SZ_MASK) >> TCR_EL3_T0SZ_SHIFT;
    uint32_t irgn0 = (ctx->tcr & TCR_EL3_IRGN0_MASK) >> TCR_EL3_IRGN0_SHIFT;
    uint32_t orgn0 = (ctx->tcr & TCR_EL3_ORGN0_MASK) >> TCR_EL3_ORGN0_SHIFT;
    uint32_t sh0 = (ctx->tcr & TCR_EL3_SH0_MASK) >> TCR_EL3_SH0_SHIFT;
    uint32_t physical_address_bits;
    uint32_t virtual_address_bits = (64-t0sz);
    int i;
    switch(tg)
    {
        case 0:
            ctx->block_size[3] = 4*1024;
            ctx->bits_level_boundary[3] = 12;
            ctx->bits_level_boundary[2] = 21;
            ctx->bits_level_boundary[1] = 30;
            ctx->bits_level_boundary[0] = 39;
            break;
        case 2:
            ctx->block_size[3] = 16*1024;
            ctx->bits_level_boundary[3] = 14;
            ctx->bits_level_boundary[2] = 25;
            ctx->bits_level_boundary[1] = 36;
            ctx->bits_level_boundary[0] = 47;
            break;
        case 1:
            ctx->block_size[3] = 64*1024;
            ctx->bits_level_boundary[3] = 16;
            ctx->bits_level_boundary[2] = 29;
            ctx->bits_level_boundary[1] = 42;
            ctx->bits_level_boundary[0] = 52;
            break;
    }

    memset(ctx->total_entries,0,sizeof(ctx->total_entries));
    memset(ctx->mem_block_info,0,sizeof(ctx->mem_block_info));
    ctx->mbi_idx = 0;
    for (i = 3; i > 0; i-- )
    {
        if (virtual_address_bits > ctx->bits_level_boundary[i-1]) {
            ctx->total_entries[i] = 1 << (ctx->bits_level_boundary[i-1] - ctx->bits_level_boundary[i]);
        } else {
            ctx->total_entries[i] = 1 << (virtual_address_bits - ctx->bits_level_boundary[i]);
            break; // Exit the loop
        }
    }
    if (virtual_address_bits > ctx->bits_level_boundary[0])
        ctx->total_entries[0] =  1 << (virtual_address_bits - ctx->bits_level_boundary[0]);

    fw_print("virtual_address_bits = %d\n",virtual_address_bits);
    fw_print("Translation Granule: %dKB\n",ctx->block_size[3]/1024);
    for (i = 3; i > 0; i-- )
    {
        ctx->block_size[i-1] = ctx->total_entries[i]*ctx->block_size[i];
    }

    for (i = 3; i >= 0; i-- )
    {
        fw_print("Level %d\t%d entries, size per entry %d[KB]\n",i, ctx->total_entries[i],ctx->block_size[i]/1024);
    }

    fw_print("Physical address size: ");
    switch(ips)
    {
        case 0: physical_address_bits = 32; fw_print("4GB\n"); break;
        case 1: physical_address_bits = 36; fw_print("64GB\n"); break;
        case 2: physical_address_bits = 40; fw_print("1TB\n"); break;
        case 3: physical_address_bits = 42; fw_print("4TB\n"); break;
        case 4: physical_address_bits = 44; fw_print("16TB\n"); break;
        case 5: physical_address_bits = 48; fw_print("256TB\n"); break;
        case 6: physical_address_bits = 52; fw_print("4PB\n"); break;
        default: physical_address_bits = 0; fw_print("ERROR\n"); break;
    }
    ctx->block_mask = ~(ctx->block_size[3]-1);
    ctx->pa_mask = ((1ull<<physical_address_bits)-1)<<12;

    switch(sh0)
    {
        case 0: fw_print("Non-shareable\n"); break;
        case 1: fw_print("Outer Shareable\n"); break;
        case 2: fw_print("Inner Shareable\n"); break;
    }
    switch(orgn0)
    {
        case 0: fw_print("Normal memory, Outer Non-cacheable\n"); break;
        case 1: fw_print("Normal memory, Outer Write-Back Read-Allocate Write-Allocate Cacheable\n"); break;
        case 2: fw_print("Normal memory, Outer Write-Through Read-Allocate No Write-Allocate Cacheable\n"); break;
        case 3: fw_print("Normal memory, Outer Write-Back Read-Allocate No Write-Allocate Cacheable\n"); break;
    }
    switch(irgn0)
    {
        case 0: fw_print("Normal memory, Inner Non-cacheable\n"); break;
        case 1: fw_print("Normal memory, Inner Write-Back Read-Allocate Write-Allocate Cacheable\n"); break;
        case 2: fw_print("Normal memory, Inner Write-Through Read-Allocate No Write-Allocate Cacheable\n"); break;
        case 3: fw_print("Normal memory, Inner Write-Back Read-Allocate No Write-Allocate Cacheable\n"); break;
    }

    ttb_base = ctx->ttbr0;
    fw_print("TTB Base Address: 0x%lx\n", ttb_base);
    fw_print("ASID Size: %dbits\n", asid_16 ? 16 : 8);
    fw_print("T0SZ: %dbits\n", t0sz);
    fw_print("Total VA space: %dGB\n",(1ull << virtual_address_bits)/1024/1024/1024);
    // Perform full MMU walkthrough all levels
    ctx->va = 0;
    if (ttb_base & ~ctx->block_mask) {
        fw_print("Error: %p is not aligned to block size (%dKB)\n",ttb_base,ctx->block_size[3] / 1024);
    } else {
        //int i;
        for (int j=0;j<4;j++) fw_print("bits_level_boundary[%d] = %d\n",j,ctx->bits_level_boundary[j]);
        //volatile int bp = 1; while(bp == 1) {}
        if (virtual_address_bits > ctx->bits_level_boundary[0])
            parse_level0_table(ctx, (uint64_t *)ttb_base, ctx->total_entries[0]);
        else if (virtual_address_bits > ctx->bits_level_boundary[1])
            parse_level1_table(ctx, (uint64_t *)ttb_base, ctx->total_entries[1]);
        else if (virtual_address_bits > ctx->bits_level_boundary[2])
            parse_level2_table(ctx, (uint64_t *)ttb_base, ctx->total_entries[2]);
        else if (virtual_address_bits > ctx->bits_level_boundary[3])
            parse_level3_table(ctx, (uint64_t *)ttb_base, ctx->total_entries[3]);
    }
    print_mem_blocks_info(ctx);
}

void print_mmu(void);
void print_mmu(void)
{
    mmu_context_t ctx;
    read_mmu_context(&ctx);
    // Print the memory mapping using the function
    print_memory_mapping(&ctx);
}
#endif

void spider_print_mmu(uint64_t * base_table)
{
#ifdef MMU_WALKTHROUGH
    print_mmu();
    fw_print("Hello MMU!!!");
    while(1){}
#else
#endif
}
