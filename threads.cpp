#include<errno.h>
#include<fcntl.h>
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>

int main() {
    int fd = open("foo.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
        printf("Error Number %d\n", errno);
        perror("open");
        return 1;
    }
    const char* contenido = "Archivo modificado\n";
    size_t len = strlen(contenido);
    ssize_t bytes = write(fd, contenido, len);
    if (bytes == -1) {
        printf("Error Number %d\n", errno);
        perror("write");
        close(fd);
        return 1;
    }
    if ((size_t)bytes != len) {
        fprintf(stderr, "write: se escribieron %zd de %zu bytes\n", bytes, len);
        close(fd);
        return 1;
    }
    if (close(fd) == -1) {
        printf("Error Number %d\n", errno);
        perror("close");
        return 1;
    }
    return 0;
}