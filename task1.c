#include <stdio.h>
#include <unistd.h>
#include <fcntl.h> 
#include <unistd.h>
#include <stdlib.h>


int main(){
	char source[50];
	char destination[50];

	printf("say the source \n");

	scanf("%s", source);
	
	printf("say kuda?\n");
	
	scanf("%s", destination);
		
	int fd1;
	int fd2;

	fd1 = open(source, O_RDONLY);
	fd2 = open(destination, O_WRONLY|O_CREAT|O_TRUNC, 0644);


	if(fd1 == -1 || fd2 == -1) perror("lox");

	ssize_t bytes_read;
	char buff[1024];
	int total_bytes = 0;

	while((bytes_read = read(fd1, buff, sizeof(buff))) > 0){
		write(fd2, buff, bytes_read);
		total_bytes += bytes_read;	
	
	}
	
	
        if (bytes_read == -1) {
        perror("error while reading file");
        close(fd1);
        close(fd2);
        return 1;
        }

        printf("Total copied bytes: %d", total_bytes);
        printf("\n");

        close(fd1);
        close(fd2);

	
		
	
return 0;

}

