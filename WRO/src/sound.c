#include "ev3api.h"
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "variables.h"
#include "sound.h"

#include "surprise.h"
#include "surprise_move.h"

memfile_t sound_black;
memfile_t sound_white;
memfile_t sound_red;
memfile_t sound_blue;
memfile_t sound_green;
memfile_t sound_yellow;

void sound_set() {
    ev3_memfile_load("/ev3rt/res/color/Black.wav", &sound_black);
    ev3_memfile_load("/ev3rt/res/color/White.wav", &sound_white);
    ev3_memfile_load("/ev3rt/res/color/Red.wav", &sound_red);
    ev3_memfile_load("/ev3rt/res/color/Blue.wav", &sound_blue);
    ev3_memfile_load("/ev3rt/res/color/Green.wav", &sound_green);
    ev3_memfile_load("/ev3rt/res/color/Yellow.wav", &sound_yellow);
    
    ev3_speaker_set_volume(8);
}

void sound_play_color(int color_number) {
    switch(color_number) {
        case COLOR_NONE:   // 色なし
            break;
        case COLOR_BLACK:  // 黒
            ev3_speaker_play_file(&sound_black, SOUND_MANUAL_STOP);
            break;
        case COLOR_BLUE:   // 青
            ev3_speaker_play_file(&sound_blue, SOUND_MANUAL_STOP);
            break;
        case COLOR_GREEN:  // 緑
            ev3_speaker_play_file(&sound_green, SOUND_MANUAL_STOP);
            break;
        case COLOR_YELLOW: // 黄
            ev3_speaker_play_file(&sound_yellow, SOUND_MANUAL_STOP);
            break;
        case COLOR_RED:    // 赤
            ev3_speaker_play_file(&sound_red, SOUND_MANUAL_STOP);
            break;
        case COLOR_WHITE:  // 白
            ev3_speaker_play_file(&sound_white, SOUND_MANUAL_STOP);
            break;
        case COLOR_BROWN:  // 茶
            break;
    }
}

extern void sound_play_color_cychdr(intptr_t unused) {
    int i = 0;
    while((sound_play_color_keep[i] == COLOR_NONE) && (i != 10)) {
        i++;
    }
    if(i != 10) {
        sound_play_color(sound_play_color_keep[i]);
        sound_play_color_keep[i] = COLOR_NONE;
    }
}
