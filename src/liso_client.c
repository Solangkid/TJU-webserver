/******************************************************************************
 * echo_client.c                                                               *
 *                                                                             *
 * Description: This file contains the C source code for an echo client.  The  *
 *              client connects to an arbitrary <host,port> and sends input    *
 *              from stdin.                                                    *
 *                                                                             *
 * Authors: Athula Balachandran <abalacha@cs.cmu.edu>,                         *
 *          Wolf Richter <wolf@cs.cmu.edu>                                     *
 *                                                                             *
 *******************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netdb.h>
#include <netinet/in.h>
#include <netinet/ip.h>

#define ECHO_PORT 9999
#define BUF_SIZE 9999

int main(int argc, char *argv[])
{
    /*
    if (argc != 4)
    {
        fprintf(stderr, "usage: %s <server-ip> <port>",argv[0]);
        return EXIT_FAILURE;
    }
*/
    char buf[BUF_SIZE];

    int status, sock;
    struct addrinfo hints;
    memset(&hints, 0, sizeof(struct addrinfo));
    struct addrinfo *servinfo;       // will point to the results
    hints.ai_family = AF_INET;       // IPv4
    hints.ai_socktype = SOCK_STREAM; // TCP stream sockets
    hints.ai_flags = AI_PASSIVE;     // fill in my IP for me

    // sever address
    if ((status = getaddrinfo(argv[1], argv[2], &hints, &servinfo)) != 0)
    {
        fprintf(stderr, "getaddrinfo error: %s \n", gai_strerror(status));
        return EXIT_FAILURE;
    }

    if ((sock = socket(servinfo->ai_family, servinfo->ai_socktype, servinfo->ai_protocol)) == -1)
    {
        fprintf(stderr, "Socket failed");
        return EXIT_FAILURE;
    }

    if (connect(sock, servinfo->ai_addr, servinfo->ai_addrlen) == -1)
    {
        fprintf(stderr, "Connect");
        return EXIT_FAILURE;
    }
    char msg[BUF_SIZE];
    // char msg[BUF_SIZE]="GET / HTTP/1.1\r\nUser-Agent: 44111111111111111111111111111111111111111111111111UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\nUser-Agent: 441UserAgent/1.0.0\r\n\r\n";
    // char msg[BUF_SIZE]="GET / HTTP/1.1\r\nUser-Agent: 441UserAgent/1.0.0\r\n\r\n";
    // fgets(msg, BUF_SIZE, stdin);

    char PATH[400];
    memset(PATH, 0, 400);
    strcpy(PATH, argv[3]);
    FILE *pfile = fopen(PATH, "r");
    fseek(pfile, 0, SEEK_END);
    int length = ftell(pfile);
    rewind(pfile);
    length = fread(msg, 1, length, pfile);
    msg[length] = '\0';
    fclose(pfile);

    int bytes_received;
    fprintf(stdout, "Sending %s", msg);
    send(sock, msg, strlen(msg), 0);
    while (1)
    {
        if ((bytes_received = recv(sock, buf, BUF_SIZE, 0)) > 1)
        {
            buf[bytes_received] = '\0';
            fprintf(stdout, "Received %s", buf);
        }
    }

    freeaddrinfo(servinfo);
    close(sock);
    return EXIT_SUCCESS;
}