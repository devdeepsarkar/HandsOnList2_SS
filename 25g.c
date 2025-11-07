/*
============================================================================
Name : 25g.c
Author : Devdeep Sarkar
Description : Write a program to create a message queue and print the key and message queue id.
                g. maximum number of bytes allowed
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

    printf("Maximum bytes allowed: %lu\n", (unsigned long)ds.msg_qbytes);
    return 0;
}

/*
devdeep@devdeep-VivoBook-ASUSLaptop-X515JA-X515JA:~/software_systems/handsOnList2$ ./25g_exe 1
    Maximum bytes allowed: 16384
*/