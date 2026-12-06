#include "serial.h"

int serial_open(char *device){
    int fd = open(device, O_RDONLY | O_NOCTTY);

    if (fd == -1) {
        perror("Erreur ouverture port serie");
        return 1;
    }

    struct termios options;

    tcgetattr(fd, &options);

    cfsetispeed(&options, B9600);
    cfsetospeed(&options, B9600);

    options.c_cflag &= ~PARENB;
    options.c_cflag &= ~CSTOPB;
    options.c_cflag &= ~CSIZE;
    options.c_cflag |= CS8;
    options.c_cflag |= CREAD | CLOCAL;

    options.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);
    options.c_iflag &= ~(IXON | IXOFF | IXANY);
    options.c_oflag &= ~OPOST;

    if (tcsetattr(fd, TCSANOW, &options) == -1){
        perror("tcsetattr");
        close(fd);
        return -1;
    }
    return fd;
}

int serial_value(int serial){
    int n;
    char buffer[32];

    n = read(serial, buffer, sizeof(buffer)-1);
    if (n > 0){
        buffer[n] = '\0';
        return atoi(buffer);        
    }
    return -1;
}