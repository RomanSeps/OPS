#include <stdio.h>
#include "task3_1.c"

#include <zephyr/kernel.h>

int main(){
	for (int i = 1; i <= COUNTERS; i++) {
		push_counter(&free_counters, i);
	}

	for (int i = 0; i < CUSTOMERS; i++) {
		k_thread_create(&customer_threads[i], customer_stacks[i], SL_STACK_SIZE,
				customer, INT_TO_POINTER(i + 1), NULL, NULL,
				SL_PRIORITY, 0, K_MSEC(i * ARRIVAL_DELAY));
	}

	for (int i = 0; i < CUSTOMERS; i++) {
		k_thread_join(&customer_threads[i], K_FOREVER);
	}
	printf("The bank is closed.\n");
	return 0;
}
