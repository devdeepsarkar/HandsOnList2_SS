/*
============================================================================================
 * Name: 19.c 
 * Author: Devdeep Sarkar
 * Description:Create a FIFO file by
		a. mknod command
		b. mkfifo command
		c. use strace command to find out, which command (mknod or mkfifo) is better.
		d. mknod system call
		e. mkfifo library function
 * Date: 21st Sept, 2025
=============================================================================================
*/


#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

int main(){
	mknod("myfifo19_5", S_IFIFO | 0666, 0);
	printf("Fifo created using mknod\n");

	mkfifo("myfifo19_6", 0666);
	printf("fifo created using mkfifo\n");

	return 0;
}



/*
devdeep@devdeep-VivoBook-ASUSLaptop-X515JA-X515JA:~/software_systems/handsOnList2$ mknod myfifo19_mknod p

devdeep@devdeep-VivoBook-ASUSLaptop-X515JA-X515JA:~/software_systems/handsOnList2$ mkfifo myfifo19_mkfifo

devdeep@devdeep-VivoBook-ASUSLaptop-X515JA-X515JA:~/software_systems/handsOnList2$ strace -o mknod_trace.txt mknod myfifo19_3 p

devdeep@devdeep-VivoBook-ASUSLaptop-X515JA-X515JA:~/software_systems/handsOnList2$ strace -o mkfifo_trace.txt mkfifo myfifo19_4
*/

/*
devdeep@devdeep-VivoBook-ASUSLaptop-X515JA-X515JA:~/software_systems/handsOnList2$ grep mknod mknod_trace.txt
	execve("/usr/bin/mknod", ["mknod", "myfifo19_3", "p"], 0x7ffc6b9d5f70 /* 49 vars *//*) = 0
	mknodat(AT_FDCWD, "myfifo19_3", S_IFIFO|0666) = 0
*/
/*
devdeep@devdeep-VivoBook-ASUSLaptop-X515JA-X515JA:~/software_systems/handsOnList2$ grep mkfifo mkfifo_trace.txt
	execve("/usr/bin/mkfifo", ["mkfifo", "myfifo19_4"], 0x7ffdd121bd68*/ /* 49 vars *//*) = 0
*/

/*
devdeep@devdeep-VivoBook-ASUSLaptop-X515JA-X515JA:~/software_systems/handsOnList2$ ./19_exe
	Fifo created using mknod
	fifo created using mkfifo
*/

