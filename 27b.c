/*
============================================================================
Name : 27b.c
Author : Devdeep Sarkar
Description : Write a program to receive messages from the message queue.
                b. with IPC_NOWAIT as a flag
Date: 21th Sept, 2025.
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <string.h>
#include <errno.h>

#define MAX_TEXT 512

struct msg_buffer
{
    long msg_type;
    char msg_text[MAX_TEXT];
};

int main()
{
    key_t key;
    int msgid;
    struct msg_buffer msg;

    key = ftok("27_file.txt", 65);

    msgid = msgget(key, 0666 | IPC_CREAT);

    if (msgrcv(msgid, &msg, sizeof(msg.msg_text), 1, IPC_NOWAIT) == -1)
    {
        if (errno == ENOMSG)
            printf("No message available (non-blocking)\n");
        else
        {
            perror("msgrcv");
            exit(1);
        }
    }
    else
    {
        printf("Received (non-blocking): %s\n", msg.msg_text);
    }

    return 0;
}

/*
Terminal 1:
    devdeep@devdeep-VivoBook-ASUSLaptop-X515JA-X515JA:~/software_systems/handsOnList2$ ./sender
        Enter message: Hello ubuntu
        Message sent successfully.

Terminal 2:
    devdeep@devdeep-VivoBook-ASUSLaptop-X515JA-X515JA:~/software_systems/handsOnList2$ ./27b_exe
        No message available (non-blocking)

    devdeep@devdeep-VivoBook-ASUSLaptop-X515JA-X515JA:~/software_systems/handsOnList2$ ./27b_exe
        Received (non-blocking): Hello ubuntu

*/