#ifndef __BACKPORT_LINUX_FIRMWARE_QCOM_PAS_H
#define __BACKPORT_LINUX_FIRMWARE_QCOM_PAS_H
#include <linux/version.h>

#if LINUX_VERSION_IS_GEQ(7,3,0)
#include_next <linux/firmware/qcom/qcom_pas.h>
#else
#include <linux/firmware/qcom/qcom_scm.h>

static inline int qcom_pas_auth_and_reset(u32 pas_id)
{
	return qcom_scm_pas_auth_and_reset(pas_id);
}

static inline int qcom_pas_shutdown(u32 pas_id)
{
	return qcom_scm_pas_shutdown(pas_id);
}
#endif /* < 7.3 */

#endif /* __BACKPORT_LINUX_FIRMWARE_QCOM_PAS_H */
