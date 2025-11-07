/*
============================================================================================
 * Name: 1c.c
 * Author: Devdeep Sarkar
 * Description: Write a separate program (for each time domain) to set a interval timer in 10sec and
10micro second
        c. ITIMER_PROF
 * Date: 11 Sept, 2025
=============================================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/time.h>

void handler(int signum)
{
        printf(" ITIMER_PROF: Time expired for SIGPROF \n");
}

int main()
{
        struct itimerval Proftime;

        signal(SIGPROF, handler);

        // timer value for first 10 sec and 10 microsec
        Proftime.it_value.tv_sec = 10;
        Proftime.it_value.tv_usec = 10;

        // Repeating after every 10 sec and 10 microsec
        Proftime.it_interval.tv_sec = 10;
        Proftime.it_interval.tv_usec = 10;

        // Setting the start timer
        setitimer(ITIMER_PROF, &Proftime, NULL);

        printf("waiting for the ITIMER_PROF....\n");
        while (1)
        {
                for (volatile int i = 1; i < 1000000; i++);
                write(STDOUT_FILENO, " ", 0);
        }

        return 0;
}

/*
devdeep@devdeep-VivoBook-ASUSLaptop-X515JA-X515JA:~/software_systems/handsOnList2$ ./1c_exe
        waiting for the ITIMER_PROF....
        ITIMER_PROF: Time expired for SIGPROF
        ITIMER_PROF: Time expired for SIGPROF
        ITIMER_PROF: Time expired for SIGPROF
        ITIMER_PROF: Time expired for SIGPROF
        ITIMER_PROF: Time expired for SIGPROF
        ITIMER_PROF: Time expired for SIGPROF
        ITIMER_PROF: Time expired for SIGPROF
        ITIMER_PROF: Time expired for SIGPROF
        ITIMER_PROF: Time expired for SIGPROF
        ITIMER_PROF: Time expired for SIGPROF
^C
 */
