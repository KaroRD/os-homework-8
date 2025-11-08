#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>

int main() {
    const char *filename = "log.txt"; 
    int fd;
    ssize_t bytes_read, total = 0;
    char buff[1024];

    
    fd = open(filename, O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (fd < 0) {
        perror("open error");
        return -1;
    }


    

    while (total < sizeof(buff) - 1) {
        bytes_read = read(0, &buff[total], 1);
        if (bytes_read < 0) {
            perror("read error");
            close(fd);
            return -1;
        } else if (bytes_read == 0) {
            break;
        }

        if (buff[total] == '\n') {
            total++;
            break;
        }

        total++;
    }

    buff[total] = '\0'; 

    char final_line[1200];
    pid_t pid = getpid();
    snprintf(final_line, sizeof(final_line), "PID=%d: %s", pid, buff);

    
    size_t len = strlen(final_line);
    if (len == 0 || final_line[len - 1] != '\n') {
        final_line[len] = '\n';
        final_line[len + 1] = '\0';
        len++;
    }

    
    if (write(fd, final_line, len) != len) {
        perror("write error");
        close(fd);
        return -1;
    }

    
    off_t pos = lseek(fd, 0, SEEK_CUR);
    if (pos == -1) {
        perror("lseek error");
        close(fd);
        return -1;
    }

    printf("New file offset: %ld\n", pos);

    close(fd);
    return 0;
}


/*
  Even though we opened the file with so everything we write
  always goes to the end of the file the file’s position number inside
  the system still moves forward after every write. So basicaly O_APPEND 
  just tells the system to always write at the end but it doesn’t stop the
  offset from growing. thats why after each write the kernel updates the 
  position to where the end of the file is now. That’s why lseek(fd, 0, SEEK_CUR) 
  keeps showing a bigger number every time.
 */

