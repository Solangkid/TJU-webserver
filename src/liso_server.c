/******************************************************************************
 * echo_server.c                                                               *
 *                                                                             *
 * Description: This file contains the C source code for an echo server.  The  *
 *              server runs on a hard-coded port and simply write back anything*
 *              sent to it by connected clients.  It does not support          *
 *              concurrent clients.                                            *
 *                                                                             *
 * Authors: Athula Balachandran <abalacha@cs.cmu.edu>,                         *
 *          Wolf Richter <wolf@cs.cmu.edu>                                     *
 *                                                                             *
 *******************************************************************************/

#include <netinet/in.h>
#include <netinet/ip.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
//1
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include "parse.h"
#include "respond.h"
#include "log.h"

#define ECHO_PORT 9999
#define BUF_SIZE 9999

char PATH0[4196];
char PATH[4196] = "./static_site";

int close_socket(int sock)
{
    if (close(sock))
    {
        fprintf(stderr, "Failed closing socket.\n");
        // LOG_INFO()
        return 1;
    }

    return 0;
}

int main(int argc, char *argv[])
{
    LOG_SetPrintLogPlaceFlag(1);
    LOG_Init("run", 8000);
    int sock = 0, client_sock = 0;
    ssize_t readret;
    socklen_t cli_size;
    struct sockaddr_in addr, cli_addr;
    char buf[BUF_SIZE];
    char log[4096];
    memset(log, 0, 4096);

    fprintf(stdout, "----- Echo Server -----\n");
    /* all networked programs must create a socket */
    if ((sock = socket(PF_INET, SOCK_STREAM, 0)) == -1)
    {
        LOG_ERR("%s", "Failed creating socket.\n");
        return EXIT_FAILURE;
    }

    addr.sin_family = AF_INET;         // IPv4
    addr.sin_port = htons(ECHO_PORT);  // port
    addr.sin_addr.s_addr = INADDR_ANY; // ip =0.0.0.0

    /* servers bind sockets to ports---notify the OS they accept connections */
    if (bind(sock, (struct sockaddr *)&addr, sizeof(addr)))
    {
        close_socket(sock);
        LOG_ERR("%s", "Failed binding socket.");
        return EXIT_FAILURE;
    }

    if (listen(sock, 5))
    {
        close_socket(sock);
        LOG_ERR("%s", "Error listening on socket.");
        return EXIT_FAILURE;
    }

    /* finally, loop waiting for input and then write it back */
    while (1)
    {
        cli_size = sizeof(cli_addr);
        // client addr
        if ((client_sock = accept(sock, (struct sockaddr *)&cli_addr,
                                  &cli_size)) == -1)
        {
            close(sock);
            LOG_ERR("%s", "Error accepting connection.");
            return EXIT_FAILURE;
        }

        readret = 0;
        memset(buf, 0, BUF_SIZE);
        // Respond *respond = init_respond();
        while ((readret = recv(client_sock, buf, BUF_SIZE, 0)) >= 1)
        {
            // free_respond(respond);
            Respond *respond = init_respond();
            Request *request = parse(buf, readret, client_sock);
            if (request == NULL)
            {
                respond_400(respond);
                respond2buf(respond, buf);
                send(client_sock, buf, strlen(buf), 0);
                LOG_PRINT(LOG_ERROR, " [client %d]\r\n\t[400 Bad request] The response content could not be parsed correctly", client_sock);
                LOG_Destroy();
                memset(buf, 0, BUF_SIZE);
                free_respond(respond);
                continue;
            }
            if (match_version(request->http_version))
            {
                respond_505(respond);
                respond2buf(respond, buf);
                send(client_sock, buf, strlen(buf), 0);
                LOG_PRINT(LOG_ERROR, " [client %d]\r\n\t[505 HTTP Version not supported] The currently entered protocol is %s, not HTTP/1.1", client_sock, request->http_version);
                LOG_Destroy();
                memset(buf, 0, BUF_SIZE);
                free_request(request);
                free_respond(respond);
                continue;
            }

            strcpy(PATH0, PATH);
            if (strcmp(request->http_uri, "/") == 0)
            {
                memset(request->http_uri, 0, 4096);
                strcpy(request->http_uri, "/index.html");
            }
            strcat(PATH0, request->http_uri);

            int plan = process_method(request->http_method);
            switch (plan)
            {
            case STATE_UNKNOW:
            {
                respond_501(respond);
                respond2buf(respond, buf);
                send(client_sock, buf, strlen(buf), 0);
                LOG_PRINT(LOG_ERROR, " [client %d]\r\n\t[501 Not Implemented] The currently entered request is %s, not yet implemented", client_sock, request->http_method);
                LOG_Destroy();
                free_request(request);
                free_respond(respond);
                break;
            }
            case STATE_GET:
            {
                if (file_status(PATH0,client_sock))
                {
                    respond_404(respond);
                    respond2buf(respond, buf);
                    send(client_sock, buf, strlen(buf), 0);
                    free_request(request);
                    free_respond(respond);
                    break;
                }
                respond_GET_200(respond, PATH0);
                respond2buf(respond, buf);
                send(client_sock, buf, strlen(buf), 0);
                LOG_PRINT(LOG_ACTION, " [client %d] request: [%s %s %s] respond: [HTTP/1.1 200 OK] %d", client_sock, request->http_method,request->http_uri,request->http_version,respond->content_length);
                LOG_Destroy();
                free_request(request);
                free_respond(respond);
                break;
            }
            case STATE_HEAD:
            {
                if (file_status(PATH0,client_sock))
                {
                    respond_404(respond);
                    respond2buf(respond, buf);
                    send(client_sock, buf, strlen(buf), 0);
                    free_request(request);
                    free_respond(respond);
                    break;
                }
                respond_HEAD_200(respond, PATH0);
                respond2buf(respond, buf);
                send(client_sock, buf, strlen(buf), 0);
                LOG_PRINT(LOG_ACTION, " [client %d] request: [%s %s %s] respond: [HTTP/1.1 200 OK] %d", client_sock, request->http_method,request->http_uri,request->http_version,respond->content_length);
                LOG_Destroy();
                free_request(request);
                free_respond(respond);
                break;
            }
            case STATE_POST:
            {
                ssize_t sendret = send(client_sock, buf, readret, 0);
                if (sendret != readret)
                {
                    close_socket(client_sock);
                    close_socket(sock);
                    LOG_ERR("%s", "Error sending to client.");
                    return EXIT_FAILURE;
                }
                free_request(request);
                //free_respond(respond);
                break;
            }
            default:{
                free_request(request);
                free_respond(respond);
                break;
            }
            }
            memset(buf, 0, BUF_SIZE);
        }

        if (readret == -1)
        {
            close_socket(client_sock);
            close_socket(sock);
            LOG_ERR("%s", "Error reading from client socket.");
            return EXIT_FAILURE;
        }

        if (close_socket(client_sock))
        {
            close_socket(sock);
            LOG_ERR("%s", "Error closing client socket.");
            return EXIT_FAILURE;
        }
    }

    close_socket(sock);

    return EXIT_SUCCESS;
}
