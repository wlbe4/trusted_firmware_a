/*
 * Copyright (c) 2018, ARM Limited and Contributors. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <stdbool.h>

#include <arch.h>
#include <arch_helpers.h>
#include <common/debug.h>
#include <lib/mmio.h>
#include <lib/psci/psci.h>

//#include <gpc.h>
//#include <imx8m_psci.h>
//#include <plat_imx8.h>
//
int spider_validate_power_state(unsigned int power_state,
			 psci_power_state_t *req_state)
{
//	int pwr_lvl = psci_get_pstate_pwrlvl(power_state);
//	int pwr_type = psci_get_pstate_type(power_state);
//	int state_id = psci_get_pstate_id(power_state);
//
//	if (pwr_lvl > PLAT_MAX_PWR_LVL)
//		return PSCI_E_INVALID_PARAMS;
//
//	if (pwr_type == PSTATE_TYPE_STANDBY) {
//		CORE_PWR_STATE(req_state) = PLAT_MAX_RET_STATE;
//		CLUSTER_PWR_STATE(req_state) = PLAT_MAX_RET_STATE;
//	}
//
//	if (pwr_type == PSTATE_TYPE_POWERDOWN && state_id == 0x33) {
//		CORE_PWR_STATE(req_state) = PLAT_MAX_OFF_STATE;
//		CLUSTER_PWR_STATE(req_state) = PLAT_MAX_RET_STATE;
//	}

	return PSCI_E_SUCCESS;
}


void spider_pwr_domain_off(const psci_power_state_t *target_state)
{
//	u_register_t mpidr = read_mpidr_el1();
//	unsigned int cluster_id = MPIDR_AFFLVL1_VAL(mpidr);
//	unsigned int cpu_id = MPIDR_AFFLVL0_VAL(mpidr);
//
//	plat_gic_cpuif_disable();
//	sc_pm_req_cpu_low_power_mode(ipc_handle,
//		ap_core_index[cpu_id + PLATFORM_CLUSTER0_CORE_COUNT * cluster_id],
//		SC_PM_PW_MODE_OFF, SC_PM_WAKE_SRC_NONE);
//
//	if (is_local_state_off(CLUSTER_PWR_STATE(target_state))) {
//		cci_disable_snoop_dvm_reqs(cluster_id);
//		if (cluster_id == 1)
//			sc_pm_req_low_power_mode(ipc_handle, SC_R_A72, SC_PM_PW_MODE_OFF);
//	}
//	printf("turn off cluster:%d core:%d\n", cluster_id, cpu_id);
}

void spider_domain_suspend(const psci_power_state_t *target_state)
{
//	uint64_t base_addr = BL31_BASE;
//	uint64_t mpidr = read_mpidr_el1();
//	unsigned int core_id = MPIDR_AFFLVL0_VAL(mpidr);
//
//	if (is_local_state_off(CORE_PWR_STATE(target_state))) {
//		/* disable the cpu interface */
//		plat_gic_cpuif_disable();
//		imx_set_cpu_secure_entry(core_id, base_addr);
//		imx_set_cpu_lpm(core_id, true);
//	} else {
//		dsb();
//		write_scr_el3(read_scr_el3() | SCR_FIQ_BIT);
//		isb();
//	}
//
//	if (is_local_state_off(CLUSTER_PWR_STATE(target_state)))
//		imx_set_cluster_powerdown(core_id, true);
//	else
//		imx_set_cluster_standby(true);
//
//	if (is_local_state_retn(SYSTEM_PWR_STATE(target_state))) {
//		imx_set_sys_lpm(core_id, true);
//	}
}


void spider_domain_suspend_finish(const psci_power_state_t *target_state)
{
	//uint64_t mpidr = read_mpidr_el1();
	//unsigned int core_id = MPIDR_AFFLVL0_VAL(mpidr);

	/* check the system level status */
	//if (is_local_state_retn(SYSTEM_PWR_STATE(target_state))) {
	//	imx_set_sys_lpm(core_id, false);
	//	imx_clear_rbc_count();
	//}

	/* check the cluster level power status */
	//if (is_local_state_off(CLUSTER_PWR_STATE(target_state)))
	//	imx_set_cluster_powerdown(core_id, false);
	//else
	//	imx_set_cluster_standby(false);

	/* check the core level power status */
	//if (is_local_state_off(CORE_PWR_STATE(target_state))) {
	//	/* clear the core lpm setting */
	//	imx_set_cpu_lpm(core_id, false);
	//	/* enable the gic cpu interface */
	//	plat_gic_cpuif_enable();
	//} else {
	//	write_scr_el3(read_scr_el3() & (~0x4));
	//	isb();
	//}
}


void spider_get_sys_suspend_power_state(psci_power_state_t *req_state)
{
	unsigned int i;

	for (i = MPIDR_AFFLVL0; i < PLAT_MAX_PWR_LVL; i++)
		req_state->pwr_domain_state[i] = PLAT_LOCAL_STATE_OFF;

	req_state->pwr_domain_state[PLAT_MAX_PWR_LVL] = PLAT_MAX_RET_STATE;
}

int spider_validate_ns_entrypoint(uintptr_t ns_entrypoint)
{
	return PSCI_E_SUCCESS;
}

#ifndef u_register_t
typedef uintptr_t u_register_t;
#endif

int spider_pwr_domain_on(u_register_t mpidr)
{
	int ret = PSCI_E_SUCCESS;
//	unsigned int cluster_id = MPIDR_AFFLVL1_VAL(mpidr);
//	unsigned int cpu_id = MPIDR_AFFLVL0_VAL(mpidr);
//
//	sc_pm_set_resource_power_mode(ipc_handle, cluster_id == 0 ?
//		SC_R_A53 : SC_R_A72, SC_PM_PW_MODE_ON);
//
//	if (cluster_id == 1)
//		sc_pm_req_low_power_mode(ipc_handle, SC_R_A72, SC_PM_PW_MODE_ON);
//
//	if (sc_pm_set_resource_power_mode(ipc_handle,
//		ap_core_index[cpu_id + PLATFORM_CLUSTER0_CORE_COUNT * cluster_id],
//		SC_PM_PW_MODE_ON) != SC_ERR_NONE) {
//		ERROR("core %d power on failed!\n", cpu_id + PLATFORM_CLUSTER0_CORE_COUNT * cluster_id);
//		ret = PSCI_E_INTERN_FAIL;
//	}
//
//	if (sc_pm_cpu_start(ipc_handle,
//		ap_core_index[cpu_id + PLATFORM_CLUSTER0_CORE_COUNT * cluster_id],
//		true, BL31_BASE) != SC_ERR_NONE) {
//		ERROR("boot core %d failed!\n", cpu_id + PLATFORM_CLUSTER0_CORE_COUNT * cluster_id);
//		ret = PSCI_E_INTERN_FAIL;
//	}

	return ret;
}

void spider_pwr_domain_on_finish(const psci_power_state_t *target_state)
{
//	uint64_t mpidr = read_mpidr_el1();
//
//	if (CLUSTER_PWR_STATE(target_state) == PLAT_MAX_OFF_STATE)
//		cci_enable_snoop_dvm_reqs(MPIDR_AFFLVL1_VAL(mpidr));
//
//	plat_gic_pcpu_init();
//	plat_gic_cpuif_enable();
}

void __dead2 spider_system_off(void)
{
//	sc_pm_set_sys_power_mode(ipc_handle, SC_PM_PW_MODE_OFF);
	wfi();
	ERROR("power off failed.\n");
	panic();
}

void __dead2 spider_system_reset(void)
{
//	sc_pm_reset(ipc_handle, SC_PM_RESET_TYPE_BOARD);
	wfi();
	ERROR("system reset failed.\n");
	panic();
}

static const plat_psci_ops_t spider_plat_psci_ops = {
	.pwr_domain_on = spider_pwr_domain_on,
	.pwr_domain_on_finish = spider_pwr_domain_on_finish,
	.pwr_domain_off = spider_pwr_domain_off,
	.pwr_domain_suspend = spider_domain_suspend,
	.pwr_domain_suspend_finish = spider_domain_suspend_finish,
	.get_sys_suspend_power_state = spider_get_sys_suspend_power_state,
	.validate_power_state = spider_validate_power_state,
	.validate_ns_entrypoint = spider_validate_ns_entrypoint,
	.system_off = spider_system_off,
	.system_reset = spider_system_reset,
};

/* export the platform specific psci ops */
int plat_setup_psci_ops(uintptr_t sec_entrypoint,
			const plat_psci_ops_t **psci_ops)
{
//	imx_mailbox_init(sec_entrypoint);
	/* sec_entrypoint is used for warm reset */
	*psci_ops = &spider_plat_psci_ops;

	return 0;
}
