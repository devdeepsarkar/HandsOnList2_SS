/*
============================================================================
Name : 31b.c
Author : Devdeep Sarkar
Description : Write a program to create a semaphore and initialize value to the semaphore.
                ii. Create a counting semaphore
Date: 21st Sep, 2025.
============================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>


union semun {
    int val;               
    struct semid_ds *buf;   // buffer for IPC_STAT & IPC_SET
    unsigned short *array;  // array for GETALL & SETALL
    struct seminfo *__buf;  // buffer for IPC_INFO (Linux specific)
};

int main() {
    key_t key;
    int semid;
    union semun semarg;
    int initial_value;

    // resources for counting semaphore
    initial_value = 7; 

   
    key = ftok(".", 'C');
    if (key == -1) {
        perror("ftok failed");
        exit(1);
    }

    // Creating semaphore set
    semid = semget(key, 1, IPC_CREAT | 0666);
    if (semid == -1) {
        perror("semget failed");
        exit(1);
    }

    // Initialising semaphore
    semarg.val = initial_value;
    if (semctl(semid, 0, SETVAL, semarg) == -1) {
        perror("semctl failed");
        exit(EXIT_FAILURE);
    }

    printf("Counting semaphore created successfully!\n");
    printf("Semaphore ID: %d\n", semid);
    printf("Initial value (count): %d\n", semarg.val);

    return 0;
}

/*
devdeep@devdeep-VivoBook-ASUSLaptop-X515JA-X515JA:~/software_systems/handsOnList2$ ./31b_exe
    Counting semaphore created successfully!
    Semaphore ID: 1
    Initial value (count): 7

devdeep@devdeep-VivoBook-ASUSLaptop-X515JA-X515JA:~/software_systems/handsOnList2$ ipcs -s

    ------ Semaphore Arrays --------
    key        semid      owner      perms      nsems     
    0x4205147d 0          devdeep    666        1         
    0x4305147d 1          devdeep    666        1  
 
 */