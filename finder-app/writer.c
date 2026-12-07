#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <syslog.h>
#include <string.h>

int main(int argc, char **argv) 
{
    int rc = 1;
    int fd;
    openlog(NULL, 0, LOG_USER);

    if (argc !=3) {
        printf("Error: Please enter <writefile> and <writestr> as the inputs for writer.c\n");
        syslog(LOG_ERR, "Invalid Number of arguments: %d\n", argc);
    } 
    else {
        const char *writefile = argv[1];
        const char *writestr = argv[2];
        fd = open(writefile, O_WRONLY | O_CREAT | O_TRUNC, 0664);
        if (fd == -1) {
            printf("Error: Could not open file %s for writing\n", writefile);
            syslog(LOG_ERR, "Could not open file %s for writing\n", writefile);
        }
        else {
            // write() writes up to count bytes from the buffer starting at buf to the file referred to by the file descriptor fd.
            ssize_t bytes_written = write(fd, writestr, strlen(writestr));
            if (bytes_written == -1) {
                printf("Error: Could not write to file %s\n", writefile);
                syslog(LOG_ERR, "Could not write to file %s\n", writefile);
            }
            // Check for possible occurrence of a partial write
            // ssize_t and size_t are different return types
            else if ((size_t)bytes_written != strlen(writestr)) {
                printf("Error: Could not write all bytes to file %s\n", writefile);
                syslog(LOG_ERR, "Could not write all bytes to file %s\n", writefile);
            }
            else {
                printf("Wrote %zd bytes to file %s\n", bytes_written, writefile);
                syslog(LOG_DEBUG, "Writing %s to %s\n", writestr, writefile);
                rc = 0;
            }
            close(fd);
        }
    }
    closelog();

    return rc;
}
