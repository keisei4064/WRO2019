/* モーターで動く基本動作 */
#include "ev3api.h"
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#include "variables.h"
#include "sound.h"
#include "color_sensor.h"
#include "move_base.h"
#include "other.h"
#include "surprise.h"
#include "surprise_move.h"

void straight(int power, int angle) {
    if(angle != 0) CDreset();

    ev3_motor_set_power(EV3_PORT_C, power * -1);
    ev3_motor_set_power(EV3_PORT_D, power);

    if(angle != 0) while(angle > abs((ev3_motor_get_counts(EV3_PORT_C) * -1 + ev3_motor_get_counts(EV3_PORT_D))) / 2);
    
    return;
}

void tank(int C_power, int D_power, int angle) {
    if(angle != 0) CDreset();

    ev3_motor_set_power(EV3_PORT_C, C_power * -1);
    ev3_motor_set_power(EV3_PORT_D, D_power);

    if(angle != 0) while(angle > abs((ev3_motor_get_counts(EV3_PORT_C) * -1 + ev3_motor_get_counts(EV3_PORT_D))) / 2);

    return;
}

void brake(){
    ev3_motor_stop(EV3_PORT_D, true);
    ev3_motor_stop(EV3_PORT_C, true);
}

void brake_perfect(){
    ev3_motor_stop(EV3_PORT_D, true);
    ev3_motor_reset_counts(EV3_PORT_C);
    while(ev3_motor_get_counts(EV3_PORT_C) > -45);
    ev3_motor_stop(EV3_PORT_C, true);
}

void CDreset() {
    ev3_motor_reset_counts(EV3_PORT_C);
    ev3_motor_reset_counts(EV3_PORT_D);
}

void turn_both(int power,int turn_angle){
    int angle;
    CDreset();

    //モーターを回転させる角度 = 車幅(mm) ÷ タイヤの直系(mm) × 曲がりたい角度
    angle =  turn_motor_angle_calculate(turn_angle);
    angle = abs(angle);

    if (turn_angle > 0){
        ev3_motor_set_power(EV3_PORT_C,power);
        ev3_motor_set_power(EV3_PORT_D,power);
    } else {
        ev3_motor_set_power(EV3_PORT_C,power * -1);
        ev3_motor_set_power(EV3_PORT_D,power * -1);
    }
    while(angle > (abs(ev3_motor_get_counts(EV3_PORT_C)) + abs(ev3_motor_get_counts(EV3_PORT_D))) / 2);
}

void turn_one(int power, int turn_angle, bool back){
    int angle;
    CDreset();

    //モーターを回転させる角度 = 車幅(mm) ÷ タイヤの直系(mm) × 曲がりたい角度
    angle = turn_motor_angle_calculate(turn_angle);
    //片輪だから2倍
    angle = abs(angle) * 2;

    if (back == 0){// 前にターン
        if (turn_angle > 0){
            ev3_motor_stop(EV3_PORT_C,true);
            ev3_motor_set_power(EV3_PORT_D,power);
        } else {
            ev3_motor_stop(EV3_PORT_D,true);
            ev3_motor_set_power(EV3_PORT_C,power * -1);
        }
    } else { // バックでターン
        if (turn_angle > 0){
            ev3_motor_stop(EV3_PORT_D,true);
            ev3_motor_set_power(EV3_PORT_C,power);
        } else {
            ev3_motor_stop(EV3_PORT_C,true);
            ev3_motor_set_power(EV3_PORT_D,power * -1);
        }
    }
    while(angle > abs(ev3_motor_get_counts(EV3_PORT_C)) + abs(ev3_motor_get_counts(EV3_PORT_D)));
}

void lineturn_both(sensor_port_t port, bool move_left, bool line_left) {
    if (move_left){// 左に曲がる
        if(line_left) { // 線の左側に合わせる
            ev3_motor_set_power(EV3_PORT_C, 40);
            ev3_motor_set_power(EV3_PORT_D, 40);
            if(port == EV3_PORT_1) while(ev3_color_sensor_get_reflect(EV3_PORT_1) > BLACK_1); // WHITE_1
            if(port == EV3_PORT_2) while(ev3_color_sensor_get_reflect(EV3_PORT_2) > BLACK_2); // WHITE_2

            ev3_motor_set_power(EV3_PORT_C, 10);
            ev3_motor_set_power(EV3_PORT_D, 10);
            if(port == EV3_PORT_1) while(ev3_color_sensor_get_reflect(EV3_PORT_1) > BLACK_1);
            if(port == EV3_PORT_2) while(ev3_color_sensor_get_reflect(EV3_PORT_2) > BLACK_2);
            if(port == EV3_PORT_1) while(ev3_color_sensor_get_reflect(EV3_PORT_1) < AVERAGE_1);
            if(port == EV3_PORT_2) while(ev3_color_sensor_get_reflect(EV3_PORT_2) < AVERAGE_2);
            brake();
            tslp_tsk(30);

            ev3_motor_set_power(EV3_PORT_C, -10);
            ev3_motor_set_power(EV3_PORT_D, -10);
            if(port == EV3_PORT_1) while(ev3_color_sensor_get_reflect(EV3_PORT_1) > AVERAGE_1);
            if(port == EV3_PORT_2) while(ev3_color_sensor_get_reflect(EV3_PORT_2) > AVERAGE_2);
        } else { // 線の右に合わせるとき
            ev3_motor_set_power(EV3_PORT_C, 25);
            ev3_motor_set_power(EV3_PORT_D, 25);
            if(port == EV3_PORT_1) while(ev3_color_sensor_get_reflect(EV3_PORT_1) > BLACK_1); // WHITE_1
            if(port == EV3_PORT_2) while(ev3_color_sensor_get_reflect(EV3_PORT_2) > BLACK_2); // WHITE_2
            
            brake();
            tslp_tsk(0);

            ev3_motor_set_power(EV3_PORT_C, -10);
            ev3_motor_set_power(EV3_PORT_D, -10);
            if(port == EV3_PORT_1) while(ev3_color_sensor_get_reflect(EV3_PORT_1) < AVERAGE_1);
            if(port == EV3_PORT_2) while(ev3_color_sensor_get_reflect(EV3_PORT_2) < AVERAGE_2);
        }
        brake();
        tslp_tsk(100);

    } else {// 右に曲がる
        if(line_left) { // 線の左側に合わせる
            ev3_motor_set_power(EV3_PORT_C, -25);
            ev3_motor_set_power(EV3_PORT_D, -25);
            if(port == EV3_PORT_1) while(ev3_color_sensor_get_reflect(EV3_PORT_1) > BLACK_1); // WHITE_1
            if(port == EV3_PORT_2) while(ev3_color_sensor_get_reflect(EV3_PORT_2) > BLACK_2); // WHITE_2

            brake();
            tslp_tsk(10);

            ev3_motor_set_power(EV3_PORT_C, 10);
            ev3_motor_set_power(EV3_PORT_D, 10);
            if (port == EV3_PORT_1) while(ev3_color_sensor_get_reflect(EV3_PORT_1) < AVERAGE_1);
            if (port == EV3_PORT_2) while(ev3_color_sensor_get_reflect(EV3_PORT_2) < AVERAGE_2);
        } else { // 線の右に合わせる
            ev3_motor_set_power(EV3_PORT_C, -40);
            ev3_motor_set_power(EV3_PORT_D, -40);
            if(port == EV3_PORT_1) while(ev3_color_sensor_get_reflect(EV3_PORT_1) > BLACK_1); // WHITE_1
            if(port == EV3_PORT_2) while(ev3_color_sensor_get_reflect(EV3_PORT_2) > BLACK_2); // WHITE_2

            ev3_motor_set_power(EV3_PORT_C, -10);
            ev3_motor_set_power(EV3_PORT_D, -10);
            if(port == EV3_PORT_1) while(ev3_color_sensor_get_reflect(EV3_PORT_1) > BLACK_1);
            if(port == EV3_PORT_2) while(ev3_color_sensor_get_reflect(EV3_PORT_2) > BLACK_2);
            if(port == EV3_PORT_1) while(ev3_color_sensor_get_reflect(EV3_PORT_1) < AVERAGE_1);
            if(port == EV3_PORT_2) while(ev3_color_sensor_get_reflect(EV3_PORT_2) < AVERAGE_2);
            brake();
            tslp_tsk(30);

            ev3_motor_set_power(EV3_PORT_C, 10);
            ev3_motor_set_power(EV3_PORT_D, 10);
            if(port == EV3_PORT_1) while(ev3_color_sensor_get_reflect(EV3_PORT_1) > AVERAGE_1);
            if(port == EV3_PORT_2) while(ev3_color_sensor_get_reflect(EV3_PORT_2) > AVERAGE_2);
        }
        brake();
        tslp_tsk(100);
    }
    return;
}

void lineturn_one(sensor_port_t port, bool move_left, bool line_left, bool back) {
    if(! back) {// 前にターン
        if(move_left){// 左に曲がる

            if(line_left) { // 線の左側に合わせる
                ev3_motor_stop(EV3_PORT_C, true);
                ev3_motor_set_power(EV3_PORT_D, 40);
                if(port == EV3_PORT_1) while(ev3_color_sensor_get_reflect(EV3_PORT_1) > BLACK_1);
                if(port == EV3_PORT_2) while(ev3_color_sensor_get_reflect(EV3_PORT_2) > BLACK_2);

                ev3_motor_set_power(EV3_PORT_D, 10);
                if(port == EV3_PORT_1) while(ev3_color_sensor_get_reflect(EV3_PORT_1) > BLACK_1);
                if(port == EV3_PORT_2) while(ev3_color_sensor_get_reflect(EV3_PORT_2) > BLACK_2);
                if(port == EV3_PORT_1) while(ev3_color_sensor_get_reflect(EV3_PORT_1) < AVERAGE_1);
                if(port == EV3_PORT_2) while(ev3_color_sensor_get_reflect(EV3_PORT_2) < AVERAGE_2);
                brake();
                tslp_tsk(100);

                ev3_motor_set_power(EV3_PORT_D, -10);
                if(port == EV3_PORT_1) while(ev3_color_sensor_get_reflect(EV3_PORT_1) > AVERAGE_1);
                if(port == EV3_PORT_2) while(ev3_color_sensor_get_reflect(EV3_PORT_2) > AVERAGE_2);
            } else { // 線の右に合わせる
                ev3_motor_stop(EV3_PORT_C, true);
                ev3_motor_set_power(EV3_PORT_D, 30);
                if(port == EV3_PORT_1) while(ev3_color_sensor_get_reflect(EV3_PORT_1) > BLACK_1);
                if(port == EV3_PORT_2) while(ev3_color_sensor_get_reflect(EV3_PORT_2) > BLACK_2);

                brake();
                tslp_tsk(100);

                ev3_motor_set_power(EV3_PORT_D, -10);
                if(port == EV3_PORT_1) while(ev3_color_sensor_get_reflect(EV3_PORT_1) < AVERAGE_1);
                if(port == EV3_PORT_2) while(ev3_color_sensor_get_reflect(EV3_PORT_2) < AVERAGE_2);
            }
            brake();
            tslp_tsk(100);

        } else {// 右に曲がる
            if(line_left) { // 線の左側に合わせる
                ev3_motor_stop(EV3_PORT_D, true);
                ev3_motor_set_power(EV3_PORT_C, -30);
                if(port == EV3_PORT_1) while(ev3_color_sensor_get_reflect(EV3_PORT_1) > BLACK_1);
                if(port == EV3_PORT_2) while(ev3_color_sensor_get_reflect(EV3_PORT_2) > BLACK_2);

                brake();
                tslp_tsk(100);
                ev3_motor_set_power(EV3_PORT_C, 10);
                if (port == EV3_PORT_1) while(ev3_color_sensor_get_reflect(EV3_PORT_1) < AVERAGE_1);
                if (port == EV3_PORT_2) while(ev3_color_sensor_get_reflect(EV3_PORT_2) < AVERAGE_2);
            } else { // 線の右に合わせるとき
                ev3_motor_stop(EV3_PORT_D, true);
                ev3_motor_set_power(EV3_PORT_C, -40);
                if(port == EV3_PORT_1) while(ev3_color_sensor_get_reflect(EV3_PORT_1) > BLACK_1);
                if(port == EV3_PORT_2) while(ev3_color_sensor_get_reflect(EV3_PORT_2) > BLACK_2);

                ev3_motor_set_power(EV3_PORT_C, -10);
                if(port == EV3_PORT_1) while(ev3_color_sensor_get_reflect(EV3_PORT_1) > BLACK_1);
                if(port == EV3_PORT_2) while(ev3_color_sensor_get_reflect(EV3_PORT_2) > BLACK_2);
                if(port == EV3_PORT_1) while(ev3_color_sensor_get_reflect(EV3_PORT_1) < AVERAGE_1);
                if(port == EV3_PORT_2) while(ev3_color_sensor_get_reflect(EV3_PORT_2) < AVERAGE_2);
                brake();
                tslp_tsk(100);

                ev3_motor_set_power(EV3_PORT_C, 10);
                if(port == EV3_PORT_1) while(ev3_color_sensor_get_reflect(EV3_PORT_1) > AVERAGE_1);
                if(port == EV3_PORT_2) while(ev3_color_sensor_get_reflect(EV3_PORT_2) > AVERAGE_2);
            }
            brake();
            tslp_tsk(100);
        }

    } else {// バックでターン
        if(move_left){// 左に曲がる
            ev3_motor_stop(EV3_PORT_D, true);
            ev3_motor_set_power(EV3_PORT_C, 30);
            if(port == EV3_PORT_1) while(ev3_color_sensor_get_reflect(EV3_PORT_1) > BLACK_1);
            if(port == EV3_PORT_2) while(ev3_color_sensor_get_reflect(EV3_PORT_2) > BLACK_2);
            
            if(line_left) { // 線の右側に合わせる
                ev3_motor_set_power(EV3_PORT_C, 10);
                if(port == EV3_PORT_1) while(ev3_color_sensor_get_reflect(EV3_PORT_1) > BLACK_1);
                if(port == EV3_PORT_2) while(ev3_color_sensor_get_reflect(EV3_PORT_2) > BLACK_2);
                if(port == EV3_PORT_1) while(ev3_color_sensor_get_reflect(EV3_PORT_1) < AVERAGE_1);
                if(port == EV3_PORT_2) while(ev3_color_sensor_get_reflect(EV3_PORT_2) < AVERAGE_2);
                brake();
                tslp_tsk(100);

                ev3_motor_set_power(EV3_PORT_C, -10);
                if(port == EV3_PORT_1) while(ev3_color_sensor_get_reflect(EV3_PORT_1) > AVERAGE_1);
                if(port == EV3_PORT_2) while(ev3_color_sensor_get_reflect(EV3_PORT_2) > AVERAGE_2);
            } else { // 線の左に合わせるとき
                brake();
                tslp_tsk(100);

                ev3_motor_set_power(EV3_PORT_C, -10);
                if (port == EV3_PORT_1) while(ev3_color_sensor_get_reflect(EV3_PORT_1) < AVERAGE_1);
                if (port == EV3_PORT_2) while(ev3_color_sensor_get_reflect(EV3_PORT_2) < AVERAGE_2);
            }
            brake();
            tslp_tsk(100);

        } else { // 右に曲がる
            ev3_motor_stop(EV3_PORT_C, true);
            ev3_motor_set_power(EV3_PORT_D, -30);
            if(port == EV3_PORT_1) while(ev3_color_sensor_get_reflect(EV3_PORT_1) > BLACK_1);
            if(port == EV3_PORT_2) while(ev3_color_sensor_get_reflect(EV3_PORT_2) > BLACK_2);

            if(line_left) { // 線の左側に合わせる
                brake();
                tslp_tsk(100);

                ev3_motor_set_power(EV3_PORT_D, 10);
                if(port == EV3_PORT_1) while(ev3_color_sensor_get_reflect(EV3_PORT_1) < AVERAGE_1);
                if(port == EV3_PORT_2) while(ev3_color_sensor_get_reflect(EV3_PORT_2) < AVERAGE_2);

            } else { // 線の右に合わせるとき
                ev3_motor_set_power(EV3_PORT_D, -10);
                if(port == EV3_PORT_1) while(ev3_color_sensor_get_reflect(EV3_PORT_1) > BLACK_1);
                if(port == EV3_PORT_2) while(ev3_color_sensor_get_reflect(EV3_PORT_2) > BLACK_2);
                if(port == EV3_PORT_1) while(ev3_color_sensor_get_reflect(EV3_PORT_1) < AVERAGE_1);
                if(port == EV3_PORT_2) while(ev3_color_sensor_get_reflect(EV3_PORT_2) < AVERAGE_2);
                brake();
                tslp_tsk(100);

                ev3_motor_set_power(EV3_PORT_D, 10);
                if(port == EV3_PORT_1) while(ev3_color_sensor_get_reflect(EV3_PORT_1) > AVERAGE_1);
                if(port == EV3_PORT_2) while(ev3_color_sensor_get_reflect(EV3_PORT_2) > AVERAGE_2);
            }
            brake();
            tslp_tsk(100);
        }
    }
    return;
}

void lineturn_both_through(sensor_port_t port, bool move_left) {
    if (move_left){// 左に曲がる
        ev3_motor_set_power(EV3_PORT_C, 40);
        ev3_motor_set_power(EV3_PORT_D, 40);
        if(port == EV3_PORT_1) while(ev3_color_sensor_get_reflect(EV3_PORT_1) > AVERAGE_1);
        if(port == EV3_PORT_2) while(ev3_color_sensor_get_reflect(EV3_PORT_2) > AVERAGE_2);
        if(port == EV3_PORT_1) while(ev3_color_sensor_get_reflect(EV3_PORT_1) < WHITE_1);
        if(port == EV3_PORT_2) while(ev3_color_sensor_get_reflect(EV3_PORT_2) < WHITE_2);

    } else {// 右に曲がる
        ev3_motor_set_power(EV3_PORT_C, -40);
        ev3_motor_set_power(EV3_PORT_D, -40);
        if(port == EV3_PORT_1) while(ev3_color_sensor_get_reflect(EV3_PORT_1) > AVERAGE_1);
        if(port == EV3_PORT_2) while(ev3_color_sensor_get_reflect(EV3_PORT_2) > AVERAGE_2);
        if(port == EV3_PORT_1) while(ev3_color_sensor_get_reflect(EV3_PORT_1) < WHITE_1);
        if(port == EV3_PORT_2) while(ev3_color_sensor_get_reflect(EV3_PORT_2) < WHITE_2);
    }
    return;
}

void lineturn_one_through(sensor_port_t port, bool move_left, bool back) {
    if(! back) {// 前にターン
        if(move_left){// 左に曲がる
            ev3_motor_stop(EV3_PORT_C, true);
            ev3_motor_set_power(EV3_PORT_D, 50);
            if(port == EV3_PORT_1) while(ev3_color_sensor_get_reflect(EV3_PORT_1) > AVERAGE_1);
            if(port == EV3_PORT_2) while(ev3_color_sensor_get_reflect(EV3_PORT_2) > AVERAGE_2);
            if(port == EV3_PORT_1) while(ev3_color_sensor_get_reflect(EV3_PORT_1) < WHITE_1);
            if(port == EV3_PORT_2) while(ev3_color_sensor_get_reflect(EV3_PORT_2) < WHITE_2);

        } else {// 右に曲がる
            ev3_motor_stop(EV3_PORT_D, true);
            ev3_motor_set_power(EV3_PORT_C, -50);
            if(port == EV3_PORT_1) while(ev3_color_sensor_get_reflect(EV3_PORT_1) > AVERAGE_1);
            if(port == EV3_PORT_2) while(ev3_color_sensor_get_reflect(EV3_PORT_2) > AVERAGE_2);
            if(port == EV3_PORT_1) while(ev3_color_sensor_get_reflect(EV3_PORT_1) < WHITE_1);
            if(port == EV3_PORT_2) while(ev3_color_sensor_get_reflect(EV3_PORT_2) < WHITE_2);
        }

    } else {// バックでターン
        if(move_left){// 左に曲がる
            ev3_motor_stop(EV3_PORT_D, true);
            ev3_motor_set_power(EV3_PORT_C, 50);
            if(port == EV3_PORT_1) while(ev3_color_sensor_get_reflect(EV3_PORT_1) > AVERAGE_1);
            if(port == EV3_PORT_2) while(ev3_color_sensor_get_reflect(EV3_PORT_2) > AVERAGE_2);
            if(port == EV3_PORT_1) while(ev3_color_sensor_get_reflect(EV3_PORT_1) < WHITE_1);
            if(port == EV3_PORT_2) while(ev3_color_sensor_get_reflect(EV3_PORT_2) < WHITE_2);

        } else { // 右に曲がる
            ev3_motor_stop(EV3_PORT_C, true);
            ev3_motor_set_power(EV3_PORT_D, -50);
            if(port == EV3_PORT_1) while(ev3_color_sensor_get_reflect(EV3_PORT_1) > AVERAGE_1);
            if(port == EV3_PORT_2) while(ev3_color_sensor_get_reflect(EV3_PORT_2) > AVERAGE_2);
            if(port == EV3_PORT_1) while(ev3_color_sensor_get_reflect(EV3_PORT_1) < WHITE_1);
            if(port == EV3_PORT_2) while(ev3_color_sensor_get_reflect(EV3_PORT_2) < WHITE_2);
        }
    }
    return;
}

void light_equal() {
    while(! ((ev3_color_sensor_get_reflect(EV3_PORT_3) == ev3_color_sensor_get_reflect(EV3_PORT_4)) || (ev3_color_sensor_get_reflect(EV3_PORT_3) + 1 == ev3_color_sensor_get_reflect(EV3_PORT_4)) || (ev3_color_sensor_get_reflect(EV3_PORT_3) == ev3_color_sensor_get_reflect(EV3_PORT_4) + 1))){
        if(ev3_color_sensor_get_reflect(EV3_PORT_3) > ev3_color_sensor_get_reflect(EV3_PORT_4)){
            ev3_motor_set_power(EV3_PORT_C, -5);
            ev3_motor_set_power(EV3_PORT_D,-5);
        } else {
            ev3_motor_set_power(EV3_PORT_C, 5);
            ev3_motor_set_power(EV3_PORT_D, 5);
        }
    }
    brake();
    return;
}

void wall_push(bool direction) {
    if(direction) {
        straight(35, 0);
    } else {
        straight(-35, 0);
    }
    while(abs(ev3_motor_get_power(EV3_PORT_C)) < 20 || abs(ev3_motor_get_power(EV3_PORT_D)) < 20);

    while(abs(ev3_motor_get_power(EV3_PORT_C)) > 15 || abs(ev3_motor_get_power(EV3_PORT_D)) > 15);
    tslp_tsk(500);

    brake();
}

void wall_push_cable(bool direction) {
    if(direction) {
        straight(15, 0);
    } else {
        straight(-15, 0);
    }
    while(abs(ev3_motor_get_power(EV3_PORT_C)) < 5 || abs(ev3_motor_get_power(EV3_PORT_D)) < 5);

    while(abs(ev3_motor_get_power(EV3_PORT_C)) != 0 || abs(ev3_motor_get_power(EV3_PORT_D)) != 0);
    tslp_tsk(500);

    brake();
}

void wait_line(sensor_port_t port, int count_line) {
    switch(port) {
        case EV3_PORT_1:
            for(int i = 0; i < count_line; i++) {
                    while(ev3_color_sensor_get_reflect(EV3_PORT_1) < WHITE_1);
                    while(ev3_color_sensor_get_reflect(EV3_PORT_1) > BLACK_1);
            }
            break;
        case EV3_PORT_2:
            for(int i = 0; i < count_line; i++) {
                    while(ev3_color_sensor_get_reflect(EV3_PORT_2) < WHITE_2);
                    while(ev3_color_sensor_get_reflect(EV3_PORT_2) > BLACK_2);
            }
            break;
        default:
            break;
    }
    return;
}
