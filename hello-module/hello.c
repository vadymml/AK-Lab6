
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/moduleparam.h>
#include <linux/list.h>
#include <linux/ktime.h>
#include <linux/slab.h>
#include <linux/errno.h>
#include <linux/bug.h>

struct hello_event {
	struct list_head list;
	ktime_t timestamp;
};

static LIST_HEAD(event_list);

static unsigned int count = 1;

module_param(count, uint, 0444);
MODULE_PARM_DESC(count, "Number of Hello, world! messages");

static void free_events(void)
{
	struct hello_event *event;
	struct hello_event *tmp;

	list_for_each_entry_safe(event, tmp, &event_list, list) {
		list_del(&event->list);
		kfree(event);
	}
}

static int __init hello_init(void)
{
	unsigned int i;
	struct hello_event *event;

	BUG_ON(count > 10);

	if (count == 0 || (count >= 5 && count <= 10)) {
		pr_warn("hello: unusual count value: %u\n", count);
	}

	for (i = 0; i < count; i++) {
		if (i == 4) {
			event = NULL;
		} else {
			event = kmalloc(sizeof(*event), GFP_KERNEL);
		}

		if (!event) {
			pr_err("hello: simulated kmalloc failure at message %u\n",
			       i + 1);
			free_events();
			return -ENOMEM;
		}

		event->timestamp = ktime_get();

		list_add_tail(&event->list, &event_list);

		pr_info("Hello, world!\n");
	}

	return 0;
}

static void __exit hello_exit(void)
{
	struct hello_event *event;
	struct hello_event *tmp;

	list_for_each_entry_safe(event, tmp, &event_list, list) {
		pr_info("hello: event time: %lld ns\n",
			(long long)ktime_to_ns(event->timestamp));

		list_del(&event->list);
		kfree(event);
	}
}

module_init(hello_init);
module_exit(hello_exit);

MODULE_LICENSE("Dual BSD/GPL");
MODULE_AUTHOR("Malysh Vadym");
MODULE_DESCRIPTION("Hello world kernel module with BUG_ON and simulated allocation failure");
