#pragma once

// 音声ファイルと紐づける変数　↓
extern memfile_t sound_black;
extern memfile_t sound_white;
extern memfile_t sound_red;
extern memfile_t sound_blue;
extern memfile_t sound_green;
extern memfile_t sound_yellow;

// 音量設定と音声ファイルの紐づけ
extern void sound_set();

/** 指定した色を言う
 * \color_number    色ナンバー
 */
extern void sound_play_color(int color_number);
