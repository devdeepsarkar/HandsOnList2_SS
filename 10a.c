/*
======================================================================================================================================================================================
Name: 10a.c
Author: Devdeep Sarkar
Description:Write a separate program using sigaction system call to catch the following signals.
	a. SIGSEGV
Date: 17 Sept, 2025
======================================================================================================================================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

void handler(int sig, siginfo_t *info, void *context) {
    printf("Received SIGSEGV: Segmentation fault at address %p\n", info->si_addr);
    exit(1);
}

int main() {
    struct sigaction sa;
    sa.sa_sigaction = handler;
    sa.sa_flags = SA_SIGINFO;

    if (sigaction(SIGSEGV, &sa, NULL) == -1) {
        perror("sigaction failed");
        exit(EXIT_FAILURE);
    }

    printf("Triggering segmentation fault...\n");
    int *p = NULL;
    *p = 42;   // Causes SIGSEGV

    return 0;
}

/*
devdeep@devdeep-VivoBook-ASUSLaptop-X515JA-X515JA:~/software_systems/handsOnList2$ gcc 10a.c -o 10a_exe

devdeep@devdeep-VivoBook-ASUSLaptop-X515JA-X515JA:~/software_systems/handsOnList2$ ./10a_exe
    Triggering segmentation fault...
    Received SIGSEGV: Segmentation fault at address (nil)
*/