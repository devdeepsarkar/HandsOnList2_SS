/*
============================================================================================
 * Name: 4.c
 * Author: Devdeep Sarkar
 * Description: Write a program to measure how much time is taken to execute 100 getppid() system call. Use time stamp counter.
 * Date: 11 Sept, 2025
=============================================================================================
*/

#include <stdio.h>
#include <unistd.h>
#include <x86intrin.h> //for rdtsc(): read time stamp couter

int main()
{
	unsigned long long start_cycle, end_cycle;
	pid_t ppid;

	unsigned int aux; // serialize to avoid out of order execution

	// start timestamp
	start_cycle = __rdtsc();

	for (int i = 0; i < 100; i++)
	{
		getppid();
	}

	// end timestamp
	end_cycle = __rdtsc();

	unsigned long long Total_cycle = end_cycle - start_cycle;
	printf("Total time required to Execute 100 getppid() calls: %llu\n", Total_cycle);

	printf("Average cycle required for every getppid() call: %llu\n", Total_cycle / 100);
}

/*
devdeep@devdeep-VivoBook-ASUSLaptop-X515JA-X515JA:~/software_systems/handsOnList2$ ./4_exe
	Total time required to Execute 100 getppid() calls: 77977
	Average cycle required for every getppid() call: 779
*/
