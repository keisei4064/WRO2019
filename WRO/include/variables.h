#pragma once
// 定数 グローバル変数の定義
#include "ev3api.h"

extern int i;   // ループ用

extern bool count_cychdr, before_count_cychdr; // 周期ハンドラを数える用

extern int angle_A;    // モーターAの角度
extern int angle_B;    // モーターBの角度
extern int angle_C;    // モーターCの角度
extern int angle_D;    // モーターDの角度
extern int angle_C_before;    // モーターCの前回の角度
extern int angle_D_before;    // モーターDの前回の角度

extern int power_A;    // モーターAのパワー
extern int power_B;    // モーターBのパワー
extern int power_C;    // モーターCのパワー
extern int power_D;    // モーターDのパワー


extern uint8_t col_1;  // ポート1の色
extern uint8_t col_2;  // ポート2の色
extern uint8_t ref_1;  // ポート1の反射光
extern uint8_t ref_2;  // ポート2の反射光

extern uint8_t col_3;   // ポート3の色
extern uint8_t col_4;   // ポート4の色
extern rgb_raw_t rgb_3; // ポート3のRGB
extern rgb_raw_t rgb_4; // ポート4のRGB
extern int rgb_sum_3;   // ポート3のRGBの合計
extern int rgb_sum_4;   // ポート4のRGBの合計

extern int16_t turntable_now;       // 今のターンテーブルの角度 右のターンテーブル時計回り　左のターンテーブルは反時計回りにカウント

// [0]今の持っている左のデバイスの角度　反時計回りにカウント
// [1]今の持っている右のデバイスの角度　時計回りにカウント
extern int16_t deviceLR_now[2];

// [0]左のデバイスの目標の角度　反時計回りにカウント
// [1]右のデバイスの目標の角度　時計回りにカウント
extern int16_t deviceLR_target[2];

extern int device_color_angle[8];  // デバイスの目標角度 色のカラーナンバー番目の要素に入れる

extern int block_color_result[4];    // 最初の4つのブロックの色を読んだ結果
extern int device_color_result[3][2];// デバイスの色の結果 [横列(手前から)][縦列(左が0,右が1)]

extern int sound_play_color_keep[10]; // カラーナンバーを配列に入れた順にその色の音を鳴らす


// 追加分↓

extern bool device_have[2]; // デバイスを持っているか [0]左 [1]右
extern int device_get_position; // デバイスを取るときの位置

extern int color_get_device[2]; // 拾うデバイスの色　[0]左 [1]右
extern int color_ring_device[5]; // リング持ちのデバイスの色をこの配列に入れる

extern const int turn_get_device; // デバイスを拾うときに回転する角度

extern volatile bool end_turntable_cychdr;   // turntable_cychdrで動作が完了したか
extern volatile bool end_arm_cychdr;         // arm_cychdrで動作が完了したか
extern volatile bool end_turntable_reset_cychdr; // turntable_reset_cychdrで動作が完了したか

extern int arm_angle_now; // アームの今の角度
extern int arm_angle_before; // アームの前回の角度


// サプライズ用↓

bool block_none[8]; // 最初の4つのブロックで存在しなかった色のカラーナンバーの要素が真
int none_block_color; // 最初の4つのブロックで存在しなかった色のカラーナンバー
