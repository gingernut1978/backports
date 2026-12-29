#ifndef __BACKPORT_LINUX_DEVICE_ID_MHI_H
#define __BACKPORT_LINUX_DEVICE_ID_MHI_H
#include <linux/version.h>

#if LINUX_VERSION_IS_LESS(7,2,0)
#include <linux/mod_devicetable.h>
#else
#include_next <linux/device-id/mhi.h>
#endif

#endif /* __BACKPORT_LINUX_DEVICE_ID_MHI_H */
