#include "headers.h"
#include "sound.h"
#include "serial.h"

int main(int argc, char **argv){
    if (argc < 3){
        printf("Not enough args.\n");
        return 1;
    }
    if (argc > 3){
        printf("Too many args.\n");
        return 1;
    }
    
    char *device = "/dev/ttyUSB0";
    
    VLC vlc_a = {.socket = -1, .pid = -1, .port = 4212};
    VLC vlc_b = {.socket = -1, .pid = -1, .port = 4213};
    
    start_vlc(&vlc_a, argv[1]);
    start_vlc(&vlc_b, argv[2]);

    int serial = serial_open(device);
    if (serial ==-1) return 1;

    sleep(1);
    connect_vlc(&vlc_a);
    connect_vlc(&vlc_b);

    while(1){
        int val_a = serial_value(serial);
        int val_b = 1023-val_a;
        volume_vlc(&vlc_a, val_a);
        volume_vlc(&vlc_b, val_b);
    }

    close(serial);
    return 0;
}