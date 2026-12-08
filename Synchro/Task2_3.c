#include <stdio.h>
#include <zephyr/kernel.h>

#define SL_STACK_SIZE 1024
#define SL_PRIORITY 5

#define OPERATIONS 1000
#define AMOUNT 100

#define SIMULATE_INTERRUPT 1

long balance = 0;

K_MUTEX_DEFINE(account_mutex);

void change_balance(long amount){
	k_mutex_lock(&account_mutex, K_FOREVER);
	long current = balance;		

#if SIMULATE_INTERRUPT
	k_yield();		
#endif

	balance = current + amount;	

	k_mutex_unlock(&account_mutex);
}

void mother(void *p1, void *p2, void *p3){
	for (int i = 0; i < OPERATIONS; i++) {
		change_balance(AMOUNT);
	}
}

void daughter(void *p1, void *p2, void *p3){
	for (int i = 0; i < OPERATIONS; i++) {
		change_balance(-AMOUNT);
	}
}

K_THREAD_DEFINE(mother_tid, SL_STACK_SIZE, mother, NULL, NULL, NULL, SL_PRIORITY, 0, 0);
K_THREAD_DEFINE(daughter_tid, SL_STACK_SIZE, daughter, NULL, NULL, NULL, SL_PRIORITY, 0, 0);

