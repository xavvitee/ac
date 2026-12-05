// SPDX-License-Identifier: Dual BSD/GPL
#include <linux/init.h>
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/list.h>
#include <linux/slab.h>
#include <linux/ktime.h>
#include "hello1.h"

MODULE_AUTHOR("Valeriia Honcharova <honcharova.valeriia_io43@edu.kpi.ua>");
MODULE_DESCRIPTION("Hello1 module: list management and print_hello export");
MODULE_LICENSE("Dual BSD/GPL");

struct hello_event {
	struct list_head list;
	ktime_t time_before;
	ktime_t time_after;
};

static LIST_HEAD(event_list);

void print_hello(void)
{
	struct hello_event *event;

	event = kmalloc(sizeof(*event), GFP_KERNEL);
	if (!event)
		return;

	event->time_before = ktime_get();
	pr_info("Hello, world!\n");
	event->time_after = ktime_get();

	list_add_tail(&event->list, &event_list);
}
EXPORT_SYMBOL(print_hello);

static int __init hello1_init(void)
{
	pr_info("hello1 module loaded\n");
	return 0;
}

static void __exit hello1_exit(void)
{
	struct hello_event *event, *tmp;
	s64 delta;

	list_for_each_entry_safe(event, tmp, &event_list, list) {
		delta = ktime_to_ns(ktime_sub(event->time_after,
					      event->time_before));
		pr_info("Print duration: %lld ns\n", delta);
		list_del(&event->list);
		kfree(event);
	}
	pr_info("hello1 module unloaded\n");
}

module_init(hello1_init);
module_exit(hello1_exit);
