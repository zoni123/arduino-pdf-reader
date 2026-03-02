#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/wait.h>

#define PORT 8080
#define BUFFER_SIZE 64
#define PDF2TXT "/usr/bin/pdftotext"

int gen_socket(struct sockaddr_in *addr)
{
    memset(addr, 0, sizeof(addr));
    addr->sin_family = AF_INET;
    addr->sin_addr.s_addr = inet_addr("127.0.0.1");
    addr->sin_port = htons(PORT);

    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(-1);
    }
    return sockfd;

}

int open_check(char **argv)
{
    pid_t pid = fork();
    if (pid == 0) {
        char *args[] = {PDF2TXT, "-enc", "UTF-8", argv[1], NULL};
        execve(PDF2TXT, args, NULL);
    } else if (pid < 0) {
        perror("fork");
        exit(-1);
    }

    wait(NULL);
    return open(strcat(strtok(argv[1], "."), ".txt"), O_RDONLY);
}

int write_to_file(char *buffer, int rd_bytes)
{
    int minus_bytes = rd_bytes, new_end = rd_bytes - 1;
    if (isalnum(buffer[rd_bytes - 1])) {
        int new_end = rd_bytes - 1;
        while (new_end > 0 && (isalnum(buffer[new_end - 1]))) {
            new_end--;
        }
        rd_bytes = new_end;
    }

    return minus_bytes - rd_bytes;
}

int main(int argc, char **argv) {
    int sockfd, fd, rd_bytes, pages = 0, currpage = 1;
    char buffer[BUFFER_SIZE], skipchar;
    struct sockaddr_in addr, client;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return -1;
    }

    fd = open_check(argv);
    sockfd = gen_socket(&addr);

    while ((rd_bytes = read(fd, buffer, sizeof(buffer))) > 0) {
        int minus_bytes = write_to_file(buffer, rd_bytes);
        lseek(fd, -minus_bytes, SEEK_CUR);
        pages++;
    }

    lseek(fd, 0, SEEK_SET);
    while ((rd_bytes = read(fd, buffer, sizeof(buffer))) > 0) {
        int minus_bytes = write_to_file(buffer, rd_bytes);
        lseek(fd, -minus_bytes, SEEK_CUR);
        sendto(sockfd, buffer, rd_bytes - minus_bytes, 0, (struct sockaddr *)&addr, sizeof(addr));
        
        usleep(1000000);
        sprintf(buffer, "(%d/%d)", currpage, pages);
        sendto(sockfd, buffer, strlen(buffer), 0, (struct sockaddr *)&addr, sizeof(addr));
        recvfrom(sockfd, &skipchar, 1, 0, (struct sockaddr *)&client, (int *)sizeof(client));
        currpage++;
    }



    close(sockfd);
    close(fd);
    remove(strcat(strtok(argv[1], "."), ".txt"));
    return 0;
}