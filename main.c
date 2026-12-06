#include "headers.h"
#include "sound.h"
#include "serial.h"

int main(){
    char *device = "/dev/ttyUSB0";
    VLC vlc_a = {.socket = -1, .pid = -1, .port = 4212};
    VLC vlc_b = {.socket = -1, .pid = -1, .port = 4213};
    
    start_vlc(&vlc_a, "../../musique/pborg_ambiance");
    start_vlc(&vlc_b, "../../musique/pborg_combat");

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