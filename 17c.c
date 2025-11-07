/*
============================================================================================
 * Name: 17c.c 
 * Author: Devdeep Sarkar
 * Description: Write a program to execute ls -l | wc.
		c. use fcntl
 * Date: 21st Sept, 2025
=============================================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

int main() {
    int fd[2];
    pid_t pid;

    pipe(fd);

    pid = fork();

    if (pid == 0) {
        close(fd[0]);
	close(1);
        fcntl(fd[1], F_DUPFD, 1);
        close(fd[1]);
        execlp("ls", "ls", "-l", NULL);
        exit(1);
    } 
    else {
        close(fd[1]);
	close(0);
        fcntl(fd[0], F_DUPFD, 0);
        close(fd[0]);
        execlp("wc", "wc", NULL);
        exit(1);
    }
}

/*
devdeep@devdeep-VivoBook-ASUSLaptop-X515JA-X515JA:~/software_systems/handsOnList2$ ./17c_exe
     12     101     606
*/
