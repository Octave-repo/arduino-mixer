
#include "sound.h"

int start_vlc(VLC *vlc, char *dir){
    char str[16];
    snprintf(str, sizeof(str), "127.0.0.1:%d", vlc->port);

    vlc->pid = fork();
    if (!vlc->pid){
            execlp("vlc","vlc"
                ,"--no-one-instance"
                ,"--no-video"
                ,"--extraintf", "rc"
                ,"--start-pause"
                ,"--rc-host", str
                ,dir, (char*)NULL);
            perror("VLC Launch error\n");
            return 0;
    }
    if (vlc->pid <0 ){
        return 0;
    }
    return 1;
}


void stop_vlc(VLC *vlc){
    if (vlc->pid > 0){
        kill(vlc->pid, SIGTERM);
        waitpid(vlc->pid, NULL, 0);
    }
}

int connect_vlc(VLC *vlc){
    vlc->socket = socket(AF_INET, SOCK_STREAM, 0);

    if (vlc->socket == -1){
        perror("socket");
        return 0;
    }

    struct sockaddr_in addr = {0};

    addr.sin_family = AF_INET;
    addr.sin_port = htons(vlc->port);
    inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr);

    if (connect(vlc->socket, (struct sockaddr *)&addr, sizeof(addr)) == -1){
        perror("Connect VLC");
        close(vlc->socket);
        vlc->socket = -1;
        return 0;
    }
    return 1;
}

//Send a message to VLC
int vlc_send_message(VLC *vlc, char *command, int len){
    ssize_t sent = send(vlc->socket, command, len, MSG_NOSIGNAL);

    if (sent ==-1){
        perror("Sending error");
        return 0;
    }
    return 1;
}

int convert_value(int value){
    return (value * 256 +511)/1023;
}

//Send a volume update to vlc
int volume_vlc(VLC *vlc, int value){
    int volume = convert_value(value);
    char command[32];
    
    // Create command
    int len = snprintf(command, sizeof(command),"volume %d\n", volume);

    return vlc_send_message(vlc, command, len);
}

int pause_vlc(VLC *vlc){
    return vlc_send_message(vlc, "pause\n", 7);
}

int play_vlc(VLC *vlc){
    return vlc_send_message(vlc,"play\n", 6);
}