#include <linux/hrtimer.h>
#include <linux/module.h>
#include <linux/mutex.h>
#include <linux/spinlock.h>

static int mode = 1;
module_param(mode, int, 0);

static DEFINE_MUTEX(a);
static DEFINE_MUTEX(b);
static DEFINE_SPINLOCK(s);
static struct hrtimer timer;

static enum hrtimer_restart tick(struct hrtimer *t)
{
	spin_lock(&s);          /* 這裡是硬體中斷情境 */
	spin_unlock(&s);
	return HRTIMER_NORESTART;
}

static void abba(void)          /* 同一條執行緒先後用兩種順序拿鎖 */
{
	mutex_lock(&a);
	mutex_lock(&b);
	mutex_unlock(&b);
	mutex_unlock(&a);

	mutex_lock(&b);
	mutex_lock(&a);         /* 不會卡住，但 lockdep 會警告 */
	mutex_unlock(&a);
	mutex_unlock(&b);
}

static int __init demo_init(void)
{
	unsigned long flags;

	hrtimer_init(&timer, CLOCK_MONOTONIC, HRTIMER_MODE_REL);
	timer.function = tick;

	if (mode == 1) {
		abba();
		return 0;
	}
	if (mode == 2) {        /* 錯：沒有關中斷 */
		spin_lock(&s);
		spin_unlock(&s);
	} else {                /* 對：先關中斷再拿鎖 */
		spin_lock_irqsave(&s, flags);
		spin_unlock_irqrestore(&s, flags);
	}
	hrtimer_start(&timer, ms_to_ktime(10), HRTIMER_MODE_REL);
	return 0;
}

static void __exit demo_exit(void)
{
	hrtimer_cancel(&timer);
}

module_init(demo_init);
module_exit(demo_exit);
MODULE_LICENSE("GPL");
