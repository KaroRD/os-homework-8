#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

int main() {
        char path[50];

        printf("enter the file path: ");
        scanf("%s", path);

        int fd;
        fd = open(path, O_RDONLY);

        off_t size;
        size = lseek(fd, 0, SEEK_END);
        if (size == -1) {
                perror("error lseek");
                close(fd);
                return 1;
        }

        if (size == 0) {
                write(STDOUT_FILENO, "\n", 1);
                close(fd);
                return 0;
        }

        printf("file size: %ld bytes\n", size);

        char ch;
        for (off_t i = size - 1; i >= 0; --i) {
                if (lseek(fd, i, SEEK_SET) == -1) {
                        perror("error lseek");
                        close(fd);
                        return 1;
                }

                if (read(fd, &ch, 1) < 0) {
                        perror("error read");
                        close(fd);
                        return 1;
                }

                if (write(STDOUT_FILENO, &ch, 1) < 0) {
                        perror("error write");
                        close(fd);
                        return 1;
                }
        }

        write(STDOUT_FILENO, "\n", 1);
        close(fd);
        return 0;
}
