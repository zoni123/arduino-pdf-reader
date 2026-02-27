#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/wait.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define PDF2TXT "/usr/bin/pdftotext"

int gen_socket()
{
    struct sockaddr_in addr;

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    addr.sin_port = htons(PORT);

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
        char *args[] = {PDF2TXT, argv[1], NULL};
        execve(PDF2TXT, args, NULL);
    } else if (pid < 0) {
        perror("fork");
        exit(-1);
    }

    wait(NULL);
    return open(strcat(strtok(argv[1], "."), ".txt"), O_RDONLY);
}

void write_to_file(int sockfd, char *buffer, int rd_bytes)
{
    int wr_bytes = write(STDOUT_FILENO, buffer, rd_bytes);
    if (wr_bytes != rd_bytes) {
        perror("write");
        close(sockfd);
        exit(-1);
    }
}

int main(int argc, char **argv) {
    int sockfd, fd, rd_bytes;
    char buffer[BUFFER_SIZE];

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return -1;
    }

    // sleep(2);

    fd = open_check(argv);
    sockfd = gen_socket();

    while ((rd_bytes = read(fd, buffer, sizeof(buffer))) > 0) {
        // sendto(sockfd, buffer, strlen(buffer), 0, (struct sockaddr *)&addr, sizeof(addr));
        write_to_file(sockfd, buffer, rd_bytes);
    }

    // usleep(500000);
    close(sockfd);
    close(fd);
    remove(strcat(strtok(argv[1], "."), ".txt"));
    return 0;
}