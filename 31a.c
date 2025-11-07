/*
============================================================================
Name : 31a.c
Author : Devdeep Sarkar
Description : Write a program to create a semaphore and initialize value to the semaphore.
                i. Create a binary semaphore
Date: 21st Sep, 2025.
============================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>


union semun
{
	int val;
	struct semid_ds *buf; // Buffer for IPC_STAT & IPC_SET
	unsigned short *array;  //array for GETALL & SETALL
	struct seminfo *__buf; //buffer for IPC_INFO
};

int main()
{
	key_t sem_key;
	int sem_id;
	union semun sem_arg;

	sem_key = ftok(".", 'B');
	if(sem_key == -1)
	{
		perror("ftok Failed");
		exit(EXIT_FAILURE);
	}

	//creating semaphore set
	sem_id = semget(sem_key, 1 ,IPC_CREAT | 0666);
	if(sem_id == -1)
	{
		perror("segmet failed");
		exit(EXIT_FAILURE);
	}

	//Initialising semaphore
	sem_arg.val = 1;
	if(semctl(sem_id, 0 , SETVAL, sem_arg) == -1)	  
               	{ 
			  perror("semctl failed");
			  exit(EXIT_FAILURE);
	        }
	printf("Binary semaphore created Succesfully!\n");
	printf("Semaphore ID: %d\n", sem_id);
	printf("Initial Value: %d\n", sem_arg.val);

	return  0;
}


/*
devdeep@devdeep-VivoBook-ASUSLaptop-X515JA-X515JA:~/software_systems/handsOnList2$ gcc 31a.c -o 31a_exe

devdeep@devdeep-VivoBook-ASUSLaptop-X515JA-X515JA:~/software_systems/handsOnList2$ ./31a_exe
	Binary semaphore created Succesfully!
	Semaphore ID: 0
	Initial Value: 1

devdeep@devdeep-VivoBook-ASUSLaptop-X515JA-X515JA:~/software_systems/handsOnList2$ ipcs -s

	------ Semaphore Arrays --------
	key        semid      owner      perms      nsems     
	0x4205147d 0          devdeep    666        1         
*/

