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

    options.c_cc[VMIN] = 1;
    options.c_cc[VTIME] = 0;
    
    if (tcsetattr(fd, TCSANOW, &options) == -1){
        perror("tcsetattr");
        close(fd);
        return -1;
    }

    tcflush(fd, TCIFLUSH);
    return fd;
}

int serial_value(int serial, int *is_pressed){
    int n;
    char buffer[32];

    n = read(serial, buffer, sizeof(buffer)-1);
    if (n > 0 && n <= 32){
        buffer[n] = '\0';
        char *value = strtok(buffer, ";");
        char *press = strtok(NULL, ";");

        *is_pressed = atoi(press);
        return atoi(value);
    }
    return -1;
}