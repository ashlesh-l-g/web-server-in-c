#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <sys/socket.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define PORT 9090
#define BUFFER_SIZE 1024

char *parseRoute(const char *route){
    if(strcmp(route, "home") == 0){
        return "static/index.html";
    } else if (strcmp(route, "abc") == 0) {
        return "static/abc.html";
    }

    return "static/notfound.html";
}

void sendHTML(int *sock, const char *file){
    FILE *html = fopen(file,"r");
    if (!html){
       perror("could not open HTML file");
       
       return ;
    }

    char buffer[BUFFER_SIZE] = {0};
    size_t read = 0;

    char *header = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n";
    send(*sock,header,strlen(header),0);

    while ((read = fread(buffer, sizeof(buffer[0]), BUFFER_SIZE,html)) > 0){
        send(*sock, buffer, read, 0);
    }

    fclose(html);
}

int main () {

    int serverSock;

    if ((serverSock = socket(AF_INET, SOCK_STREAM, 0) ) < 0) {
        perror("could no get our server socket fd");

        return -1;
    }

    struct sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(PORT);

    if(bind(serverSock,(struct sockaddr *)&serverAddr, sizeof serverAddr) < 0){
        perror("could not bind to server socket and address");

        return -1;
    }

    if(listen(serverSock,5) < 0){
        perror("could not listen on server socket and ip");

        return -1;
    }

    printf("listining on port %d\n", PORT);

    while(1){
        struct sockaddr_in clientAddr;
        socklen_t clientLen = sizeof clientAddr;
        int *clientSocket = malloc(sizeof(int));

        if((*clientSocket = accept(serverSock, (struct sockaddr *)&clientAddr, &clientLen)) < 0){
            perror("could not accpet clinet");
            continue;
        }

        printf("clinet connected\n");
        char recBuf[BUFFER_SIZE] = {0};
        recv(*clientSocket, recBuf, BUFFER_SIZE , 0);
        //printf("%s\n", recBuf);
        char *token = recBuf + 5;
        char *route = strtok(token, " ");
        sendHTML(clientSocket, parseRoute(route));

        close(*clientSocket);

        printf("client disconnected\n");

        free(clientSocket);
    }
    close(serverSock);

    return 0;
}