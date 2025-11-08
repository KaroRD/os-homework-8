#include <stdio.h>
#include <unistd.h>
#include <fcntl.h> 
#include <unistd.h> 
#include <stdlib.h> 
#include <string.h>
		    
int main(){
	const char *filename = "data.txt";
	const char *alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

	int fd;
	fd = open(filename, O_WRONLY|O_CREAT|O_TRUNC, 0644);
	if (fd == -1){
		perror("lox");
		return -1;

	}


	if(write(fd, alphabet, strlen(alphabet))<0){
		perror("error while writing");
		close(fd);
		return -1;
		
	}

	close(fd);

	fd = open(filename, O_RDWR);
	if(fd == -1){
		perror("error WR");
		return -1;
	}

	off_t size;
	size = lseek(fd, 0, SEEK_END);
	if(size == -1){
		perror("seek");
		close(fd);
		return -1;
	}

	printf("current size  %ld bytes  \n", size);

        if (ftruncate(fd, 10) == -1) {
        perror("Error truncating file");
        close(fd);
        return 1;
        }

	size = lseek(fd, 0, SEEK_END);
        if(size == -1){
                perror("seek");
                close(fd);
                return -1;
        }

	printf("current size  %ld bytes  \n", size);

	
    	if (lseek(fd, 0, SEEK_SET) == -1) {
       		perror("lseek to start");
        	close(fd);
        	return -1;
        }	

       char buff[64];
       ssize_t bytes_read = read(fd, buff, sizeof(buff) - 1);
       if (bytes_read < 0) {
        	perror("read");
        	close(fd);
        	return -1;
        }


      buff[bytes_read] = '\0';
      printf("Remaining content: \"%s\"\n", buff);

      close(fd);

return 0;
}
