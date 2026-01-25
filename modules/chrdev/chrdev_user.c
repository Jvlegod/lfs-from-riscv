#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <sys/ioctl.h>
#include <getopt.h>

#define DEVICE_PATH "/dev/chrdev_test"
#define CMD_CLEAR   _IO('k', 1)

void print_usage(char *prog_name) {
    printf("Usage: %s [options]\n", prog_name);
    printf("Options:\n");
    printf("  -r             Read data from device\n");
    printf("  -w <string>    Write string to device\n");
    printf("  -c             Clear device buffer (IOCTL)\n");
    printf("  -s <offset>    Seek to offset before operation\n");
}

int main(int argc, char *argv[]) {
    int fd;
    int opt;
    char read_buf[1024];
    int offset = 0;
    int do_read = 0, do_clear = 0;
    char *write_data = NULL;

    if (argc < 2) {
        print_usage(argv[0]);
        return -1;
    }

    while ((opt = getopt(argc, argv, "rw:cs:")) != -1) {
        switch (opt) {
            case 'r': do_read = 1; break;
            case 'w': write_data = optarg; break;
            case 'c': do_clear = 1; break;
            case 's': offset = atoi(optarg); break;
            default: print_usage(argv[0]); return -1;
        }
    }

    fd = open(DEVICE_PATH, O_RDWR);
    if (fd < 0) {
        perror("Open device failed");
        return -1;
    }

    if (offset != 0) {
        if (lseek(fd, offset, SEEK_SET) < 0) {
            perror("Lseek failed");
        }
    }

    if (do_clear) {
        if (ioctl(fd, CMD_CLEAR) < 0) {
            perror("IOCTL Clear failed");
        } else {
            printf("Device buffer cleared.\n");
        }
    }

    if (write_data) {
        ssize_t bytes = write(fd, write_data, strlen(write_data));
        if (bytes < 0) {
            perror("Write failed");
        } else {
            printf("Wrote %zd bytes: %s\n", bytes, write_data);
        }
    }

    if (do_read) {
        memset(read_buf, 0, sizeof(read_buf));
        ssize_t bytes = read(fd, read_buf, sizeof(read_buf) - 1);
        if (bytes < 0) {
            perror("Read failed");
        } else {
            printf("Read %zd bytes: %s\n", bytes, read_buf);
        }
    }

    close(fd);
    return 0;
}