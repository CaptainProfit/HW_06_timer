#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/stat.h>
#include <linux/init.h>
#include <linux/param.h>
#include <linux/timer.h>
#include <linux/jiffies.h>
#define BUFLEN 1024
static struct timer_list my_timer;
static unsigned int counter = 0;
static unsigned int timeout_jiffies;
static unsigned int start_jiffies;
static unsigned int finish_jiffies;

//---------------------------------------
// Callback
//---------------------------------------
static void my_timer_callback(struct timer_list *timer) {
	counter++;
	pr_info("min=%d: Hello, timer!\n", counter/2);
	if (time_before(jiffies, finish_jiffies)) {
		mod_timer(&my_timer, jiffies + timeout_jiffies);
	}
}

//---------------------------------------
// init
//---------------------------------------
static int __init mod_init(void) {
	unsigned int timeout_ms = (30*1000);
	timeout_jiffies = msecs_to_jiffies(timeout_ms);
	timer_setup(&my_timer, my_timer_callback, 0);
	start_jiffies = jiffies;
	finish_jiffies = start_jiffies + msecs_to_jiffies(300*1000);
	mod_timer(&my_timer, jiffies + timeout_jiffies);
	pr_info("loaded\n");
	return 0;
}
module_init(mod_init);

//---------------------------------------
// exit
//---------------------------------------
static void __exit mod_exit(void) {
	del_timer_sync(&my_timer);
	pr_info("unloaded\n");
}
module_exit(mod_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Kesha");
MODULE_DESCRIPTION("An example of using timers");
