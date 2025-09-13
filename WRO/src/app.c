#include "ev3api.h"
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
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

#if defined(BUILD_MODULE)
#include "module_cfg.h"
#else
#include "kernel_cfg.h"
#endif

#define DEBUG

#ifdef DEBUG
#define _debug(x) (x)
#else
#define _debug(x)
#endif

void main_task(intptr_t unused) {
    // tool_port_view();

    // 初期設定
    setting();


    // テスト
    while(false) {
        // color_ring_device[1] = COLOR_WHITE;
        // device_color_result[0][0] = COLOR_WHITE;
        // device_color_result[2][1] = COLOR_WHITE;
        if(ev3_button_is_pressed(ENTER_BUTTON)) {
            // part_put_device();

            // wait_cychdr_end();
            // rotation_reset_device(true);

            // surprise_onemore_device();

            // surprise_part_get_device_front(COLOR_WHITE);
            // surprise_goal_from_get_device();



            // surprise_block_color_allread();
            // surprise_device_color_allread();
            // device_get_position = 0;
            // surprise_part_get_device(COLOR_WHITE, true, true, true);
        }
    }

    //  スタート
    if(true) { // 1:ブロックを4つ読む
        arm_move(1);

        tank(20, 18, 0);
        while(ev3_color_sensor_get_reflect(EV3_PORT_2) > BLACK_2);
        ev3_motor_reset_counts(EV3_PORT_D);
        while(ev3_motor_get_counts(EV3_PORT_D) < 50);
        brake();
        tslp_tsk(100);

        
        // アームを開く
        wait_cychdr_end();
        arm_move(2);
 
        turn_one(30, 25, false);
        lineturn_one(EV3_PORT_2, true, false, false);
        tslp_tsk(100);

        straight(30, ON_LINE_JUST);
        brake();
        tslp_tsk(100);

        lineturn_both(EV3_PORT_2, false, false);
        tslp_tsk(100);

        tool_test_read_block();
    }
    if(true) { // 2:各色の枠に何度でデバイスを入れればよいか求める
        // その色が何個目のブロックかを求める
        for(int i = 0; i < 4; i++) {
            device_color_angle[block_color_result[i]] = i + 1;
        }
        // 色ごとに変換する
        switch(device_color_angle[COLOR_RED]) {    // 赤
            case 1:
                device_color_angle[COLOR_RED] = 270;
                break;
            case 2:
                device_color_angle[COLOR_RED] = 180;
                break;
            case 3:
                device_color_angle[COLOR_RED] = 90;
                break;
            case 4:
                device_color_angle[COLOR_RED] = 0;
                break;
            default:
                block_none[COLOR_RED] = true;
                break;
        }
        switch(device_color_angle[COLOR_BLUE]) {   // 青
            case 1:
                device_color_angle[COLOR_BLUE] = 90;
                break;
            case 2:
                device_color_angle[COLOR_BLUE] = 180;
                break;
            case 3:
                device_color_angle[COLOR_BLUE] = 270;
                break;
            case 4:
                device_color_angle[COLOR_BLUE] = 0;
                break;
            default:
                block_none[COLOR_BLUE] = true;
                break;
        }
        switch(device_color_angle[COLOR_YELLOW]) { // 黄
            case 1:
                device_color_angle[COLOR_YELLOW] = 90;
                break;
            case 2:
                device_color_angle[COLOR_YELLOW] = 0;
                break;
            case 3:
                device_color_angle[COLOR_YELLOW] = 270;
                break;
            case 4:
                device_color_angle[COLOR_YELLOW] = 180;
                break;
            default:
                block_none[COLOR_YELLOW] = true;
                break;
        }
        switch(device_color_angle[COLOR_GREEN]) {  // 緑
            case 1:
                device_color_angle[COLOR_GREEN] = 270;
                break;
            case 2:
                device_color_angle[COLOR_GREEN] = 0;
                break;
            case 3:
                device_color_angle[COLOR_GREEN] = 90;
                break;
            case 4:
                device_color_angle[COLOR_GREEN] = 180;
                break;
            default:
                block_none[COLOR_GREEN] = true;
                break;
        }
        // ログに記録
        fprintf(data_log, "\ndevice_color_angle\n");
        fprintf(data_log, "Red,%d\n", device_color_angle[COLOR_RED]);
        fprintf(data_log, "Blue,%d\n", device_color_angle[COLOR_BLUE]);
        fprintf(data_log, "Yellow,%d\n", device_color_angle[COLOR_YELLOW]);
        fprintf(data_log, "Green,%d\n", device_color_angle[COLOR_GREEN]);

        // 最初の4つのブロックで存在しなかった色を求める(赤青緑黄の中で)
        if(block_none[COLOR_RED] == true) {
            none_block_color = COLOR_RED;
        }
        if(block_none[COLOR_BLUE] == true) {
            none_block_color = COLOR_BLUE;
        }
        if(block_none[COLOR_GREEN] == true) {
            none_block_color = COLOR_GREEN;
        }
        if(block_none[COLOR_YELLOW] == true) {
            none_block_color = COLOR_YELLOW;
        }

        // 音確認
        // ev3_speaker_play_tone(NOTE_A4, 300);
        // tslp_tsk(1000);
        // sound_play_color(none_block_color);
    }
    if(true) { // 3:ケーブルまで移動
        // 曲がる
        lineturn_both(EV3_PORT_2, true, false);
        tslp_tsk(100);

        // ターンテーブルリセット
        wait_cychdr_end();
        rotation_reset_device(true);

        // ライントレース
        pd_ready(LINE_MEDIUM);
        ev3_sta_cyc(LINE2R_CYCHDR);

        while(ev3_color_sensor_get_reflect(EV3_PORT_1) < WHITE_1);
        while(ev3_color_sensor_get_reflect(EV3_PORT_1) > BLACK_1);
        pd_ready(LINE_FASTEST);
        for(int i = 0; i < 4; i++) {
            while(ev3_color_sensor_get_reflect(EV3_PORT_1) < WHITE_1);
            while(ev3_color_sensor_get_reflect(EV3_PORT_1) > BLACK_1);
        }
        ev3_motor_reset_counts(EV3_PORT_D);
        pd_ready(LINE_MEDIUM);
        while(ev3_motor_get_counts(EV3_PORT_D) < 550);

        ev3_stp_cyc(LINE2R_CYCHDR);
        brake();
        tslp_tsk(100);

        // ケーブル前の線に乗る
        turn_one(30, 37, false);
        brake();
        tslp_tsk(100);
        turn_one(30, -38, false);
        brake();
        tslp_tsk(100);
    }
    if(true) { // 4:ケーブルをとってデバイスを取るときのラインにのる
        // ケーブルを拾う
        part_get_cable(235);
        
        // アームをぎりぎりまで開く
        arm_move(3);



        // デバイスを拾う線に乗る
        straight(20, 35);
        brake();
        tslp_tsk(100);

        turn_one(30, 18, true);
        brake();
        tslp_tsk(100);
        turn_one(30, -18, true);
        brake();
        tslp_tsk(100);

        straight(-25, 270);
        brake();
        tslp_tsk(100);

        turn_both(30, 60);
        lineturn_both(EV3_PORT_2, true, true);
        tslp_tsk(200);
    }
    if(true) { // 6:赤、青の目標の角度代入
        deviceLR_target[0] = device_color_angle[COLOR_RED];
        deviceLR_target[1] = device_color_angle[COLOR_BLUE];
    }
    if(true) { // 5:デバイスの色を読む
        tool_test_read_device();
    }
    if(true) { // 7:デバイスを拾う
        device_get_position = 1;// 現在地
        part_get_device();

    }
    if(true) { // 8:1回目のデバイスを置く直前のラインまで移動 
        // 壁にデバイスが当たらないように上げる
        // wait_cychdr_end();
        // arm_move(2);  

        // ちょいライントレース
        // ev3_motor_reset_counts(EV3_PORT_D);
        // pd_ready(LINE_SLOW);
        // ev3_sta_cyc(LINE2L_ACROSS_CYCHDR);
        // while(ev3_motor_get_counts(EV3_PORT_D) < 0);
        // ev3_stp_cyc(LINE2L_ACROSS_CYCHDR);
        // brake();
        // tslp_tsk(100);

        // 左折
        turn_one(60, 45, false);
        lineturn_one(EV3_PORT_2, true, false, false);
        tslp_tsk(100);

        // ターンテーブルリセット
        rotation_reset_device(false);
        
        // ライントレース
        pd_ready(LINE_FAST);
        ev3_sta_cyc(LINE2R_CYCHDR);
        while(ev3_color_sensor_get_reflect(EV3_PORT_1) > BLACK_1);
        ev3_motor_reset_counts(EV3_PORT_D);
        pd_ready(LINE_SLOW);
        while(ev3_motor_get_counts(EV3_PORT_D) < ON_LINE_1_LR + 10);
        ev3_stp_cyc(LINE2R_CYCHDR);
        brake();
        tslp_tsk(100);

        // 左折
        turn_both(30, 45);
        lineturn_both(EV3_PORT_1, true, false);
        tslp_tsk(100);

        // デバイスを置く直前のラインへ移動
        pd_ready(LINE_FAST);
        ev3_sta_cyc(LINE1R_ACROSS_CYCHDR);
        for(int i = 0; i < 2; i++) {
            while(ev3_color_sensor_get_reflect(EV3_PORT_2) < WHITE_2);
            while(ev3_color_sensor_get_reflect(EV3_PORT_2) > BLACK_2);
        }
        pd_ready(LINE_SLOW);
        ev3_motor_reset_counts(EV3_PORT_D);
        while(ev3_motor_get_counts(EV3_PORT_D) < ON_LINE_JUST);
        ev3_stp_cyc(LINE1R_ACROSS_CYCHDR);
        brake();
        tslp_tsk(100);

        turn_both(30, -45);
        lineturn_both(EV3_PORT_1, false, true);
        tslp_tsk(100);
    }
    if(true) { // 9:デバイスを赤と青に入れる　コードを置く
        part_put_device();
        wait_cychdr_end();
        rotation_reset_device(true);
    } else { // 2回目から始める場合
        device_color_angle[COLOR_YELLOW] = 0;
        device_color_angle[COLOR_GREEN] = 90;
        device_color_result[0][0] = COLOR_NONE;
        device_color_result[0][1] = COLOR_WHITE;
        device_color_result[1][0] = COLOR_WHITE;
        device_color_result[1][1] = COLOR_NONE;
        device_color_result[2][0] = COLOR_BLACK;
        device_color_result[2][1] = COLOR_BLACK;
        
        rotation_reset_device(true);
        wait_cychdr_end();
    }
    if(true) { // 10:デバイスを取る位置まで移動
        // 左折
        turn_both(40, 45);
        lineturn_both(EV3_PORT_1, true, false);
        tslp_tsk(100);

        // ライントレース
        pd_ready(LINE_FAST);
        ev3_sta_cyc(LINE1R_ACROSS_CYCHDR);
        for(int i = 0; i < 2; i++) {
            while(ev3_color_sensor_get_reflect(EV3_PORT_2) < WHITE_2);
            while(ev3_color_sensor_get_reflect(EV3_PORT_2) > BLACK_2);
        }
        ev3_stp_cyc(LINE1R_ACROSS_CYCHDR);
        straight(30, ON_LINE_2_LR);
        brake();
        tslp_tsk(100);

        // 左折
        lineturn_both(EV3_PORT_2, true, false);
        tslp_tsk(100);

        // ライントレース
        pd_ready(LINE_FAST);
        ev3_sta_cyc(LINE2R_CYCHDR);
        while(ev3_color_sensor_get_reflect(EV3_PORT_1) < WHITE_1);
        while(ev3_color_sensor_get_reflect(EV3_PORT_1) > BLACK_1);
        ev3_stp_cyc(LINE2R_CYCHDR);
        straight(20, ON_LINE_2_LL);
        brake();
        tslp_tsk(200);

        // デバイスを取るラインに乗る
        // 左折
        turn_both(40, 80);
        lineturn_both(EV3_PORT_2, true, true);
        tslp_tsk(100);

        // アームを開く
        arm_move(3);

        // デバイス
        part_linetrace_to_device_get_place();
    }
    if(true) { // 11:緑、黄の目標の角度代入
        deviceLR_target[0] = device_color_angle[COLOR_YELLOW];
        deviceLR_target[1] = device_color_angle[COLOR_GREEN];
    }
    if(true) { // 12:デバイスを拾う
        device_get_position = 0;// 現在地
        part_get_device();
    }
    if(true) { // 13:ケーブルの前の線に乗る
        // ケーブルを拾えるようにアームをたたむ
        rotation_reset_device(true);

        // 線までライントレース
        pd_ready(LINE_SLOW);
        ev3_sta_cyc(LINE_DEVICE_GET_CYCHDR);
        while (ev3_color_sensor_get_reflect(EV3_PORT_1) < WHITE_1);
        while (ev3_color_sensor_get_reflect(EV3_PORT_1) > BLACK_1);
        ev3_stp_cyc(LINE_DEVICE_GET_CYCHDR);

        // ちょっと進んで左折
        straight(30, 30);
        brake();
        tslp_tsk(100);

        turn_both(40, -70);
        lineturn_both(EV3_PORT_1, false, true);
        tslp_tsk(100);
    }
    if(true) { // 14:ケーブルをとる
        part_get_cable(220);
        
        tslp_tsk(300);
        straight(-30, 200);
        brake();
        tslp_tsk(100);
    }
    if(true) { // 15:2回目のデバイスを置く直前のラインまで移動
        // 直線移動するラインに乗る
        turn_one(60, 88, true);
        brake();
        tslp_tsk(100);
        turn_one(60, 47, false);
        lineturn_one(EV3_PORT_2, true, false, false);
        tslp_tsk(200);

        // ライントレースで緑、黄側までくる
        ev3_motor_reset_counts(EV3_PORT_D);
        pd_ready(LINE_MEDIUM);
        ev3_sta_cyc(LINE2R_CYCHDR);
        while(ev3_color_sensor_get_reflect(EV3_PORT_1) < WHITE_1);
        while(ev3_color_sensor_get_reflect(EV3_PORT_1) > BLACK_1);
        pd_ready(LINE_FASTEST);
        for(int i = 0; i < 3; i++) {
            while(ev3_color_sensor_get_reflect(EV3_PORT_1) < WHITE_1);
            while(ev3_color_sensor_get_reflect(EV3_PORT_1) > BLACK_1);
        }
        pd_ready(LINE_FAST);
        ev3_sta_cyc(LINE2R_CYCHDR);
        while(ev3_color_sensor_get_reflect(EV3_PORT_1) < WHITE_1);
        while(ev3_color_sensor_get_reflect(EV3_PORT_1) > BLACK_1);

        pd_ready(LINE_SLOW);
        ev3_motor_reset_counts(EV3_PORT_D);
        while(ev3_motor_get_counts(EV3_PORT_D) < ON_LINE_2_LR);
        ev3_stp_cyc(LINE2R_CYCHDR);
        brake();
        tslp_tsk(100);

        // 左折
        turn_both(40, 45);
        lineturn_both(EV3_PORT_2, true, false);
        tslp_tsk(100);

        pd_ready(LINE_FAST);
        ev3_sta_cyc(LINE2R_CYCHDR);
        for(int i = 0; i < 2; i++) {
            while(ev3_color_sensor_get_reflect(EV3_PORT_1) < WHITE_1);
            while(ev3_color_sensor_get_reflect(EV3_PORT_1) > BLACK_1);
        }
        pd_ready(LINE_SLOW);
        ev3_motor_reset_counts(EV3_PORT_D);
        
        while(ev3_motor_get_counts(EV3_PORT_D) < ON_LINE_JUST);
        ev3_stp_cyc(LINE2R_CYCHDR);
        brake();
        tslp_tsk(200);

        // 左折
        lineturn_both(EV3_PORT_1, true, true);
        tslp_tsk(100);
    }
    if(true) { // 16:デバイスを緑と黄に入れる　コードを置く
        part_put_device();
        
        wait_cychdr_end();
        rotation_device(45);
    }
    if(true) { // 17:ゴールする
        // アームをたたむ
        arm_move(1);

        // 右折
        tslp_tsk(100);
        turn_both(50, -90);
        brake();
        tslp_tsk(100);

        // バック
        straight(-100, 700);
        wall_push(false);
        straight(30, 60);
        brake();

        // 壁沿いにゴール
        turn_both(50, 87);
        brake();
        tslp_tsk(100);

        straight(-100, 600);
        wall_push(false);

        // // 壁から離れる
        // turn_one(20, -10, false);
        // brake();
        // tslp_tsk(100);
        // turn_one(20, 8, false);
        // brake();
        // tslp_tsk(100);
        // straight(-10, 30);
        // brake();
    }
 
    // 終わり
    log_close();
    exit(0);
    return;
}


void exit_cychdr(intptr_t unused) {
    if(ev3_button_is_pressed(DOWN_BUTTON)) {
        lcd_reset();
        ev3_lcd_draw_string("END", 0, 30);
        log_close();

        for(; ;) {
            ev3_motor_stop(EV3_PORT_A, true);
            ev3_motor_stop(EV3_PORT_B, true);
            ev3_motor_stop(EV3_PORT_C, true);
            ev3_motor_stop(EV3_PORT_D, true);
        }
    }
    return;
}
