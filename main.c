#include "headers.h"
#include "sound.h"
#include "serial.h"

int serial = -1;
VLC vlc_a = {.socket = -1, .pid = -1, .port = 4212};
VLC vlc_b = {.socket = -1, .pid = -1, .port = 4213};    

void handle_sigint(int sig){
    stop_vlc(&vlc_a);
    stop_vlc(&vlc_b);
    close(serial);
    _exit(0);
}

int main(int argc, char **argv){
    signal(SIGINT, handle_sigint);
    if (argc < 3){
        printf("Not enough args.\n");
        return 1;
    }
    if (argc > 3){
        printf("Too many args.\n");
        return 1;
    }
    
    char *device = "/dev/ttyUSB0";
    int is_pressed;
    int is_paused = 0;
    
    start_vlc(&vlc_a, argv[1]);
    start_vlc(&vlc_b, argv[2]);

    serial = serial_open(device);
    if (serial ==-1) return 1;

    sleep(1);
    connect_vlc(&vlc_a);
    connect_vlc(&vlc_b);

    while(1){
        int val_a = serial_value(serial, &is_pressed);
        if (is_pressed){
            if (is_paused){
                play_vlc(&vlc_a);
                play_vlc(&vlc_b);
                is_paused = 0;
            } else {
                pause_vlc(&vlc_a);
                pause_vlc(&vlc_b);
                is_paused = 1;
            }
        }
        int val_b = 1023-val_a;
        volume_vlc(&vlc_a, val_a);
        volume_vlc(&vlc_b, val_b);
    }
}