/*
============================================================================
Name : 30a.c
Author : Devdeep Sarkar
Description : Write a program to create a shared memory.
                a. Write some data to the shared memory
Date: 21th Sep, 2025.
============================================================================
*/

#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <stdio.h>

int main()
{
    key_t key = 5678;
    int shmid = shmget(key, 1024, IPC_CREAT | 0666);

    char *data = shmat(shmid, (void *)0, 0);
    printf("Enter text to put in shared memory: ");
    scanf("%[^\n]s", data);

    printf("Write successful\n");
    return (0);
}

/*
devdeep@devdeep-VivoBook-ASUSLaptop-X515JA-X515JA:~/software_systems/handsOnList2$ ./30a_exe
    Enter text to put in shared memory: Hello
    Write successful
*/