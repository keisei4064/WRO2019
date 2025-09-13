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

void surprise_lineturn_after_put_device(bool left) {
    tslp_tsk(100);
    if(left) {
        turn_both(40, 45);
        lineturn_both(EV3_PORT_1, true, false);
    } else {
        turn_both(40, -60);
        lineturn_both(EV3_PORT_2, false, false);
    }
    tslp_tsk(200);
    return;
}

void surprise_move_device_put2_to_cable1() {
    //右曲がり
    surprise_lineturn_after_put_device(false);

    //ライントレース
    ev3_motor_reset_counts(EV3_PORT_D);
    pd_ready(LINE_MEDIUM);
    ev3_sta_cyc(LINE2R_CYCHDR);
    while(ev3_color_sensor_get_reflect(EV3_PORT_1) < WHITE_1);
    while(ev3_color_sensor_get_reflect(EV3_PORT_1) > BLACK_1);
    while(ev3_color_sensor_get_reflect(EV3_PORT_1) < WHITE_1);
    while(ev3_color_sensor_get_reflect(EV3_PORT_1) > BLACK_1);
    ev3_stp_cyc(LINE2R_CYCHDR);
    brake();

    //左曲がり
    straight(20,ON_LINE_2_LR);
    lineturn_both(EV3_PORT_2,true,false);
    
    // ライントレースで奥の線まで移動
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
    pd_ready(LINE_MEDIUM);
    ev3_sta_cyc(LINE2R_CYCHDR);
    while(ev3_color_sensor_get_reflect(EV3_PORT_1) < WHITE_1);
    while(ev3_color_sensor_get_reflect(EV3_PORT_1) > BLACK_1);
    
    ev3_stp_cyc(LINE2R_CYCHDR);
    brake();
}

void surprise_onemore_device() {
    surprise_move_device_put2_to_cable1();

    // デバイスを取るラインに乗る
    straight(30, ON_LINE_2_LL);
    brake();
    tslp_tsk(200);
    turn_both(30, 80);
    lineturn_both(EV3_PORT_2, true, true);
    tslp_tsk(100);
    
    part_linetrace_to_device_get_place();
}

void surprise_goal_from_get_device() {
    // ちょいライントレース
    ev3_motor_reset_counts(EV3_PORT_2);
    pd_ready(LINE_SLOW);
    ev3_sta_cyc(LINE2L_ACROSS_CYCHDR);
    while(ev3_motor_get_counts(EV3_PORT_D) < 180);
    ev3_stp_cyc(LINE2L_ACROSS_CYCHDR);
    brake();
    tslp_tsk(100);

    // 右折
    turn_one(40, 45, false);
    lineturn_one(EV3_PORT_2, true, false, false);
    tslp_tsk(100);

    // ターンテーブル回す
    rotation_device(calc_diff_turntable(45));

    // ライントレース
    pd_ready(LINE_MEDIUM);
    ev3_sta_cyc(LINE2R_CYCHDR);
    while(ev3_color_sensor_get_reflect(EV3_PORT_1) < WHITE_1);
    while(ev3_color_sensor_get_reflect(EV3_PORT_1) > BLACK_1);
    pd_ready(LINE_FASTEST);

    for(int i = 0; i < 3; i++) {
        while(ev3_color_sensor_get_reflect(EV3_PORT_1) < WHITE_1);
        while(ev3_color_sensor_get_reflect(EV3_PORT_1) > BLACK_1);
    }
    pd_ready(LINE_MEDIUM);
    while(ev3_color_sensor_get_reflect(EV3_PORT_1) < WHITE_1);
    while(ev3_color_sensor_get_reflect(EV3_PORT_1) > BLACK_1);

    ev3_stp_cyc(LINE2R_CYCHDR);
    brake();
    tslp_tsk(100);

    
    // アーム閉じる
    arm_move(1);

    // 壁に沿ってゴール
    turn_one(20, -15, false);
    
    wall_push(true);

    // 壁から離れる
    turn_one(20, -12, true);
    brake();
    tslp_tsk(100);
    turn_one(20, 7, true);
    brake();
    tslp_tsk(100);

    // wall_push(true);
    // straight(-10, 25);
    // brake();

}

void surprise_goal_with_color() {

    //バック
    straight(-30,50);
    while(ev3_color_sensor_get_reflect(EV3_PORT_1) > BLACK_1);

    //右曲がり
    straight(20,ON_LINE_1_LR);
    turn_both(30,-45);
    lineturn_both(EV3_PORT_2,false,false);

    //ライントレース
    ev3_motor_reset_counts(EV3_PORT_D);
    pd_ready(LINE_MEDIUM);
    ev3_sta_cyc(LINE2R_CYCHDR);
    while(ev3_color_sensor_get_reflect(EV3_PORT_1) < WHITE_1);
    while(ev3_color_sensor_get_reflect(EV3_PORT_1) > BLACK_1);
    while(ev3_color_sensor_get_reflect(EV3_PORT_1) < WHITE_1);
    while(ev3_color_sensor_get_reflect(EV3_PORT_1) > BLACK_1);
    ev3_stp_cyc(LINE2R_CYCHDR);
    brake();

    //右曲がり
    straight(20,ON_LINE_1_RR);
    lineturn_both(EV3_PORT_1,false,false);

    //ライントレース
    ev3_motor_reset_counts(EV3_PORT_D);
    pd_ready(LINE_MEDIUM);
    ev3_sta_cyc(LINE1R_CYCHDR);
    while(ev3_color_sensor_get_reflect(EV3_PORT_2) < WHITE_1);
    while(ev3_color_sensor_get_reflect(EV3_PORT_2) > BLACK_1);
   
    ev3_stp_cyc(LINE1R_CYCHDR);
    straight(30,70);
    brake();
    
    //壁あて
    turn_both(30,-110);

    //壁ぞいゴール
    straight(-30,50);
    while(ev3_motor_get_power(EV3_PORT_D)<0);
    brake();
    tslp_tsk(200);
    straight(30,30);
    turn_one(20,30,false);
    straight(100,400);
    wall_push(true);
    brake();
}

void surprise_linetrace_lineturn_one_from_middle_line(bool left_side, bool turn_left) {
    pd_ready(LINE_FAST);
    ev3_motor_reset_counts(EV3_PORT_D);
    if(left_side) {
        ev3_sta_cyc(LINE1R_ACROSS_CYCHDR);
    } else {
        ev3_sta_cyc(LINE2R_ACROSS_CYCHDR);
    }

    if(turn_left) {
        while(ev3_motor_get_counts(EV3_PORT_D) < 455);
    } else {
        while(ev3_motor_get_counts(EV3_PORT_D) < 485);
    }

    if(left_side) {
        ev3_stp_cyc(LINE1R_ACROSS_CYCHDR);
    } else {
        ev3_stp_cyc(LINE2R_ACROSS_CYCHDR);
    }
    brake();
    tslp_tsk(100);

    if(turn_left) {
        turn_one(60, 70, false);
        lineturn_one(EV3_PORT_2, true, false, false);
    } else {
        turn_one(60, -70, false);
        lineturn_one(EV3_PORT_1, false, false, false);
    }
    tslp_tsk(100);
    return;
}
