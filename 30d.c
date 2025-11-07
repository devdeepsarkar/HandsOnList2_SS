/*
============================================================================
Name : 30d.c
Author : Devdeep Sarkar
Description : Write a program to create a shared memory.
            d. Remove the shared memory
Date: 21th Sep, 2025.
============================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>

int main()
{
    key_t key = 5678;
    int shmid;

    // Get the shared memory segment
    shmid = shmget(key, 1024, 0666);

    if (shmctl(shmid, IPC_RMID, NULL) == -1)
    {
        printf("Delete UnSuccessfully");
    }
    else
    {
        printf("Delete Successfully");
    }
    return 0;
}

/*
devdeep@devdeep-VivoBook-ASUSLaptop-X515JA-X515JA:~/software_systems/handsOnList2$ ./30a_exe
        Enter text to put in shared memory: Hello World
        Write successful

devdeep@devdeep-VivoBook-ASUSLaptop-X515JA-X515JA:~/software_systems/handsOnList2$ ipcs -m

        ------ Shared Memory Segments --------
        key        shmid      owner      perms      bytes      nattch     status      
        0x00000000 8          devdeep    600        16777216   2          dest         
        0x0000162e 9          devdeep    666        1024       0                       

devdeep@devdeep-VivoBook-ASUSLaptop-X515JA-X515JA:~/software_systems/handsOnList2$ ./30d_exe
        Delete Successfully

devdeep@devdeep-VivoBook-ASUSLaptop-X515JA-X515JA:~/software_systems/handsOnList2$ ipcs -m

        ------ Shared Memory Segments --------
        key        shmid      owner      perms      bytes      nattch     status      
        0x00000000 8          devdeep    600        16777216   2          dest         
*/
