/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _LINUX_SCHED_CPUFREQ_H
#define _LINUX_SCHED_CPUFREQ_H

#include <linux/types.h>

/*
 * Interface between cpufreq drivers and the scheduler:
 */

#define SCHED_CPUFREQ_IOWAIT	(1U << 0)

#ifdef CONFIG_CPU_FREQ
struct cpufreq_policy;

struct update_util_data {
       void (*func)(struct update_util_data *data, u64 time, unsigned int flags);
};

void cpufreq_add_update_util_hook(int cpu, struct update_util_data *data,
                       void (*func)(struct update_util_data *data, u64 time,
				    unsigned int flags));
void cpufreq_remove_update_util_hook(int cpu);
bool cpufreq_this_cpu_can_update(struct cpufreq_policy *policy);

static inline unsigned long map_util_freq(unsigned long util,
					unsigned long freq, unsigned long cap)
{
	return freq * util / cap;
}

static inline unsigned long map_util_perf(unsigned long util)
{
	return util + (util >> 2);
}
/*
 * Helpers for cpufreq governors that are compiled as their own object in
 * drivers/cpufreq/ and therefore cannot reach the scheduler's private
 * headers.
 */
unsigned long cpufreq_cpu_dl_bw(int cpu);
bool cpufreq_rq_is_capped(int cpu);
unsigned long effective_cpu_util(int cpu, unsigned long util,
				 unsigned long *min, unsigned long *max);
unsigned long cpu_util_cfs_boost(int cpu);
u64 cpufreq_pelt_decay(u64 val, u64 delta_ns);

#endif /* CONFIG_CPU_FREQ */

#endif /* _LINUX_SCHED_CPUFREQ_H */
