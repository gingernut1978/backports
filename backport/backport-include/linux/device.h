#ifndef __BACKPORT_DEVICE_H_
#define __BACKPORT_DEVICE_H_
#include_next <linux/device.h>

#ifndef DEVICE_ATTR_ADMIN_RW
#define DEVICE_ATTR_ADMIN_RW(_name) \
	struct device_attribute dev_attr_##_name = __ATTR_RW_MODE(_name, 0600)
#endif

#ifndef DEVICE_ATTR_ADMIN_RO
#define DEVICE_ATTR_ADMIN_RO(_name) \
	struct device_attribute dev_attr_##_name = __ATTR_RO_MODE(_name, 0400)
#endif

#ifndef devm_kmalloc_obj
#define __devm_alloc_objs(DEVM_ALLOC, DEV, GFP, TYPE, COUNT)		\
({									\
	const size_t __obj_size = size_mul(sizeof(TYPE), COUNT);	\
	(TYPE *)DEVM_ALLOC(DEV, __obj_size, GFP);			\
})

#define devm_kmalloc_obj(DEV, VAR_OR_TYPE, ...)				\
	__devm_alloc_objs(devm_kmalloc, DEV, default_gfp(__VA_ARGS__),	\
			  typeof(VAR_OR_TYPE), 1)

#define devm_kmalloc_objs(DEV, VAR_OR_TYPE, COUNT, ...) \
	__devm_alloc_objs(devm_kmalloc, DEV, default_gfp(__VA_ARGS__), \
			  typeof(VAR_OR_TYPE), COUNT)

#define __devm_alloc_flex(DEVM_ALLOC, DEV, GFP, TYPE, FAM, COUNT)	\
({									\
	const size_t __count = (COUNT);					\
	const size_t __obj_size = struct_size_t(TYPE, FAM, __count);	\
	TYPE *__obj_ptr = DEVM_ALLOC(DEV, __obj_size, GFP);		\
	if (__obj_ptr)							\
		__set_flex_counter(__obj_ptr->FAM, __count);		\
	__obj_ptr;							\
})

#define devm_kmalloc_flex(DEV, VAR_OR_TYPE, FAM, COUNT, ...) \
	__devm_alloc_flex(devm_kmalloc, DEV, default_gfp(__VA_ARGS__), \
			  typeof(VAR_OR_TYPE), FAM, COUNT)

/* All devm_kzalloc aliases for devm_kmalloc_(obj|objs|flex). */
#define devm_kzalloc_obj(DEV, P, ...) \
	__devm_alloc_objs(devm_kzalloc, DEV, default_gfp(__VA_ARGS__), typeof(P), 1)
#define devm_kzalloc_objs(DEV, P, COUNT, ...) \
	__devm_alloc_objs(devm_kzalloc, DEV, default_gfp(__VA_ARGS__), \
			  typeof(P), COUNT)
#define devm_kzalloc_flex(DEV, P, FAM, COUNT, ...) \
	__devm_alloc_flex(devm_kzalloc, DEV, default_gfp(__VA_ARGS__), \
			  typeof(P), FAM, COUNT)
#endif /* devm_kmalloc_obj */

#endif /* __BACKPORT_DEVICE_H_ */
