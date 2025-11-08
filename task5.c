#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

int main(){

    const char *filename = "sparse.bin"; 
    const char *data = "START";
    const char *end_data = "END";

    int fd = open(filename, O_WRONLY|O_CREAT|O_TRUNC, 0644);
    if (fd < 0) {
        perror("open error");
        return -1;
    }

    ssize_t len = strlen(data);
    if(write(fd, data, len)!=len){
    perror("write error");
    close(fd);
    return -1;    
    }

    
    off_t offset = lseek(fd, 1024 * 1024, SEEK_CUR);
    if (offset == -1) {
        perror("lseek error");
        close(fd);
        return -1;
    }

    if(write(fd, end_data, strlen(end_data)) == -1){
    perror("write error");
    close(fd);
    return -1;
    }


    offset = lseek(fd, 0, SEEK_END);
    if(offset== -1){
    perror("lsek eror");
    close(fd);
    return -1;
    }

    printf("Apparent file size: %ld bytes\n", offset);
    close(fd);

return 0; 
}



 /* Even though the file looks big (1 MiB+) with lseek or ls,
 * it actually uses very little disk space.
 * That’s because we skipped the gap with lseek instead of writing zeros,
 * so the filesystem just marks it as “empty” — a sparse area.
 */

