#include <stdio.h>
#include "task2_3.c"

#include <zephyr/kernel.h>

int main(){
	k_thread_join(mother_tid, K_FOREVER);
	k_thread_join(daughter_tid, K_FOREVER);
	printf("Mother deposited %d CZK, daughter withdrew %d CZK.\n", OPERATIONS * AMOUNT, OPERATIONS * AMOUNT);
	printf("Balance: %ld CZK (expected 0 CZK)\n", balance);
	return 0;
}
