#include <stdio.h>
#include <zephyr/kernel.h>

#define SL_STACK_SIZE 1024
#define SL_PRIORITY 5

#define OPERATIONS 1000
#define AMOUNT 100

#define SIMULATE_INTERRUPT 1

atomic_t balance = ATOMIC_INIT(0);

void change_balance(long amount)
{
	atomic_add(&balance, amount);

#if SIMULATE_INTERRUPT
	k_yield();
#endif
}

void mother(void *p1, void *p2, void *p3)
{
	for (int i = 0; i < OPERATIONS; i++) {
		change_balance(AMOUNT);
	}
}

void daughter(void *p1, void *p2, void *p3)
{
	for (int i = 0; i < OPERATIONS; i++) {
		change_balance(-AMOUNT);
	}
}

K_THREAD_DEFINE(mother_tid, SL_STACK_SIZE, mother, NULL, NULL, NULL, SL_PRIORITY, 0, 0);
K_THREAD_DEFINE(daughter_tid, SL_STACK_SIZE, daughter, NULL, NULL, NULL, SL_PRIORITY, 0, 0);

int main(void)
{
	k_thread_join(mother_tid, K_FOREVER);
	k_thread_join(daughter_tid, K_FOREVER);

	printf("Mother deposited %d CZK, daughter withdrew %d CZK.\n",
	       OPERATIONS * AMOUNT, OPERATIONS * AMOUNT);
	printf("Balance: %ld CZK (expected 0 CZK)\n", (long)atomic_get(&balance));
	return 0;
}
