/*
============================================================================
Name : 33_client.c
Author : Devdeep Sarkar
Description : Write a program to communicate between two machines using socket.
Date: 21st Sept, 2025.
============================================================================
*/

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

int main()
{
    struct sockaddr_in serv;
    int sd;

    sd = socket(AF_INET, SOCK_STREAM, 0);
    serv.sin_family = AF_INET;
    serv.sin_addr.s_addr = inet_addr("127.0.0.1");
    serv.sin_port = htons(5000);

    connect(sd, (struct sockaddr *)&serv, sizeof(serv));
    
    // read/write
    char buf[100];
    int ret;
    write(1, "Sending message to server...\n", sizeof("Sending message to server...\n"));
    write(sd, "Message From client\n", sizeof("Message From client\n"));
    write(1, "Sent!\nPress return key to read...\n", sizeof("Sent!\nPress return key to read...\n"));
    getchar();
    ret = read(sd, buf, sizeof(buf));
    write(1, buf, ret);
    
    close(sd);

    return (0);
}

/*
Terminal 1:
    devdeep@devdeep-VivoBook-ASUSLaptop-X515JA-X515JA:~/software_systems/handsOnList2$ ./33_server


Terminal 2:
    devdeep@devdeep-VivoBook-ASUSLaptop-X515JA-X515JA:~/software_systems/handsOnList2$ ./33_client
        Sending message to server...
        Sent!
        Press return key to read...

Terminal 1:
        Message From client

Terminal 2:
        Message From server

*/
