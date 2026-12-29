#ifndef __BACKPORT_LINUX_PWRSEQ_CONSUMER_H
#define __BACKPORT_LINUX_PWRSEQ_CONSUMER_H
#include <linux/version.h>
#include_next <linux/pwrseq/consumer.h>

#if LINUX_VERSION_IS_LESS(7,3,0)
/* renamed in 7.3 */
#define pwrseq_enable pwrseq_power_on
#define pwrseq_disable pwrseq_power_off
#endif

#endif /* __BACKPORT_LINUX_PWRSEQ_CONSUMER_H */
