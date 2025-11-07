/*
======================================================================================================================================================================================
Name: 10b.c
Author: Devdeep Sarkar
Description:Write a separate program using sigaction system call to catch the following signals.
	b. SIGINT
Date: 17 Sept, 2025
======================================================================================================================================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

void handler(int sig, siginfo_t *info, void *context) {
    printf("Received SIGINT (Ctrl+C). Exiting safely. \n");
    exit(EXIT_SUCCESS);
}

int main() {
    struct sigaction sa;
    sa.sa_sigaction = handler;
    sa.sa_flags = SA_SIGINFO;

    if (sigaction(SIGINT, &sa, NULL) == -1) {
        perror("sigaction failed");
        exit(EXIT_FAILURE);
    }

   printf("Press Ctrl+C to trigger SIGINT\n");
   while(1)
   {
           sleep(2);
   }

    return 0;
}

/*
devdeep@devdeep-VivoBook-ASUSLaptop-X515JA-X515JA:~/software_systems/handsOnList2$ gcc 10b.c -o 10b_exe

devdeep@devdeep-VivoBook-ASUSLaptop-X515JA-X515JA:~/software_systems/handsOnList2$ ./10b_exe
    Press Ctrl+C to trigger SIGINT
    ^C
    Received SIGINT (Ctrl+C). Exiting safely. 
*/