/*
============================================================================================
 * Name: 8d.c
 * Author: Devdeep Sarkar
 * Description: Write a separate program using signal system call to catch the following signals.
                d. SIGALRM (use alarm system call)
 * Date: 12 Sept, 2025
=============================================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

void handler(int sig)
{
    printf("SIGALRM received (using alarm())\n");
}

int main()
{
    signal(SIGALRM, handler);
    printf("Setting alarm for 2 seconds...\n");
    alarm(2);
    while (1)
        pause();
    return 0;
}

/*
devdeep@devdeep-VivoBook-ASUSLaptop-X515JA-X515JA:~/software_systems/handsOnList2$ ./8d_exe
    Setting alarm for 2 seconds...
    SIGALRM received (using alarm())
*/