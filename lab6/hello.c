// SPDX-License-Identifier: Dual BSD/GPL
#include <linux/init.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/printk.h>
#include <linux/list.h>
#include <linux/slab.h>
#include <linux/ktime.h>
#include <linux/bug.h>

MODULE_AUTHOR("Valeriia Honcharova <honcharova.valeriia_io43@edu.kpi.ua>");
MODULE_DESCRIPTION("Lab 6 Task 1: BUG_ON and simulated kmalloc failure");
MODULE_LICENSE("Dual BSD/GPL");

static unsigned int count = 1;
module_param(count, uint, 0444);
MODULE_PARM_DESC(count, "Number of times to print Hello, world!");

struct hello_event {
	struct list_head list;
	ktime_t time_before;
	ktime_t time_after;
};

static LIST_HEAD(event_list);

static noinline void add_event_to_list(struct hello_event *event)
{
	event->time_before = ktime_get();
	pr_info("Hello, world!\n");
	event->time_after = ktime_get();
	list_add_tail(&event->list, &event_list);
}

static int __init hello_init(void)
{
	unsigned int i;

	BUG_ON(count > 10);

	for (i = 0; i < count; i++) {
		struct hello_event *event;

		/* Примусова імітація помилки kmalloc() -> 0 на останньому елементі */
		if (count > 1 && i == count - 1)
			event = NULL;
		else
			event = kmalloc(sizeof(*event), GFP_KERNEL);

		add_event_to_list(event);
	}

	return 0;
}

static void __exit hello_exit(void)
{
	struct hello_event *event, *tmp;

	list_for_each_entry_safe(event, tmp, &event_list, list) {
		s64 delta = ktime_to_ns(ktime_sub(event->time_after,
						  event->time_before));
		pr_info("Print duration: %lld ns\n", delta);
		list_del(&event->list);
		kfree(event);
	}
}

module_init(hello_init);
module_exit(hello_exit);
