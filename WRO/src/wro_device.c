#include "ev3api.h"
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "variables.h"
#include "sound.h"
#include "wro_device.h"
#include "move_base.h"
#include "color_sensor.h"
#include "other.h"
#include "data_log.h"

#include "surprise.h"
#include "surprise_move.h"

int turntable_cychdr_mode;  // turntable_cychdrのモード選択　型turntable_cychdr_t
int arm_cychdr_mode;        // arm_cychdrのモード選択　型arm_cychdr_t
volatile int turntable_cychdr_step;  // turntable_cychdrの中のステップを示す
volatile int arm_cychdr_step;        // arm_cychdr_cychdrの中のステップを示す
volatile int turntable_reset_cychdr_step; // turntable_reset_cychdrの中のステップを示す

int turntable_cychdr_rotate_angle;      // turntable_cychdrで回す角度
int turntable_cychdr_rotate_plusminus;  // turntable_cychdrで回す角度が正なら1、負なら-1
int arm_cychdr_rotate_angle;            // arm_cychdrで回す角度
int arm_cychdr_power;                   // arm_cychdrで回すときのパワー 正の値で指定
int arm_cychdr_rotate_plusminus;        // arm_cychdrで回す角度が正なら1、負なら-1




void arm_move(int how) {
    switch (how){
        case 0: // デバイスをとる 完了待ち
            // ターンテーブルの回転が終わるのを待つ
            while(end_turntable_cychdr != true);


            // arm_cychdr_mode = ARM_FULL_OPEN;
            // arm_cychdr_step = 0;
            // end_arm_cychdr = false;
            // arm_cychdr_power = 40;
            // ev3_sta_cyc(ARM_CYCHDR);

            // while(end_arm_cychdr != true);

            ev3_motor_set_power(EV3_PORT_A, -50);
            tslp_tsk(500);
            ev3_motor_set_power(EV3_PORT_A, -100);
            tslp_tsk(700);
            ev3_motor_stop(EV3_PORT_A, true);
            break;

        case 1: // アームを閉じる
            arm_cychdr_mode = ARM_FULL_CLOSE;
            arm_cychdr_step = 0;
            end_arm_cychdr = false;
            ev3_sta_cyc(ARM_CYCHDR);

            break;

        case 2: // ARM_CONDITION_OPEN_LITTLEの状態にする
            arm_cychdr_mode = ARM_ROTATE;
            arm_cychdr_step = 0;
            end_arm_cychdr = false;

            arm_cychdr_rotate_angle = ARM_CONDITION_OPEN_LITTLE - ev3_motor_get_counts(EV3_PORT_A);
            if(arm_cychdr_rotate_angle > 0) {
                arm_cychdr_power = 100;
            } else {
                arm_cychdr_power = 40;
            }
            ev3_sta_cyc(ARM_CYCHDR);

            break;

        case 3: // ARM_CONDITION_OPEN_MEDIUMの状態にする
            arm_cychdr_mode = ARM_ROTATE;
            arm_cychdr_step = 0;
            end_arm_cychdr = false;

            arm_cychdr_rotate_angle = ARM_CONDITION_OPEN_MEDIUM - ev3_motor_get_counts(EV3_PORT_A);
            if(arm_cychdr_rotate_angle > 0) {
                arm_cychdr_power = 100;
            } else {
                arm_cychdr_power = 40;
            }
            ev3_sta_cyc(ARM_CYCHDR);

            break;

        case 4: // ARM_CONDITION_OPEN_MUCHの状態にする
            arm_cychdr_mode = ARM_ROTATE;
            arm_cychdr_step = 0;
            end_arm_cychdr = false;

            arm_cychdr_rotate_angle = ARM_CONDITION_OPEN_MUCH - ev3_motor_get_counts(EV3_PORT_A);
            if(arm_cychdr_rotate_angle > 0) {
                arm_cychdr_power = 100;
            } else {
                arm_cychdr_power = 40;
            }
            ev3_sta_cyc(ARM_CYCHDR);

            break;

        case 5: // デバイスをそっと離す 完了待ち
            ev3_motor_rotate(EV3_PORT_A, 130, 30, true);
            tslp_tsk(300);
            break;

        case 6: // デバイスを枠の中に置く 完了待ち
            ev3_motor_set_power(EV3_PORT_A, -25);
            tslp_tsk(500);
            
            ev3_motor_set_power(EV3_PORT_A, -100);
            tslp_tsk(500);
            ev3_motor_stop(EV3_PORT_A, true);
            break;
    }
    return;
}

void rotation_reset_device(bool arm_up) {
    if(arm_up) {
        turntable_reset_cychdr_step = 0;
        end_turntable_reset_cychdr = false;
        ev3_sta_cyc(TURNTABLE_RESET_CYCHDR);
        // turntable_now = 0; turntableresetcychdrでリセットされる
    } else {
        rotation_device(turntable_now * -1);
        turntable_now = 0;
    }

    return;
}

void rotation_device(int angle) {
    ev3_motor_reset_counts(EV3_PORT_B);
    // ギア比　12:20 → 12:28
    turntable_cychdr_rotate_angle = angle * (20.000 / 12.000 * 28.000 / 12.000);
    turntable_cychdr_mode = TURNTABLE_ROTATE;
    turntable_cychdr_step = 0;
    end_turntable_cychdr = false;
    ev3_sta_cyc(TURNTABLE_CYCHDR);

    turntable_now = turntable_now + angle;
    if(turntable_now >= 360) {
        turntable_now = turntable_now % 360;
    }
    return;
}

int calc_rotation_angle_turntable(int target_device) {
    int result_angle;
    if(target_device != 0) {
        result_angle = 360 - target_device;
    } else {
        result_angle = 0;
    }
    
    return calc_diff_turntable(result_angle);
}

int calc_diff_turntable(int target_angle) {
    int diff_angle;
    diff_angle = target_angle - turntable_now;
    if(diff_angle < 0) {
        diff_angle = 360 - abs(diff_angle);
    }
    return diff_angle;
}

void rotation_fix_play() {
    ev3_motor_reset_counts(EV3_PORT_B);
    turntable_cychdr_step = 0;
    turntable_cychdr_mode = TURNTABLE_FIX_PLAY;
    end_turntable_cychdr = false;
    ev3_sta_cyc(TURNTABLE_CYCHDR);
}

bool side_device_get(bool get_left_side, bool get_right_side) {

    // 両方まとめて取る
    bool both_side_device = 
        device_have[0] == false && device_have[1] == false  // 左右が空
        && device_color_result[device_get_position][0] == color_get_device[0] // 拾うデバイスが左にある
        && device_color_result[device_get_position][1] == color_get_device[1] // 拾うデバイスが右にある
        && deviceLR_target[0] == deviceLR_target[1] // 目標の角度が左右で同じ
        && get_left_side == true && get_right_side == true; // そもそも拾うのか

    // 左を取る
    bool left_device =
        device_have[0] == false // 左が空
        && device_color_result[device_get_position][0] == color_get_device[0] // 拾うデバイスが左にある
        && ((! check_ring_device(device_color_result[device_get_position][1]) && device_have[1] == false) // 右のデバイスに輪っかがついてないand右にデバイスを持ってない
            || device_color_result[device_get_position][1] == COLOR_NONE) // 右にデバイスがない
        && get_left_side == true; // そもそも拾うのか

    // 右を取る
    bool right_device =
        device_have[1] == false // 右が空
        && device_color_result[device_get_position][1] == color_get_device[1] // 拾うデバイスが右にある
        && ((! check_ring_device(device_color_result[device_get_position][0]) && device_have[0] == false) // 左のデバイスに輪っかがついてないand左にデバイスを持ってない
            || device_color_result[device_get_position][0] == COLOR_NONE) // 左にデバイスがない
        && get_right_side == true; // そもそも拾うのか

    // ターンテーブルを回す
    if(both_side_device == true || left_device == true) {
        while(end_turntable_cychdr != true);
        rotation_device(calc_rotation_angle_turntable(deviceLR_target[0]));
    } else if(right_device) {
        while(end_turntable_cychdr != true);
        rotation_device(calc_rotation_angle_turntable(deviceLR_target[1]));
    }


    // デバイスを拾う
    if(both_side_device || left_device || right_device) {
        brake();
        tslp_tsk(400);

        // rotation_device(calc_rotation_angle_turntable(deviceLR_target[0]));

        arm_move(0);

        arm_move(3);

    }

    // 左右の黒のデバイスを取った
    if(both_side_device) {
        device_have[0] = true;
        device_have[1] = true;
        device_color_result[device_get_position][0] = COLOR_NONE;
        device_color_result[device_get_position][1] = COLOR_NONE;
    }
    // 左の黒のデバイスを取った
    else if(left_device) {
        device_have[0] = true;
        device_color_result[device_get_position][0] = COLOR_NONE;
    }
    // 右の黒のデバイスを取った
    else if(right_device) {
        device_have[1] = true;
        device_color_result[device_get_position][1] = COLOR_NONE;
    }
    return both_side_device || left_device || right_device;
}

bool behind_device_get(bool get_left_side, bool get_right_side) {
    // 左後ろを取る
    bool behind_left_device = 
        device_color_result[device_get_position - 1][0] == color_get_device[0] // 拾うデバイスが左後ろにある
        && device_have[0] == false // 左にデバイスを持っていない
        && get_left_side == true; // そもそも拾うのか

    // 右後ろを取る
    bool behind_right_device = 
        device_color_result[device_get_position - 1][1] == color_get_device[1] // 拾うデバイスが右後ろにある
        && device_have[1] == false // 右にデバイスを持っていない
        && get_right_side == true; // そもそも拾うのか

    // 左後ろの黒のデバイスが取れるとき
    if(behind_left_device) {
        brake();

        // ターンテーブルを回す
        while(end_turntable_cychdr != true);
        rotation_device(calc_rotation_angle_turntable(deviceLR_target[0]) - turn_get_device - 0);

        tslp_tsk(400);
        turn_one(20, turn_get_device, true);
        brake();

        // rotation_device(calc_rotation_angle_turntable(deviceLR_target[0]) - turn_get_device - 0);

        arm_move(0);

        arm_up_to_medium_slow();

        turn_one(20, (turn_get_device * -1), false);
        brake();
        tslp_tsk(200);

        device_have[0] = true;
        device_color_result[device_get_position - 1][0] = COLOR_NONE;
    }

    // 右後ろの黒のデバイスが取れるとき
    else if(behind_right_device) {
        brake();
        
        // ターンテーブルを回す
        while(end_turntable_cychdr != true);
        rotation_device(calc_rotation_angle_turntable(deviceLR_target[1]) - turn_get_device - 0);

        tslp_tsk(400);
        turn_one(20, turn_get_device * -1, true);
        brake();

        // rotation_device(calc_rotation_angle_turntable(deviceLR_target[1]) - turn_get_device - 0);

        arm_move(0);

        arm_up_to_medium_slow();

        turn_one(20, turn_get_device, false);
        brake();
        tslp_tsk(100);

        device_have[1] = true;
        device_color_result[device_get_position - 1][1] = COLOR_NONE;
    }
    return behind_left_device || behind_right_device;
}

bool check_ring_device(int test_color) {
    bool result = false;
    for(int i = 0; i < 5; i++) {
        result = result || (color_ring_device[i] == test_color);
    }
    return result;
}

void arm_up_to_medium_slow() {
    // ARM_CONDITION_OPEN_MEDIUMの状態にする
    arm_cychdr_mode = ARM_ROTATE;
    arm_cychdr_step = 0;
    end_arm_cychdr = false;

    arm_cychdr_rotate_angle = ARM_CONDITION_OPEN_MEDIUM - ev3_motor_get_counts(EV3_PORT_A);
    if(arm_cychdr_rotate_angle > 0) {
        arm_cychdr_power = 60;
    } else {
        arm_cychdr_power = 40;
    }
    ev3_sta_cyc(ARM_CYCHDR);
}

void arm_up_to_little_slow() {
    // ARM_CONDITION_OPEN_MEDIUMの状態にする
    arm_cychdr_mode = ARM_ROTATE;
    arm_cychdr_step = 0;
    end_arm_cychdr = false;

    arm_cychdr_rotate_angle = ARM_CONDITION_OPEN_LITTLE - ev3_motor_get_counts(EV3_PORT_A);
    if(arm_cychdr_rotate_angle > 0) {
        arm_cychdr_power = 60;
    } else {
        arm_cychdr_power = 40;
    }
    ev3_sta_cyc(ARM_CYCHDR);
}



// ↓周期ハンドラ↓
void turntable_cychdr(intptr_t unused) {
    switch(turntable_cychdr_mode) {
        case TURNTABLE_STOP:
            ev3_motor_stop(EV3_PORT_B, true);
            end_turntable_cychdr = true;
            ev3_stp_cyc(TURNTABLE_CYCHDR);
            break;
        case TURNTABLE_FIX_PLAY:
            switch(turntable_cychdr_step) {
                case 0:
                    if(ev3_motor_get_counts(EV3_PORT_B) > TURNTABLE_PLAY * -1) {
                        ev3_motor_set_power(EV3_PORT_B, -50);
                    } else {
                        ev3_motor_stop(EV3_PORT_B, true);
                        ev3_motor_reset_counts(EV3_PORT_B);
                        turntable_cychdr_step++;
                    }
                    break;
                case 1:
                    if(ev3_motor_get_counts(EV3_PORT_B) < TURNTABLE_PLAY * 2) {
                        ev3_motor_set_power(EV3_PORT_B, 50);
                    } else {
                        ev3_motor_stop(EV3_PORT_B, true);
                        ev3_motor_reset_counts(EV3_PORT_B);
                        turntable_cychdr_step++;
                    }
                    break;
                case 2:
                    if(ev3_motor_get_counts(EV3_PORT_B) > TURNTABLE_PLAY * -2) {
                        ev3_motor_set_power(EV3_PORT_B, -50);
                    } else {
                        ev3_motor_stop(EV3_PORT_B, true);
                        ev3_motor_reset_counts(EV3_PORT_B);
                        turntable_cychdr_step++;
                    }
                    break;
                case 3:
                    if(ev3_motor_get_counts(EV3_PORT_B) < TURNTABLE_PLAY * 2) {
                        ev3_motor_set_power(EV3_PORT_B, 50);
                    } else {
                        ev3_motor_stop(EV3_PORT_B, true);
                        ev3_motor_reset_counts(EV3_PORT_B);
                        turntable_cychdr_step++;
                    }
                    break;
                case 4:
                    if(ev3_motor_get_counts(EV3_PORT_B) > TURNTABLE_PLAY * -2) {
                        ev3_motor_set_power(EV3_PORT_B, -15);
                    } else {
                        ev3_motor_stop(EV3_PORT_B, true);
                        ev3_motor_reset_counts(EV3_PORT_B);
                        turntable_cychdr_step++;
                    }
                    break;
                case 5:
                    if(ev3_motor_get_counts(EV3_PORT_B) < TURNTABLE_PLAY) {
                        ev3_motor_set_power(EV3_PORT_B, 50);
                    } else {
                        ev3_motor_stop(EV3_PORT_B, true);
                        ev3_motor_reset_counts(EV3_PORT_B);
                        turntable_cychdr_step++;
                    }
                    break;
                case 6:
                    turntable_cychdr_step = -1;
                    end_turntable_cychdr = true;
                    ev3_stp_cyc(TURNTABLE_CYCHDR);
                    break;
            }
            break;
        case TURNTABLE_ROTATE:
            switch(turntable_cychdr_step) { 
                case 0:
                    if(turntable_cychdr_rotate_angle == 0) {
                        turntable_cychdr_step = 4; // 何もせずに終わらせる　最後のステップを指定
                    } else {
                        if(turntable_cychdr_rotate_angle > 0) {
                            turntable_cychdr_rotate_plusminus = 1;
                        } else {
                            turntable_cychdr_rotate_plusminus = -1;
                        }
                        turntable_cychdr_step++;
                    }
                    break;
                case 1:
                    if(abs(ev3_motor_get_counts(EV3_PORT_B)) < abs(turntable_cychdr_rotate_angle)) {
                        ev3_motor_set_power(EV3_PORT_B, 100 * turntable_cychdr_rotate_plusminus);
                    } else {
                        // ev3_motor_reset_counts(EV3_PORT_B);
                        ev3_motor_stop(EV3_PORT_B, true);
                        turntable_cychdr_step++;
                    }
                    break;
                case 2: // 遊びの分多く回す
                    if(abs(ev3_motor_get_counts(EV3_PORT_B)) < abs(turntable_cychdr_rotate_angle) + TURNTABLE_PLAY) {
                        ev3_motor_set_power(EV3_PORT_B, 10 * turntable_cychdr_rotate_plusminus);
                    } else {
                        ev3_motor_reset_counts(EV3_PORT_B);
                        ev3_motor_stop(EV3_PORT_B, true);
                        turntable_cychdr_step++;
                    }
                    break;
                case 3: // 遊びの中央に戻す
                    if(abs(ev3_motor_get_counts(EV3_PORT_B)) < TURNTABLE_PLAY) {
                        ev3_motor_set_power(EV3_PORT_B, 100 * turntable_cychdr_rotate_plusminus * -1);
                    } else {
                        ev3_motor_reset_counts(EV3_PORT_B);
                        ev3_motor_stop(EV3_PORT_B, true);
                        turntable_cychdr_step++;
                    }
                    break;
                case 4:
                    turntable_cychdr_step = -1;
                    end_turntable_cychdr = true;
                    ev3_stp_cyc(TURNTABLE_CYCHDR);
                    break;
            }
            break;
        default:
            break;
    }
}

void arm_cychdr(intptr_t unused) {
    switch(arm_cychdr_mode) {
        case ARM_STOP:
            ev3_motor_stop(EV3_PORT_A, true);
            end_arm_cychdr = true;
            ev3_stp_cyc(ARM_CYCHDR);
            break;
        case ARM_ROTATE:
            switch(arm_cychdr_step) {
                case 0:
                    if(arm_cychdr_rotate_angle == 0) {
                        arm_cychdr_step = 2; // 何もせずに終わらせる　最後のステップを指定
                    } else {
                        if(arm_cychdr_rotate_angle > 0) {
                            arm_cychdr_rotate_plusminus = 1;
                        } else {
                            arm_cychdr_rotate_plusminus = -1;
                        }
                        arm_angle_before = ev3_motor_get_counts(EV3_PORT_A);
                        arm_cychdr_step++;
                    }
                case 1:
                    if(abs(ev3_motor_get_counts(EV3_PORT_A) - arm_angle_before) < abs(arm_cychdr_rotate_angle)) {
                        ev3_motor_set_power(EV3_PORT_A, arm_cychdr_power * arm_cychdr_rotate_plusminus);
                    } else {
                        ev3_motor_stop(EV3_PORT_A, true);
                        arm_cychdr_step++;
                    }
                    break;
                case 2:
                    arm_angle_now = ev3_motor_get_counts(EV3_PORT_A);
                    arm_cychdr_step = -1;
                    end_arm_cychdr = true;
                    ev3_stp_cyc(ARM_CYCHDR);
                    break;
            }
            break;
        case ARM_FULL_CLOSE:
            switch(arm_cychdr_step) {
                case 0:
                    if(arm_angle_now == ARM_CONDITION_CLOSE) {
                        arm_cychdr_step = 5;
                    } else {
                        arm_cychdr_step++;
                    }
                    break;
                case 1:
                    if(ev3_motor_get_counts(EV3_PORT_A) < -230) {
                        arm_angle_before = ev3_motor_get_counts(EV3_PORT_A);
                        arm_cychdr_rotate_angle = abs(ev3_motor_get_counts(EV3_PORT_A)) - 200;
                        arm_cychdr_step++;
                    } else {
                        arm_cychdr_step += 2; // case2を飛ばす　最初から遅く回す　
                    }
                    break;
                case 2:
                    if(abs(ev3_motor_get_counts(EV3_PORT_A) - arm_angle_before) < arm_cychdr_rotate_angle) {
                        ev3_motor_set_power(EV3_PORT_A, 100);
                    } else {
                        arm_cychdr_step++;
                    }
                    break;
                case 3:
                    if(ev3_motor_get_power(EV3_PORT_A) < 5) {
                        ev3_motor_set_power(EV3_PORT_A, 30);
                    } else {
                        arm_cychdr_step++;
                    }
                    break;
                case 4:
                    if(ev3_motor_get_power(EV3_PORT_A) != 0) {
                        ev3_motor_set_power(EV3_PORT_A, 30);
                    } else {
                        ev3_motor_stop(EV3_PORT_A, true);
                        arm_cychdr_step++;
                    }
                    break;
                case 5:
                    arm_angle_now = ARM_CONDITION_CLOSE;
                    ev3_motor_reset_counts(EV3_PORT_A);
                    arm_cychdr_step = -1;
                    end_arm_cychdr = true;
                    ev3_stp_cyc(ARM_CYCHDR);
                    break;
            }
            break;
        case ARM_FULL_OPEN:
            switch(arm_cychdr_step) {
                case 0:
                    if(ev3_motor_get_power(EV3_PORT_A) > -10) {
                        ev3_motor_set_power(EV3_PORT_A, -1 * arm_cychdr_power);
                    } else {
                        arm_cychdr_step++;
                    }
                    break;
                case 1:
                    if(ev3_motor_get_power(EV3_PORT_A) != 0) {
                        ev3_motor_set_power(EV3_PORT_A, -1 * arm_cychdr_power);
                    } else {
                        ev3_motor_stop(EV3_PORT_A, true);
                        arm_cychdr_step++;
                    }
                    break;
                case 2:
                    arm_angle_now = ev3_motor_get_counts(EV3_PORT_A);
                    arm_cychdr_step = -1;
                    end_arm_cychdr = true;
                    ev3_stp_cyc(ARM_CYCHDR);
                    break;
            }
            break;
    }
}

void turntable_reset_cychdr(intptr_t unused) {
    switch(turntable_reset_cychdr_step) {
        case 0:
            if(turntable_now >= 0) {
                rotation_device(turntable_now * -1 - 45);
            } else {
                rotation_device(turntable_now * -1 + 45);
            }
            turntable_reset_cychdr_step++;
            break;
        case 1:
            if(end_turntable_cychdr == true) {
                turntable_reset_cychdr_step++;
            }
            break;
        case 2:
            arm_move(1);
            turntable_reset_cychdr_step++;
            break;
        case 3:
            if(end_arm_cychdr == true) {
                turntable_reset_cychdr_step++;
            }
            break;
        case 4:
            if(ev3_motor_get_power(EV3_PORT_B) < 30) {
                ev3_motor_set_power(EV3_PORT_B, 100);
            } else {
                turntable_reset_cychdr_step++;
            }
            break;
        case 5:
            if(ev3_motor_get_power(EV3_PORT_B) != 0) {
                ev3_motor_set_power(EV3_PORT_B, 100);
            } else {
                ev3_motor_stop(EV3_PORT_B, true);
                ev3_motor_reset_counts(EV3_PORT_B);
                turntable_reset_cychdr_step++;
            }
            break;
        case 6:
            if(ev3_motor_get_counts(EV3_PORT_B) > -160) {
                ev3_motor_set_power(EV3_PORT_B, -50);
            } else {
                ev3_motor_stop(EV3_PORT_B, true);
                ev3_motor_reset_counts(EV3_PORT_B);
                turntable_reset_cychdr_step++;
            }
            break;
        case 7: // 遊びの中央に戻す
            if(ev3_motor_get_counts(EV3_PORT_B) < TURNTABLE_PLAY) {
                ev3_motor_set_power(EV3_PORT_B, 100);
            } else {
                ev3_motor_reset_counts(EV3_PORT_B);
                ev3_motor_stop(EV3_PORT_B, true);
                turntable_reset_cychdr_step++;
            }
            break;
        case 8:
            turntable_now = 0;      
            turntable_reset_cychdr_step = -1;
            end_turntable_reset_cychdr = true;
            ev3_stp_cyc(TURNTABLE_RESET_CYCHDR);
            break;
    }
}
