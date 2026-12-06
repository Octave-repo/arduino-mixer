#ifndef SOUND_H
#define SOUND_H

#include "headers.h"


typedef struct {
    int port;
    pid_t pid;
    int socket;

} VLC;

int start_vlc(VLC *vlc, char *dir);
void stop_vlc(VLC *vlc);
int volume_vlc(VLC *vlc, int value);
int connect_vlc(VLC *vlc);
int play_vlc(VLC *vlc);
int pause_vlc(VLC *vlc);

#endif