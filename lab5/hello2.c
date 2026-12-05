// SPDX-License-Identifier: Dual BSD/GPL
#include <linux/init.h>
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/moduleparam.h>
#include <linux/errno.h>
#include "hello1.h"

MODULE_AUTHOR("Valeriia Honcharova <honcharova.valeriia_io43@edu.kpi.ua>");
MODULE_DESCRIPTION("Hello2 module: parameter handling and calling print_hello");
MODULE_LICENSE("Dual BSD/GPL");

static unsigned int count = 1;
module_param(count, uint, 0444);
MODULE_PARM_DESC(count, "Number of times to call print_hello() (default=1)");

static int __init hello2_init(void)
{
	unsigned int i;

	if (count == 0 || (count >= 5 && count <= 10)) {
		pr_warn("Warning: count parameter is %u (0 or between 5 and 10)\n",
			count);
	} else if (count > 10) {
		pr_err("Error: count parameter %u is greater than 10\n", count);
		return -EINVAL;
	}

	for (i = 0; i < count; i++)
		print_hello();

	pr_info("hello2 module loaded (count=%u)\n", count);
	return 0;
}

static void __exit hello2_exit(void)
{
	pr_info("hello2 module unloaded\n");
}

module_init(hello2_init);
module_exit(hello2_exit);
