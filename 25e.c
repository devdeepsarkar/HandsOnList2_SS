/*
============================================================================
Name : 25e.c
Author : Devdeep Sarkar
Description : Write a program to create a message queue and print the key and message queue id.
                e. size of the queue
Date: 21st Sept, 2025.
============================================================================
*/

#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        fprintf(stderr, "Usage: %s <msqid>\n", argv[0]);
        exit(1);
    }

    int msqid = atoi(argv[1]);
    struct msqid_ds ds;

    if (msgctl(msqid, IPC_STAT, &ds) == -1)
    {
        perror("msgctl");
        exit(1);
    }

#ifdef __msg_cbytes
    printf("Current bytes: %lu\n", (unsigned long)ds.__msg_cbytes);
#else
    printf("Current bytes: %lu\n", (unsigned long)ds.__msg_cbytes);
#endif

    return 0;
}

/*
devdeep@devdeep-VivoBook-ASUSLaptop-X515JA-X515JA:~/software_systems/handsOnList2$ gcc 25e.c -o 25e_exe

devdeep@devdeep-VivoBook-ASUSLaptop-X515JA-X515JA:~/software_systems/handsOnList2$ ./25e_exe 1
    Current bytes: 0
*/