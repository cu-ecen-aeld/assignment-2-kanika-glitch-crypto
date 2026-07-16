#include <stdio.h>
#include <stdlib.h>
#include <syslog.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <sys/stat.h>
int main(int argc, char *argv[]) {
	// 1. Setup syslog logging using the LOG_USER facility
	openlog("writer", LOG_PID, LOG_USER);

	// 2. Check for correct number of arguments
	if (argc != 3) {
	   syslog(LOG_ERR, "Error: Invalid number of arguments. Expected 2, got %d", argc - 1);
	   fprintf(stderr, "Usage: %s <writefile> <writestr>\n", argv[0]);
	   closelog();
	   return 1;
	}
	
	char *writefile = argv[1];
	char *writestr = argv[2];

	// 3. Log the operation with LOG_DEBUG level
	syslog(LOG_DEBUG, "Writing %s to %s", writestr, writefile);

	// 4. Open the file for writing (Create if missing, Truncate if exists)
	//  Mode 0664 gives read/write permissions to user/group
	int fd = open(writefile, O_WRONLY | O_CREAT | O_TRUNC, 0664);
	if (fd == -1) {
	   syslog(LOG_ERR, "Error: Could not open or create file %s", writefile);
	   perror("File open error");
	   closelog();
	   return 1;
	}

	// 5. Write the string to the fille
	ssize_t bytes_written = write(fd, writestr, strlen(writestr));
	if (bytes_written == -1) {
	   syslog(LOG_ERR, "Error: Failed writing to file %s", writefile);
	   perror("File write error");
	   close(fd);
	   closelog();
	   return 0;
	}

	// 6. Clean up resources cleanly
	close(fd);
	closelog();
	return 0;

}
