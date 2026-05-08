// sendfile_copy.c -- Zero-copy sendfile loop
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <sys/sendfile.h>
#include <sys/stat.h>

int main() {
    int sv[2];
    if (socketpair(AF_UNIX, SOCK_STREAM, 0, sv) < 0) {
        perror("socketpair"); return 1;
    }

    int fd = open("test_data.bin", O_RDONLY);
    if (fd < 0) {
        perror("open"); return 1;
    }

    struct stat stat_buf;
    fstat(fd, &stat_buf);

    printf("[SENDFILE] PID: %d\n", getpid());
    printf("[SENDFILE] Waiting for go.txt to exist...\n");
    while (access("go.txt", F_OK) == -1) usleep(10000);

    pid_t pid = fork();
    if (pid == 0) {
        close(sv[0]);
        char *buf = malloc(4096);
        while (read(sv[1], buf, 4096) > 0) {}
        free(buf);
        close(sv[1]);
        exit(0);
    } else {
        close(sv[1]);
        off_t offset = 0;
        sendfile(sv[0], fd, &offset, stat_buf.st_size);
        close(sv[0]);
        wait(NULL);
    }

    printf("[SENDFILE] Done.\n");
    close(fd);
    close(sv[0]);
    close(sv[1]);
    return 0;
}
