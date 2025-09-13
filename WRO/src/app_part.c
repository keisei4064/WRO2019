// app.cをパーツ分けしたもの

#include "ev3api.h"
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "app.h"
#include "app_part.h"
#include "variables.h"
#include "sound.h"
#include "move_base.h"
#include "linetrace.h"
#include "wro_device.h"
#include "color_sensor.h"
#include "data_log.h"
#include "other.h"
#include "surprise.h"
#include "surprise_move.h"

void setting() {
    ev3_motor_config(EV3_PORT_A, LARGE_MOTOR);
    ev3_motor_config(EV3_PORT_B, MEDIUM_MOTOR);
    ev3_motor_config(EV3_PORT_C, MEDIUM_MOTOR);
    ev3_motor_config(EV3_PORT_D, MEDIUM_MOTOR);
    ev3_sensor_config(EV3_PORT_1, COLOR_SENSOR);
    ev3_sensor_config(EV3_PORT_2, COLOR_SENSOR);
    ev3_sensor_config(EV3_PORT_3, HT_NXT_COLOR_SENSOR);
    ev3_sensor_config(EV3_PORT_4, HT_NXT_COLOR_SENSOR);

    ev3_lcd_set_font(EV3_FONT_MEDIUM);

    sound_set();

    turntable_now = 45;
    device_have[0] = false;
    device_have[1] = false;
    arm_angle_now = ARM_CONDITION_OPEN_LITTLE;

    tslp_tsk(2000);

    ev3_lcd_draw_string("ready", 0, 20);
    while (!ev3_button_is_pressed(ENTER_BUTTON));

    ev3_motor_reset_counts(EV3_PORT_A);

    log_reset();
}

void part_get_device(){ 
    const int next_debice_angle = 350; // 次のデバイスまでの角度

    bool get_side, get_behind;

    while (device_have[0] != true || device_have[1] != true) {
        if(device_get_position != 3) {
            get_side = side_device_get(true, true); // 左右を拾う
        } else {
            get_side = false;
        }
        if(device_get_position != 0) {
            get_behind = behind_device_get(true, true); // 後ろを拾う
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
    return;
}

void part_put_device() {
    // ケーブルを上げる
    wait_cychdr_end();
    arm_move(4);

    // 黒線がある間ライントレース
    pd_ready(LINE_SLOW);
    ev3_sta_cyc(LINE_DEVICE_PUT_CYCHDR);
    while (ev3_color_sensor_get_reflect(EV3_PORT_2) < WHITE_2);
    while (ev3_color_sensor_get_reflect(EV3_PORT_2) > WHITE_2);
    ev3_stp_cyc(LINE_DEVICE_PUT_CYCHDR);

    // デバイスの位置調整
    rotation_fix_play();

    // 灰色を読むまで前進
    straight(10, 187);
    brake();
    tslp_tsk(100);

    // デバイスを入れる
    arm_move(6);

    arm_move(5);
    arm_move(3);

    wait_cychdr_end();
    arm_move(2);

    // いい感じのところまで下がる
    straight(-30, 0);
    while (ev3_color_sensor_get_reflect(EV3_PORT_2) > WHITE_2);
    while (ev3_color_sensor_get_reflect(EV3_PORT_2) < WHITE_2);
    straight(-50, 200);
    straight(-20, 110);
    brake();

    // デバイスは持っていない
    device_have[0] = false;
    device_have[1] = false;
}

void part_get_cable(int linetrace_angle) {
    wait_cychdr_end();

    // 指定された角度ライントレース
    ev3_motor_reset_counts(EV3_PORT_D);
    pd_ready(LINE_SLOWEST);
    ev3_sta_cyc(LINE1L_CYCHDR);
    while(ev3_motor_get_counts(EV3_PORT_D) < linetrace_angle);
    ev3_stp_cyc(LINE1L_CYCHDR);

    // 白でなくなるまで進む
    straight(10, 0);
    while(ev3_color_sensor_get_color(EV3_PORT_2) == COLOR_WHITE);
    brake();

    // ケーブルを取る
    wait_cychdr_end();
    arm_move(2);
    wait_cychdr_end();
}

void part_linetrace_to_device_get_place() {
    // 1段目のデバイスまでライントレース
    pd_ready(LINE_SLOW);
    ev3_sta_cyc(LINE_DEVICE_GET_CYCHDR);
    for(int i = 0; i < 1; i++) {
        while(ev3_color_sensor_get_reflect(EV3_PORT_1) > AVERAGE_1);
        while(ev3_color_sensor_get_reflect(EV3_PORT_1) <= AVERAGE_1);
    }
    ev3_stp_cyc(LINE_DEVICE_GET_CYCHDR);
    brake();
    tslp_tsk(100);
}
