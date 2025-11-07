/*
============================================================================================
 * Name: 7.c
 * Author: Devdeep Sarkar
 * Description: Write a simple program to print the created thread ids.
 * Date: 12 Sept, 2025
=============================================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

void *thread_func(void *arg)
{
	pthread_t thread_id = pthread_self();
	printf("Thread %s has ID: %lu\n", (char *)arg, thread_id);
	pthread_exit(NULL);
}

int main()
{
	pthread_t T1, T2, T3;

	pthread_create(&T1, NULL, thread_func, "Thread-1");
	pthread_create(&T2, NULL, thread_func, "Thread-2");
	pthread_create(&T3, NULL, thread_func, "Thread-3");

	pthread_join(T1, NULL);
	pthread_join(T2, NULL);
	pthread_join(T3, NULL);
	printf("All thread completed");

	return 0;
}

/*
devdeep@devdeep-VivoBook-ASUSLaptop-X515JA-X515JA:~/software_systems/handsOnList2$ ./7_exe
	Thread Thread-1 has ID: 125693534926528
	Thread Thread-3 has ID: 125693518141120
	Thread Thread-2 has ID: 125693526533824
*/
