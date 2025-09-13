#include "ev3api.h"
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include "app.h"
#include "other.h"
#include "app_part.h"
#include "variables.h"
#include "sound.h"
#include "tool.h"
#include "move_base.h"
#include "linetrace.h"
#include "wro_device.h"
#include "color_sensor.h"
#include "data_log.h"

#include "surprise.h"
#include "surprise_move.h"

// ポート4で読むデバイスのカラー
const rgb_ratio_t Red_ratio_device_4     = {0.60, 0.23, 0.17, 124}; // 赤のブロックのRGBの比率とsum
const rgb_ratio_t Blue_ratio_device_4    = {0.19, 0.29, 0.51, 129}; // 青のブロックのRGBの比率とsum
const rgb_ratio_t Green_ratio_device_4   = {0.25, 0.40, 0.35, 100}; // 緑のブロックのRGBの比率とsum
const rgb_ratio_t Yellow_ratio_device_4  = {0.50, 0.37, 0.13, 193}; // 黄のブロックのRGBの比率とsum
const rgb_ratio_t Black_ratio_device_4   = {0.32, 0.35, 0.32,  65}; // 黒のブロックのRGBの比率とsum
const rgb_ratio_t White_ratio_device_4   = {0.34, 0.34, 0.32, 343}; // 白のブロックのRGBの比率とsum
// ポート3で読むデバイスのカラー
const rgb_ratio_t Red_ratio_device_3     = {0.75, 0.19, 0.07, 102}; // 赤のブロックのRGBの比率とsum
const rgb_ratio_t Blue_ratio_device_3    = {0.28, 0.29, 0.42, 139}; // 青のブロックのRGBの比率とsum
const rgb_ratio_t Green_ratio_device_3   = {0.34, 0.45, 0.21, 137}; // 緑のブロックのRGBの比率とsum
const rgb_ratio_t Yellow_ratio_device_3  = {0.55, 0.39, 0.06, 308}; // 黄のブロックのRGBの比率とsum
const rgb_ratio_t Black_ratio_device_3   = {0.36, 0.34, 0.30,  75}; // 黒のブロックのRGBの比率とsum
const rgb_ratio_t White_ratio_device_3   = {0.37, 0.36, 0.26, 491}; // 白のブロックのRGBの比率とsum


void surprise_block_color_allread() {
    arm_move(1);
    // スタートの枠の黒線の上に移動
    
    tank(20, 18, 0);
    while(ev3_color_sensor_get_reflect(EV3_PORT_2) > BLACK_2);
    ev3_motor_reset_counts(EV3_PORT_D);
    while(ev3_motor_get_counts(EV3_PORT_D) < 50);
    brake();
    tslp_tsk(100);

    // アームを開く
    wait_cychdr_end();
    arm_move(2);

    turn_one(30, 30, false);
    lineturn_one(EV3_PORT_2, true, false, false);
    tslp_tsk(100);

    straight(30, ON_LINE_JUST);
    brake();
    tslp_tsk(100);

    lineturn_both(EV3_PORT_2, false, false);
    tslp_tsk(100);

    // バック
    straight(-20, 0);
    while(ev3_color_sensor_get_reflect(EV3_PORT_1) > BLACK_1);
    brake();
    tslp_tsk(100);

    straight(10, 0);
    while(ev3_color_sensor_get_reflect(EV3_PORT_1) < WHITE_1);
    brake();
    tslp_tsk(100);









    // 色を求めるための変数
    int block_average_rgb[4][3] = {{}, {}, {}, {}};
    int block_sum_rgb[3] = {};
    int block_color_count[4][8] = {{}, {}, {}, {}};
    int count = 0;

    // 黒ブロックを見つけるための変数
    int next_block_angle; // 次のブロックまでの距離
    bool black_block[4]; // 真で黒のブロック
    
    // モーター角度リセット
    ev3_motor_reset_counts(EV3_PORT_3);


    pd_ready(LINE_MEDIUM);
    ev3_sta_cyc(LINE2R_CYCHDR);
    ht_nxt_color_sensor_measure_rgb(EV3_PORT_4, &rgb_4);

    // ブロック4つのRGBの平均を求める
    for (int i = 0; i < 4; i++) {
        // 次のブロックまでの値セット
        if(i == 0) {
            next_block_angle = 530;
        } else {
            next_block_angle = 170;
        }
        ev3_motor_reset_counts(EV3_PORT_D);

        // ブロックを見つけるまでライントレース
        do {
            tslp_tsk(8);
            ht_nxt_color_sensor_measure_rgb(EV3_PORT_4, &rgb_4);
            // RGBを全て記録
            fprintf(block_color_log, "%d,%d,%d,%d\n", rgb_4.r, rgb_4.g, rgb_4.b, rgb_4.r + rgb_4.g + rgb_4.b);

            // ブロックを見つけられなかった場合
            black_block[i] = (ev3_motor_get_counts(EV3_PORT_D) > next_block_angle);
        } while ((rgb_4.r + rgb_4.g + rgb_4.b < 150) && (black_block[i] != true));

        if(black_block[i] == true) { // 黒の場合
            // 何もしない
            fprintf(data_log, "block not funded\nBLACK\n\n");
        } else { // 黒以外の場合
            // 捨て値
            tslp_tsk(10);
            ht_nxt_color_sensor_measure_rgb(EV3_PORT_4, &rgb_4);
            tslp_tsk(10);
            ht_nxt_color_sensor_measure_rgb(EV3_PORT_4, &rgb_4);
            tslp_tsk(10);
            ht_nxt_color_sensor_measure_rgb(EV3_PORT_4, &rgb_4);
            tslp_tsk(10);
            
            // リセット
            count = 0;
            block_sum_rgb[0] = 0;
            block_sum_rgb[1] = 0;
            block_sum_rgb[2] = 0;
            // グラフ　列名　設定
            fprintf(data_log, "color,R,G,B,sum,min_diff->,red,blue,green,yellow,black,white\n");

            while (rgb_4.r + rgb_4.g + rgb_4.b > 140) {
                ht_nxt_color_sensor_measure_rgb(EV3_PORT_4, &rgb_4);
                
                count++;
                block_sum_rgb[0] += rgb_4.r;
                block_sum_rgb[1] += rgb_4.g;
                block_sum_rgb[2] += rgb_4.b;

                block_color_count[i][judge_ht_color_block(rgb_4)] += 1; // 色のカウント　記録
                // RGBを全て記録
                fprintf(block_color_log, "%d,%d,%d,%d\n", rgb_4.r, rgb_4.g, rgb_4.b, rgb_4.r + rgb_4.g + rgb_4.b);
                tslp_tsk(10);
            }
            fprintf(data_log, "count:%d\n\n", count); // ブロックの色を読んだ数

            
            // 最後の計測だけ削除
            count = count - 1;
            block_sum_rgb[0] -= rgb_4.r;
            block_sum_rgb[1] -= rgb_4.g;
            block_sum_rgb[2] -= rgb_4.b;

            // 平均を求める
            block_average_rgb[i][0] = block_sum_rgb[0] / count;
            block_average_rgb[i][1] = block_sum_rgb[1] / count;
            block_average_rgb[i][2] = block_sum_rgb[2] / count;
        }
    }

    // port1で黒線を読むまでライントレース
    while (ev3_color_sensor_get_reflect(EV3_PORT_1) > BLACK_1);
    ev3_stp_cyc(LINE2R_CYCHDR);
    straight(30, ON_LINE_2_LR);
    brake();

    // 色を求める　ログを書く
    int max;
    int sum;
    double red_ratio, green_ratio, blue_ratio;
    char color_name[15];
    for(int i = 0; i < 4; i++) {
        block_color_result[i] = 0;
    }

    fprintf(block_color_set_value, "block_rgb_ratio_value\n");

    for (int i = 0; i < 4; i++) {
        max = 0;
        sum = block_average_rgb[i][0] + block_average_rgb[i][1] + block_average_rgb[i][2];
        red_ratio = (double)block_average_rgb[i][0] / sum;
        green_ratio = (double)block_average_rgb[i][1] / sum;
        blue_ratio = (double)block_average_rgb[i][2] / sum;

        fprintf(data_log, "%d:block\n", i + 1);
        
        if(black_block[i] == true) { // 黒の時
            block_color_result[i] = COLOR_BLACK;

            fprintf(data_log, "result,black");
            fprintf(block_color_set_value, "BLACK\n");

        } else { // 黒以外の時

            // 書き込み
            fprintf(data_log, "average_RGB\n");
            fprintf(data_log, "R,G,B,sum\n");
            fprintf(data_log, "%d,%d,%d,%d\n", block_average_rgb[i][0], block_average_rgb[i][1], block_average_rgb[i][2], sum);

            fprintf(data_log, "ratio_RGB\n");
            fprintf(data_log, "R,G,B\n");
            fprintf(data_log, "%1.2f,%1.2f,%1.2f\n", red_ratio, green_ratio, blue_ratio);

            fprintf(data_log, "block_color_count\n");
            for (int j = 0; j < 8; j++) {
                fprintf(data_log, "%d,%d\n", j, block_color_count[i][j]);

                // 一番多い色を求める
                if (max < block_color_count[i][j]) {
                    max = block_color_count[i][j];
                    block_color_result[i] = j;
                }
            }
            fprintf(data_log, "result,%d,", block_color_result[i]);
            switch (block_color_result[i]) {
            case COLOR_RED:
                fprintf(data_log, "red\n");
                break;
            case COLOR_BLUE:
                fprintf(data_log, "blue\n");
                break;
            case COLOR_GREEN:
                fprintf(data_log, "green\n");
                break;
            case COLOR_YELLOW:
                fprintf(data_log, "yellow\n");
                break;
            case COLOR_BLACK:
                fprintf(data_log, "black\n");
                break;
            case COLOR_WHITE:
                fprintf(data_log, "white\n");
                break;
            default:
                fprintf(data_log, "error\n");
                break;
            }
            fprintf(data_log, "\n");

            fprintf(block_color_set_value, "%s", color_name);
            fprintf(block_color_set_value, "{%1.2f, %1.2f, %1.2f, %d};\n", red_ratio, green_ratio, blue_ratio, sum);
        }
    }

    fprintf(block_color_set_value, "\n");

    // 色を音で知らせる
    for (int i = 0; i < 4; i++) {
        sound_play_color(block_color_result[i]);
        tslp_tsk(500);
    }
    for (int i = 0; i < 4; i++) {
        sound_play_color_keep[i] = block_color_result[i];
    }
}

void surprise_device_color_allread() {
    // 曲がる
    lineturn_both(EV3_PORT_2, true, false);
    tslp_tsk(100);
    
    // ターンテーブルリセット
    wait_cychdr_end();
    rotation_reset_device(true);

    // ライントレース
    pd_ready(LINE_MEDIUM);
    ev3_sta_cyc(LINE2R_CYCHDR);

    while (ev3_color_sensor_get_reflect(EV3_PORT_1) < WHITE_1);
    while (ev3_color_sensor_get_reflect(EV3_PORT_1) > BLACK_1);
    pd_ready(LINE_FASTEST);
    for (int i = 0; i < 3; i++) {
        while (ev3_color_sensor_get_reflect(EV3_PORT_1) < WHITE_1);
        while (ev3_color_sensor_get_reflect(EV3_PORT_1) > BLACK_1);
    }
    pd_ready(LINE_MEDIUM);
    while (ev3_color_sensor_get_reflect(EV3_PORT_1) < WHITE_1);
    while (ev3_color_sensor_get_reflect(EV3_PORT_1) > BLACK_1);
    ev3_motor_reset_counts(EV3_PORT_D);
    while (ev3_motor_get_counts(EV3_PORT_D) < ON_LINE_2_LR);

    ev3_stp_cyc(LINE2R_CYCHDR);
    brake();
    tslp_tsk(100);

    // 1列目のデバイスを読む線に乗る
    turn_both(30, 40);
    lineturn_both(EV3_PORT_2, true, false);

    // デバイスを読む
    surprise_tool_test_read_all_device();



    // ケーブルの前の線に乗る
    pd_ready(LINE_MEDIUM);
    ev3_sta_cyc(LINE1R_ACROSS_CYCHDR);

    while (ev3_color_sensor_get_reflect(EV3_PORT_2) < WHITE_2);
    while (ev3_color_sensor_get_reflect(EV3_PORT_2) > BLACK_2);
    ev3_stp_cyc(LINE1R_ACROSS_CYCHDR);
    straight(20, 30);
    brake();
    tslp_tsk(200);

    turn_both(20, 91);
    brake();
    tslp_tsk(200);

    // ケーブルを拾う
    part_get_cable(180);

    // アームをぎりぎりまで開く
    arm_move(3);

    // デバイスを拾う線に乗る
    straight(20, 35);
    brake();
    tslp_tsk(100);

    turn_one(30, 18, true);
    brake();
    tslp_tsk(100);
    turn_one(30, -19, true);
    brake();
    tslp_tsk(100);

    straight(-25, 270);
    brake();
    tslp_tsk(100);

    turn_both(30, 60);
    lineturn_both(EV3_PORT_2, true, true);
    tslp_tsk(200);

    // 1段目まで移動
    part_linetrace_to_device_get_place();
}

void surprise_tool_test_read_all_device() {
    // 色を求めるための変数
    int device_average_rgb[3][3] = {{}, {}, {}};
    int device_sum_rgb[3] = {};
    int device_color_count[3][8] = {{}, {}, {}};
    int count = 0;

 // 1列目
    // 色読む
    for(int i = 0; i < 3; i++) {
        pd_ready(LINE_SLOW);
        ev3_sta_cyc(LINE2R_ACROSS_CYCHDR);
        
        // リセット
        tslp_tsk(10);
        count = 0;
        device_sum_rgb[0] = 0;
        device_sum_rgb[1] = 0;
        device_sum_rgb[2] = 0;

        // グラフ　何段目　列名　設定
        fprintf(data_log, "Column:0,element:%d\n", i);
        fprintf(device_color_log, "Column:0,element:%d\n", i);
        fprintf(data_log, "color,R,G,B,sum,min_diff->,red,blue,green,yellow,black,white\n");

        // 黒線の上の時だけ測る
        while(ev3_color_sensor_get_reflect(EV3_PORT_1) > AVERAGE_1);
        tslp_tsk(10);
        ht_nxt_color_sensor_measure_rgb(EV3_PORT_4, &rgb_4);
        tslp_tsk(10);

        while(ev3_color_sensor_get_reflect(EV3_PORT_1) <= AVERAGE_1) {
            ht_nxt_color_sensor_measure_rgb(EV3_PORT_4, &rgb_4);

            count++;
            device_sum_rgb[0] += rgb_4.r;
            device_sum_rgb[1] += rgb_4.g;
            device_sum_rgb[2] += rgb_4.b;

            device_color_count[i][surprise_judge_ht_color_device(4, rgb_4)] += 1; // 色のカウント　記録
            // RGBを全て記録
            fprintf(device_color_log, "%d,%d,%d,%d\n", rgb_4.r, rgb_4.g, rgb_4.b, rgb_4.r + rgb_4.g + rgb_4.b);
            tslp_tsk(10);
        }
        fprintf(device_color_log, "\n");
        fprintf(data_log, "count:%d\n\n", count); // ブロックの色を読んだ数
        // 平均を求める
        device_average_rgb[i][0] = device_sum_rgb[0] / count;
        device_average_rgb[i][1] = device_sum_rgb[1] / count;
        device_average_rgb[i][2] = device_sum_rgb[2] / count;
    }

    // 色を求める　ログを書く
    int max;
    int sum;
    double red_ratio, green_ratio, blue_ratio;
    char color_name[15];
    for(int i = 0; i < 4; i++) {
        block_color_result[i] = 0;
    }

    for (int i = 0; i < 3; i++) {
        max = 0;
        sum = device_average_rgb[i][0] + device_average_rgb[i][1] + device_average_rgb[i][2];
        red_ratio = (double)device_average_rgb[i][0] / sum;
        green_ratio = (double)device_average_rgb[i][1] / sum;
        blue_ratio = (double)device_average_rgb[i][2] / sum;

        // 色名
        switch (i) {
        case 0:
            sprintf(color_name, "red");
            break;
        case 1:
            sprintf(color_name, "blue");
            break;
        case 2:
            sprintf(color_name, "green");
            break;
        case 3:
            sprintf(color_name, "yellow");
            break;
        case 4:
            sprintf(color_name, "black");
            break;
        case 5:
            sprintf(color_name, "white");
            break;
        default:
            fprintf(data_log, "error");
            break;
        }

        // 書き込み
        fprintf(data_log, "0 - %d: device\n", i);
        fprintf(data_log, "average_RGB\n");
        fprintf(data_log, "R,G,B,sum\n");
        fprintf(data_log, "%d,%d,%d,%d\n", device_average_rgb[i][0], device_average_rgb[i][1], device_average_rgb[i][2], sum);

        fprintf(data_log, "ratio_RGB\n");
        fprintf(data_log, "R,G,B\n");
        fprintf(data_log, "%1.2f,%1.2f,%1.2f\n", red_ratio, green_ratio, blue_ratio);

        fprintf(data_log, "block_color_count\n");
        for (int j = 0; j < 8; j++) {
            fprintf(data_log, "%d,%d\n", j, device_color_count[i][j]);

            // 一番多い色を求める
            if (max < device_color_count[i][j]) {
                max = device_color_count[i][j];
                device_color_result[i][0] = j;
            }
        }
        fprintf(data_log, "result,%d,", device_color_result[i][0]);
        switch (device_color_result[i][0]) {
        case COLOR_RED:
            fprintf(data_log, "red\n");
            break;
        case COLOR_BLUE:
            fprintf(data_log, "blue\n");
            break;
        case COLOR_GREEN:
            fprintf(data_log, "green\n");
            break;
        case COLOR_YELLOW:
            fprintf(data_log, "yellow\n");
            break;
        case COLOR_BLACK:
            fprintf(data_log, "black\n");
            break;
        case COLOR_WHITE:
            fprintf(data_log, "white\n");
            break;
        default:
            fprintf(data_log, "error\n");
            break;
        }
        fprintf(data_log, "\n");
    }



 // 2列目のデバイスの線に移動
    while(ev3_color_sensor_get_reflect(EV3_PORT_1) > BLACK_1);
    ev3_stp_cyc(LINE2R_ACROSS_CYCHDR);

    straight(30, ON_LINE_JUST);
    brake();
    tslp_tsk(100);

    lineturn_both(EV3_PORT_1, false, true);
    tslp_tsk(100);

    pd_ready(LINE_MEDIUM);
    ev3_sta_cyc(LINE1L_ACROSS_CYCHDR);
    while(ev3_color_sensor_get_reflect(EV3_PORT_2) > BLACK_2);
    ev3_stp_cyc(LINE1L_ACROSS_CYCHDR);

    straight(30, ON_LINE_1_RR);
    brake();
    tslp_tsk(100);

    turn_both(30, -80);
    lineturn_both(EV3_PORT_1, false, false);
    tslp_tsk(100);

 // 2列目
    // 変数初期化
    count = 0;
    for(int i = 0; i < 3; i++) {
        device_sum_rgb[i] = 0;
        for(int j = 0; j < 3; j++) {
            device_average_rgb[i][j] = 0;
        }
        for(int k = 0; k < 8; k++) {
            device_color_count[i][k] = 0;
        }
    }

    // 色読む
    for(int i = 2; i >= 0; i--) {
        pd_ready(LINE_SLOW);
        ev3_sta_cyc(LINE1R_ACROSS_CYCHDR);

        // リセット
        tslp_tsk(10);
        count = 0;
        device_sum_rgb[0] = 0;
        device_sum_rgb[1] = 0;
        device_sum_rgb[2] = 0;

        // グラフ　何段目　列名　設定
        fprintf(device_color_log, "Column:1,element:%d\n", i);
        fprintf(device_color_log, "R,G,B,sum\n");
        fprintf(data_log, "Column:1,element:%d\n", i);
        fprintf(data_log, "color,R,G,B,sum,min_diff->,red,blue,green,yellow,black,white\n");

        // 黒線の上の時だけ測る
        while(ev3_color_sensor_get_reflect(EV3_PORT_2) > AVERAGE_1);
        tslp_tsk(10);
        ht_nxt_color_sensor_measure_rgb(EV3_PORT_3, &rgb_3);
        tslp_tsk(10);

        while(ev3_color_sensor_get_reflect(EV3_PORT_2) <= AVERAGE_1) {
            ht_nxt_color_sensor_measure_rgb(EV3_PORT_3, &rgb_3);

            count++;
            device_sum_rgb[0] += rgb_3.r;
            device_sum_rgb[1] += rgb_3.g;
            device_sum_rgb[2] += rgb_3.b;

            device_color_count[i][surprise_judge_ht_color_device(3, rgb_3)] += 1; // 色のカウント　記録
            // RGBを全て記録
            fprintf(device_color_log, "%d,%d,%d,%d\n", rgb_3.r, rgb_3.g, rgb_3.b, rgb_3.r + rgb_3.g + rgb_3.b);
            tslp_tsk(10);
        }
        fprintf(device_color_log, "\n");
        fprintf(data_log, "count:%d\n\n", count); // ブロックの色を読んだ数
        // 平均を求める
        device_average_rgb[i][0] = device_sum_rgb[0] / count;
        device_average_rgb[i][1] = device_sum_rgb[1] / count;
        device_average_rgb[i][2] = device_sum_rgb[2] / count;
    }

    // 止まる
    ev3_stp_cyc(LINE1R_ACROSS_CYCHDR);
    brake();
    tslp_tsk(100);

    // 色を求める　ログを書く
    for(int i = 0; i < 4; i++) {
        block_color_result[i] = 0;
    }

    for (int i = 2; i >= 0; i--) {
        max = 0;
        sum = device_average_rgb[i][0] + device_average_rgb[i][1] + device_average_rgb[i][2];
        red_ratio = (double)device_average_rgb[i][0] / sum;
        green_ratio = (double)device_average_rgb[i][1] / sum;
        blue_ratio = (double)device_average_rgb[i][2] / sum;

        // 色名
        switch (i) {
        case 0:
            sprintf(color_name, "red");
            break;
        case 1:
            sprintf(color_name, "blue");
            break;
        case 2:
            sprintf(color_name, "green");
            break;
        case 3:
            sprintf(color_name, "yellow");
            break;
        case 4:
            sprintf(color_name, "black");
            break;
        case 5:
            sprintf(color_name, "white");
            break;
        default:
            fprintf(data_log, "error");
            break;
        }

        // 書き込み
        fprintf(data_log, "1 - %d: device\n", i);
        fprintf(data_log, "average_RGB\n");
        fprintf(data_log, "R,G,B,sum\n");
        fprintf(data_log, "%d,%d,%d,%d\n", device_average_rgb[i][0], device_average_rgb[i][1], device_average_rgb[i][2], sum);

        fprintf(data_log, "ratio_RGB\n");
        fprintf(data_log, "R,G,B\n");
        fprintf(data_log, "%1.2f,%1.2f,%1.2f\n", red_ratio, green_ratio, blue_ratio);

        fprintf(data_log, "block_color_count\n");
        for (int j = 0; j < 8; j++) {
            fprintf(data_log, "%d,%d\n", j, device_color_count[i][j]);

            // 一番多い色を求める
            if (max < device_color_count[i][j]) {
                max = device_color_count[i][j];
                device_color_result[i][1] = j;
            }
        }
        fprintf(data_log, "result,%d,", device_color_result[i][1]);
        switch (device_color_result[i][1]) {
        case COLOR_RED:
            fprintf(data_log, "red\n");
            break;
        case COLOR_BLUE:
            fprintf(data_log, "blue\n");
            break;
        case COLOR_GREEN:
            fprintf(data_log, "green\n");
            break;
        case COLOR_YELLOW:
            fprintf(data_log, "yellow\n");
            break;
        case COLOR_BLACK:
            fprintf(data_log, "black\n");
            break;
        case COLOR_WHITE:
            fprintf(data_log, "white\n");
            break;
        default:
            fprintf(data_log, "error\n");
            break;
        }
        fprintf(data_log, "\n");
    }

 //


    // 読んだ色の結果
    for(int i = 0; i < 3; i++) {
        fprintf(data_log, "%d,L,%d,R,%d\n", i + 1, device_color_result[i][0], device_color_result[i][1]);
    }


    // 音
    for(int i = 0; i < 3; i++) {
        for(int j = 0; j < 2; j++) {
            tslp_tsk(500);
            sound_play_color(device_color_result[i][j]);
        }
    }
    for(int i = 0; i < 3; i++) {
        for(int j = 0; j < 2; j++) {
            sound_play_color_keep[i] = device_color_result[i][j];
        }
    }
}

int surprise_judge_ht_color_device(int port, rgb_raw_t RGB_value) {
    int color_result;
    int sumRGB = RGB_value.r + RGB_value.g + RGB_value.b;
    double min_diff;
    rgb_ratio_t testRatio;
    testRatio.r = (double)RGB_value.r / sumRGB;
    testRatio.g = (double)RGB_value.b / sumRGB;
    testRatio.b = (double)RGB_value.b / sumRGB;
    testRatio.sum = sumRGB;
    // ↓一致率で比べる
    double red_diff = 0;
    double blue_diff = 0;
    double green_diff = 0;
    double yellow_diff = 0;
    double black_diff = 0;
    double white_diff = 0;
    switch(port) {
        case 4:
            red_diff    = match_rate(testRatio.r, Red_ratio_device_4.r)    + match_rate(testRatio.g, Red_ratio_device_4.g)    + match_rate(testRatio.b, Red_ratio_device_4.b)    + (fabs((double)testRatio.sum / Red_ratio_device_4.sum - 1.00) / 2);
            blue_diff   = match_rate(testRatio.r, Blue_ratio_device_4.r)   + match_rate(testRatio.g, Blue_ratio_device_4.g)   + match_rate(testRatio.b, Blue_ratio_device_4.b)   + (fabs((double)testRatio.sum / Blue_ratio_device_4.sum - 1.00) / 2);
            green_diff  = match_rate(testRatio.r, Green_ratio_device_4.r)  + match_rate(testRatio.g, Green_ratio_device_4.g)  + match_rate(testRatio.b, Green_ratio_device_4.b)  + (fabs((double)testRatio.sum / Green_ratio_device_4.sum - 1.00) / 2);
            yellow_diff = match_rate(testRatio.r, Yellow_ratio_device_4.r) + match_rate(testRatio.g, Yellow_ratio_device_4.g) + match_rate(testRatio.b, Yellow_ratio_device_4.b) + (fabs((double)testRatio.sum / Yellow_ratio_device_4.sum - 1.00) / 2);
            black_diff  = match_rate(testRatio.r, Black_ratio_device_4.r)  + match_rate(testRatio.g, Black_ratio_device_4.g)  + match_rate(testRatio.b, Black_ratio_device_4.b)  + (fabs((double)testRatio.sum / Black_ratio_device_4.sum - 1.00) / 2);
            white_diff  = match_rate(testRatio.r, White_ratio_device_4.r)  + match_rate(testRatio.g, White_ratio_device_4.g)  + match_rate(testRatio.b, White_ratio_device_4.b)  + (fabs((double)testRatio.sum / White_ratio_device_4.sum - 1.00) / 2);
            break;
        case 3:
            red_diff    = match_rate(testRatio.r, Red_ratio_device_3.r)    + match_rate(testRatio.g, Red_ratio_device_3.g)    + match_rate(testRatio.b, Red_ratio_device_3.b)    + (fabs((double)testRatio.sum / Red_ratio_device_3.sum - 1.00) / 2);
            blue_diff   = match_rate(testRatio.r, Blue_ratio_device_3.r)   + match_rate(testRatio.g, Blue_ratio_device_3.g)   + match_rate(testRatio.b, Blue_ratio_device_3.b)   + (fabs((double)testRatio.sum / Blue_ratio_device_3.sum - 1.00) / 2);
            green_diff  = match_rate(testRatio.r, Green_ratio_device_3.r)  + match_rate(testRatio.g, Green_ratio_device_3.g)  + match_rate(testRatio.b, Green_ratio_device_3.b)  + (fabs((double)testRatio.sum / Green_ratio_device_3.sum - 1.00) / 2);
            yellow_diff = match_rate(testRatio.r, Yellow_ratio_device_3.r) + match_rate(testRatio.g, Yellow_ratio_device_3.g) + match_rate(testRatio.b, Yellow_ratio_device_3.b) + (fabs((double)testRatio.sum / Yellow_ratio_device_3.sum - 1.00) / 2);
            black_diff  = match_rate(testRatio.r, Black_ratio_device_3.r)  + match_rate(testRatio.g, Black_ratio_device_3.g)  + match_rate(testRatio.b, Black_ratio_device_3.b)  + (fabs((double)testRatio.sum / Black_ratio_device_3.sum - 1.00) / 2);
            white_diff  = match_rate(testRatio.r, White_ratio_device_3.r)  + match_rate(testRatio.g, White_ratio_device_3.g)  + match_rate(testRatio.b, White_ratio_device_3.b)  + (fabs((double)testRatio.sum / White_ratio_device_3.sum - 1.00) / 2);
            break;
        default:
            break;
    }
    
    min_diff = red_diff;
    color_result = COLOR_RED;
    if(min_diff > blue_diff) {
        min_diff = blue_diff;
        color_result = COLOR_BLUE;
    }
    if(min_diff > green_diff) {
        min_diff = green_diff;
        color_result = COLOR_GREEN;
    }
    if(min_diff > yellow_diff) {
        min_diff = yellow_diff;
        color_result = COLOR_YELLOW;
    }
    if(min_diff > black_diff) {
        min_diff = black_diff;
        color_result = COLOR_BLACK;
    }
    if(min_diff > white_diff) {
        min_diff = white_diff;
        color_result = COLOR_WHITE;
    }

    // ログ
    switch(port) {
        case 4:
            fprintf(data_log, "%d,%d,%d,%d,%d,%1.2f,%1.2f,%1.2f,%1.2f,%1.2f,%1.2f,%1.2f\n", color_result, rgb_4.r, rgb_4.g, rgb_4.b, sumRGB, min_diff, red_diff, blue_diff, green_diff, yellow_diff, black_diff, white_diff);
            break;
        case 3:
            fprintf(data_log, "%d,%d,%d,%d,%d,%1.2f,%1.2f,%1.2f,%1.2f,%1.2f,%1.2f,%1.2f\n", color_result, rgb_3.r, rgb_3.g, rgb_3.b, sumRGB, min_diff, red_diff, blue_diff, green_diff, yellow_diff, black_diff, white_diff);
            break;
        default:
            break;
    }
    return color_result;
}

void surprise_part_get_device(int get_device_color, bool get_left_side, bool get_right_side, bool two_device_get) {
    color_get_device[0] = get_device_color;
    color_get_device[1] = get_device_color;

    // part_get_device();
    const int next_debice_angle = 350; // 次のデバイスまでの角度

    bool get_side, get_behind;

    bool loop = true;

    while (loop) {
        get_side = side_device_get(get_left_side, get_right_side); // 左右を拾う
        if(device_get_position != 0) {
            get_behind = behind_device_get(get_left_side, get_right_side); // 後ろを拾う
        } else {
            get_behind = false;
        }

        // 取れる黒のデバイスが1つもないとき
        if(get_side == false && get_behind == false) {
            ev3_motor_reset_counts(EV3_PORT_D);
            pd_ready(LINE_SLOW);
            ev3_sta_cyc(LINE_DEVICE_GET_CYCHDR);

            if (device_get_position != 2) {
                while (ev3_color_sensor_get_reflect(EV3_PORT_1) < WHITE_1);
                while (ev3_color_sensor_get_reflect(EV3_PORT_1) > AVERAGE_1);
                while (ev3_color_sensor_get_reflect(EV3_PORT_1) <= AVERAGE_1);
            } else {
                while (ev3_motor_get_counts(EV3_PORT_D) < next_debice_angle);
            }
            ev3_stp_cyc(LINE_DEVICE_GET_CYCHDR);
            brake();

            device_get_position++;
        }
        
        // ループ条件
        if(two_device_get) {
            loop = device_have[0] != true || device_have[1] != true;
        } else {
            loop = device_have[0] != true && device_have[1] != true;
        }
    }

    // コースの壁にデバイスが当たらないようにする
    arm_up_to_little_slow();

    if (device_get_position != 3) { // デバイスの3段目まで移動
        pd_ready(LINE_SLOW);
        ev3_sta_cyc(LINE_DEVICE_GET_CYCHDR);
        while(device_get_position != 2) {
            while (ev3_color_sensor_get_reflect(EV3_PORT_1) < WHITE_1);
            while (ev3_color_sensor_get_reflect(EV3_PORT_1) > AVERAGE_1);
            while (ev3_color_sensor_get_reflect(EV3_PORT_1) <= AVERAGE_1);
            device_get_position++;
        }
        ev3_motor_reset_counts(EV3_PORT_D);
        while (ev3_motor_get_counts(EV3_PORT_D) < next_debice_angle);
        ev3_stp_cyc(LINE_DEVICE_GET_CYCHDR);
        brake();

        device_get_position++;
    }

    color_get_device[0] = COLOR_BLACK;
    color_get_device[1] = COLOR_BLACK;

    return;
}

void surprise_part_get_device_front(int get_device_color) {
    const int next_debice_angle = 350; // 次のデバイスまでの角度
    const int on_line_just_limited = 130;
    const int get_device_front_angle = 30; // デバイスを拾うときに前に出る角度

    bool get_device = false; // 拾ったか

    // アームを閉じる
    arm_move(1);
    wait_cychdr_end();

    // タイヤが線の上に乗るよう移動
    ev3_motor_reset_counts(EV3_PORT_D);
    pd_ready(LINE_SLOW);
    ev3_sta_cyc(LINE_DEVICE_GET_CYCHDR);
    while (ev3_motor_get_counts(EV3_PORT_D) < on_line_just_limited);
    ev3_stp_cyc(LINE_DEVICE_GET_CYCHDR);
    brake();


    while (get_device == false) {
        // 左を取る
        bool left_device = device_color_result[device_get_position][0] == get_device_color; // 拾うデバイスが左にある

        // 右を取る
        bool right_device = device_color_result[device_get_position][1] == get_device_color; // 拾うデバイスが右にある

        get_device = left_device || right_device;

        if(get_device) {
            tslp_tsk(200);
            if(left_device) {
                turn_both(30, 92);
            } else if(right_device) {
                turn_both(30, -92);
            }
            brake();
            tslp_tsk(200);

            straight(20, get_device_front_angle);
            brake();

            arm_move(2);
            wait_cychdr_end();

            straight(-20, get_device_front_angle);
            brake();
            tslp_tsk(200);

            if(left_device) {
                lineturn_both(EV3_PORT_2, false, true);
            } else if(right_device) {
                turn_both(40, 75);
                lineturn_both(EV3_PORT_2, true, true);
            }
            brake();
            tslp_tsk(200);

            if(left_device) {
                device_color_result[device_get_position][0] = COLOR_NONE;
            } else if(right_device) {
                device_color_result[device_get_position][1] = COLOR_NONE;
            }
        }

        // 取れる黒のデバイスが1つもないとき
        if(get_device == false) {
            ev3_motor_reset_counts(EV3_PORT_D);
            pd_ready(LINE_SLOW);
            ev3_sta_cyc(LINE_DEVICE_GET_CYCHDR);

            while (ev3_color_sensor_get_reflect(EV3_PORT_1) < WHITE_1);
            while (ev3_color_sensor_get_reflect(EV3_PORT_1) > AVERAGE_1);
            while (ev3_color_sensor_get_reflect(EV3_PORT_1) <= AVERAGE_1);
            ev3_motor_reset_counts(EV3_PORT_D);
            while (ev3_motor_get_counts(EV3_PORT_D) < on_line_just_limited);

            ev3_stp_cyc(LINE_DEVICE_GET_CYCHDR);
            brake();

            device_get_position++;
        }
    }

    // コースの壁にデバイスが当たらないようにする
    arm_move(2);

    if (device_get_position != 3) { // デバイスの3段目まで移動
        pd_ready(LINE_SLOW);
        ev3_sta_cyc(LINE_DEVICE_GET_CYCHDR);
        while(device_get_position != 2) {
            while (ev3_color_sensor_get_reflect(EV3_PORT_1) < WHITE_1);
            while (ev3_color_sensor_get_reflect(EV3_PORT_1) > AVERAGE_1);
            while (ev3_color_sensor_get_reflect(EV3_PORT_1) <= AVERAGE_1);
            ev3_motor_reset_counts(EV3_PORT_D);
            while (ev3_motor_get_counts(EV3_PORT_D) < on_line_just_limited);
            device_get_position++;
        }
        ev3_motor_reset_counts(EV3_PORT_D);
        while (ev3_motor_get_counts(EV3_PORT_D) < next_debice_angle - ON_LINE_JUST);
        ev3_stp_cyc(LINE_DEVICE_GET_CYCHDR);
        brake();

        device_get_position++;
    }
    return;
}

void surprise_put_center_square(bool first_turn_left, bool last_turn_left) {
    //　ケーブルを置く
    if(first_turn_left) {
        turn_both(40, 90);
    } else {
        turn_both(40, -90);
    }
    brake();
    tslp_tsk(200);

    arm_move(4);

    wall_push(false);
    tslp_tsk(200);

    straight(30, 600);
    brake();
    tslp_tsk(200);

    arm_move(2);
    wait_cychdr_end();

    if(last_turn_left) {
        straight(-20, 450);
        brake();
        tslp_tsk(200);

        turn_both(40, 45);
        lineturn_both(EV3_PORT_1, true, true);
        tslp_tsk(200);
    } else {
        straight(-20, 370);
        brake();
        tslp_tsk(200);

        lineturn_both(EV3_PORT_2, false, false);
        tslp_tsk(200);
    }
    return;
}

void surprise_wait() {
    tslp_tsk(1000);
}
