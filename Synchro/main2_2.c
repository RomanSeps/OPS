#include <stdio.h>
#include "task2_2.c"

#include <zephyr/kernel.h>

int main(){
	k_thread_join(mother_tid, K_FOREVER);
	k_thread_join(daughter_tid, K_FOREVER);
	printf("All visits finished.");
	return 0;
}
