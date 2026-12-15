#include <stdio.h>
#include "task3_2.c"

#include <zephyr/kernel.h>

int main(){
	k_thread_join(mother_tid, K_FOREVER);
	k_thread_join(daughter_tid, K_FOREVER);
	printf("Done.\n");
	return 0;
}
