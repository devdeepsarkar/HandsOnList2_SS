/*
======================================================================================================================================================================================
Name: 10c.c
Author: Devdeep Sarkar
Description:Write a separate program using sigaction system call to catch the following signals.
	c. SIGFPE
Date: 17 Sept, 2025
======================================================================================================================================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

void handler(int sig, siginfo_t *info, void *context) {
    printf("Received SIGFPE: Arithmetic error (divided by zero)\n");
    exit(EXIT_FAILURE);
}

int main() {
    struct sigaction sa;
    sa.sa_sigaction = handler;
    sa.sa_flags = SA_SIGINFO;

    if (sigaction(SIGFPE, &sa, NULL) == -1) {
        perror("sigaction failed");
        exit(EXIT_FAILURE);
    }

   printf("Triggering divide by zero...\n");
    int x = 1/0;

    return 0;
}

/*
devdeep@devdeep-VivoBook-ASUSLaptop-X515JA-X515JA:~/software_systems/handsOnList2$ ./10c_exe
    Triggering divide by zero...
    Received SIGFPE: Arithmetic error (divided by zero)
*/