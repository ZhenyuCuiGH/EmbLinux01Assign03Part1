#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <syslog.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    // Setup syslog logging using LOG_USER facility
    openlog("writer", LOG_PID, LOG_USER);

    // Validate command-line arguments (program name + 2 arguments)
    if (argc != 3) {
        syslog(LOG_ERR, "Invalid number of arguments: expected 2, got %d", argc - 1);
        fprintf(stderr, "Usage: %s <writefile> <writestr>\n", argv[0]);
        closelog();
        return 1;
    }

    const char *writefile = argv[1];
    const char *writestr = argv[2];

    // Open (or create/truncate) the target file using LSP Chapter 2 File I/O
    int fd = open(writefile, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
        syslog(LOG_ERR, "Failed to open file %s: %s", writefile, strerror(errno));
        perror("open");
        closelog();
        return 1;
    }

    // Log the debug message before writing
    syslog(LOG_DEBUG, "Writing %s to %s", writestr, writefile);

    // Write the string to the file, handling partial writes
    size_t len = strlen(writestr);
    ssize_t total_written = 0;

    while (total_written < (ssize_t)len) {
        ssize_t bytes_written = write(fd, writestr + total_written, len - total_written);
        if (bytes_written == -1) {
            // Retry if interrupted by a signal
            if (errno == EINTR) {
                continue;
            }
            syslog(LOG_ERR, "Failed to write to file %s: %s", writefile, strerror(errno));
            perror("write");
            close(fd);
            closelog();
            return 1;
        }
        total_written += bytes_written;
    }

    // Close the file descriptor and check for errors
    if (close(fd) == -1) {
        syslog(LOG_ERR, "Failed to close file %s: %s", writefile, strerror(errno));
        perror("close");
        closelog();
        return 1;
    }

    closelog();
    return 0;
}