#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>

int main() {
    const char *filename = "numbers.txt";
    const char *numbers = "1\n2\n3\n4\n5\n6\n7\n8\n9\n10\n";


    int fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) {
        perror("open error");
        return -1;
    }
    ssize_t len = strlen(numbers);
    if (write(fd, numbers, len) != len) {
        perror("write error");
        close(fd);
        return -1;
    }
    close(fd);


    fd = open(filename, O_RDWR);
    if (fd < 0) {
        perror("open error");
        return -1;
    }


    char c;
    off_t offset = 0;
    int newline_count = 0;
    while (read(fd, &c, 1) == 1) {
        if (newline_count == 3) { // start of line 4
            break;
        }
        if (c == '\n') newline_count++;
        offset++;
    }


    off_t remainder_size = lseek(fd, 0, SEEK_END) - offset;
    if (remainder_size < 0) {
        perror("lseek error");
        close(fd);
        return -1;
    }

    char *remainder = malloc(remainder_size);
    if (!remainder) {
        perror("malloc failed");
        close(fd);
        return -1;
    }

    if (lseek(fd, offset, SEEK_SET) == -1) {
        perror("lseek back error");
        free(remainder);
        close(fd);
        return -1;
    }

    if (read(fd, remainder, remainder_size) != remainder_size) {
        perror("read remainder error");
        free(remainder);
        close(fd);
        return -1;
    }


    if (lseek(fd, offset, SEEK_SET) == -1) {
        perror("lseek write error");
        free(remainder);
        close(fd);
        return -1;
    }

    const char *new_line = "100\n";
    ssize_t new_len = strlen(new_line);
    if (write(fd, new_line, new_len) != new_len) {
        perror("write new line error");
        free(remainder);
        close(fd);
        return -1;
    }


    if (write(fd, remainder, remainder_size) != remainder_size) {
        perror("write remainder error");
        free(remainder);
        close(fd);
        return -1;
    }

    free(remainder);
    close(fd);

    fd = open(filename, O_RDONLY);
    if (fd < 0) { perror("open error"); return -1; }

    printf("Final file content:\n");
    while (read(fd, &c, 1) == 1) {
        putchar(c);
    }

    close(fd);

    printf("Line 4 overwritten with '100\\n' successfully.\n");
    return 0;
}

