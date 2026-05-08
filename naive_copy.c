// naive_copy.c -- Baseline read/write loop
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/socket.h>

#define CHUNK_SIZE 4096

int main() {
    int sv[2];
    if (socketpair(AF_UNIX, SOCK_STREAM, 0, sv) < 0) {
        perror("socketpair"); return 1;
    }

    int fd = open("test_data.bin", O_RDONLY);
    if (fd < 0) {
        perror("open"); return 1;
    }

    printf("[NAIVE] PID: %d\n", getpid());
    printf("[NAIVE] Waiting for go.txt to exist...\n");
    while (access("go.txt", F_OK) == -1) usleep(10000);

    char *buf = malloc(CHUNK_SIZE);
    
    pid_t pid = fork();
    if (pid == 0) {
        close(sv[0]);
        while (read(sv[1], buf, CHUNK_SIZE) > 0) {}
        close(sv[1]);
        exit(0);
    } else {
        close(sv[1]);
        int n;
        while ((n = read(fd, buf, CHUNK_SIZE)) > 0) {
            write(sv[0], buf, n);
        }
        close(sv[0]);
        wait(NULL);
    }

    printf("[NAIVE] Done.\n");
    close(fd);
    close(sv[0]);
    close(sv[1]);
    free(buf);
    return 0;
}
