/* ライントレース */
#include "ev3api.h"
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "variables.h"
#include "sound.h"
#include "move_base.h"
#include "linetrace.h"
#include "color_sensor.h"
#include "data_log.h"
#include "surprise.h"
#include "surprise_move.h"

float kp;
float kd;
int power_pd;
int p,d;

int pd;

int diff1;
int diff2;

void pd_ready(linetrace_t line_type){
    // センサー1個
    switch(line_type) {
        case LINE_SLOWEST:
            kp = 1.2;
            kd = 10;
            power_pd = 10;
            break;

        case LINE_SLOW:
            kp = 1.4;
            kd = 15;
            power_pd = 20;
            break;

        case LINE_MEDIUM:
            kp = 1.5;
            kd = 17;
            power_pd = 30;
            break;

        case LINE_FAST:
            kp = 2.5;
            kd = 16;
            power_pd = 50;
            break;

        case LINE_FASTEST:
            kp = 4;
            kd = 30;
            power_pd = 100;
            break;
    }
    diff1 = 0;
    diff2 = 0;
}

int pd_calc(float measure,float target){
    diff2 = diff1;
    diff1 = measure - target;

    p = kp * diff1;
    d = kd * (diff1 - diff2);
    pd = p + d;
    return pd;
}

void line_one(int port, int left) {
    switch(port) {
        case EV3_PORT_1:
            ref_1 = ev3_color_sensor_get_reflect(EV3_PORT_1);
            pd_calc(ref_1, AVERAGE_1);
            break;
        case EV3_PORT_2:
            ref_2 = ev3_color_sensor_get_reflect(EV3_PORT_2);
            pd_calc(ref_2, AVERAGE_2);
            break;
    }
    
    power_C = -1 * power_pd - (left * pd);
    power_D = power_pd - (left * pd);
    if(true) { // パワーが0以下にならないようにする
        if(power_C > 0) {
            power_C = 0;
        }
        if(power_D < 0) {
            power_D = 0;
        }
    }

    ev3_motor_set_power(EV3_PORT_C,power_C);
    ev3_motor_set_power(EV3_PORT_D,power_D);

    return;
}

void line_one_across(int port, int left) {
    switch(port) {
        case EV3_PORT_1:
            ref_2 = ev3_color_sensor_get_reflect(EV3_PORT_2);
            if(ref_2 > WHITE_2) {
                line_one(EV3_PORT_1, left);
            } else {
                straight(power_pd, 0);
            }
            break;
        case EV3_PORT_2:
            ref_1 = ev3_color_sensor_get_reflect(EV3_PORT_1);
            if(ref_1 > WHITE_1 + 5) {
                line_one(EV3_PORT_2, left);
            } else {
                straight(power_pd, 0);
            }
            break;
    }
}

void line_one_center(int port, int left) {
    switch(port) {
        case EV3_PORT_1:
            ref_1 = ev3_color_sensor_get_reflect(EV3_PORT_1);
            pd_calc(ref_1, MIDDLE_1);
            break;
        case EV3_PORT_2:
            ref_2 = ev3_color_sensor_get_reflect(EV3_PORT_2);
            pd_calc(ref_2, MIDDLE_2);
            break;
    }
    
    power_C = -1 * power_pd - (left * pd);
    power_D = power_pd - (left * pd);
    if(true) { // パワーが0以下にならないようにする
        if(power_C > 0) {
            power_C = 0;
        }
        if(power_D < 0) {
            power_D = 0;
        }
    }

    ev3_motor_set_power(EV3_PORT_C,power_C);
    ev3_motor_set_power(EV3_PORT_D,power_D);

    return;
}

void line_one_across_center(int port, int left) {
    switch(port) {
        case EV3_PORT_1:
            ref_2 = ev3_color_sensor_get_reflect(EV3_PORT_2);
            if(ref_2 > WHITE_2) {
                line_one_center(EV3_PORT_1, left);
            } else {
                straight(power_pd, 0);
            }
            break;
        case EV3_PORT_2:
            ref_1 = ev3_color_sensor_get_reflect(EV3_PORT_1);
            if(ref_1 > WHITE_1) {
                line_one_center(EV3_PORT_2, left);
            } else {
                straight(power_pd, 0);
            }
            break;
    }
}

void line_fit(int port, int target_value, int left) {
    int p;
    int now_diff = 0;
    const double kp = 0.3;
    do{
        switch(port) {
            case EV3_PORT_1:
                ref_1 = ev3_color_sensor_get_reflect(EV3_PORT_1);
                now_diff = ref_1 - target_value;
                break;
            case EV3_PORT_2:
                ref_2 = ev3_color_sensor_get_reflect(EV3_PORT_2);
                now_diff = ref_1 - target_value;
                break;
        }
        p = (double)now_diff * kp; 

        power_C = -1 * left * p;
        power_D = left * p;

        ev3_motor_set_power(EV3_PORT_C,power_C);
        ev3_motor_set_power(EV3_PORT_D,power_D);
    } while(! (now_diff = 0 || now_diff == 1 || now_diff == -1));
    brake();
}


//             ↓ 周期ハンドラ ↓
extern void line1l_cychdr(intptr_t unused) {
    ref_1 = ev3_color_sensor_get_reflect(EV3_PORT_1);
    line_one(EV3_PORT_1, 1);
    count_cychdr = ! count_cychdr;
}

extern void line1r_cychdr(intptr_t unused) {
    ref_1 = ev3_color_sensor_get_reflect(EV3_PORT_1);
    line_one(EV3_PORT_1, -1);
    count_cychdr = ! count_cychdr;
}

extern void line2l_cychdr(intptr_t unused) {
    ref_2 = ev3_color_sensor_get_reflect(EV3_PORT_2);
    line_one(EV3_PORT_2, 1);
    count_cychdr = ! count_cychdr;
}

extern void line2r_cychdr(intptr_t unused) {
    ref_2 = ev3_color_sensor_get_reflect(EV3_PORT_2);
    line_one(EV3_PORT_2, -1);
    count_cychdr = ! count_cychdr;
}

extern void line1l_across_cychdr(intptr_t unused) {
    line_one_across(EV3_PORT_1, 1);
    count_cychdr = ! count_cychdr;
}

extern void line1r_across_cychdr(intptr_t unused) {
    line_one_across(EV3_PORT_1, -1);
    count_cychdr = ! count_cychdr;
}

extern void line2l_across_cychdr(intptr_t unused) {
    line_one_across(EV3_PORT_2, 1);
    count_cychdr = ! count_cychdr;
}

extern void line2r_across_cychdr(intptr_t unused) {
    line_one_across(EV3_PORT_2, -1);
    count_cychdr = ! count_cychdr;
}

extern void line_device_get_cychdr(intptr_t unused) {
    line_one_across_center(EV3_PORT_2, 1);
    count_cychdr = ! count_cychdr;
}

extern void line_device_put_cychdr(intptr_t unused) {
    line_one_across_center(EV3_PORT_1, 1);
    count_cychdr = ! count_cychdr;
}
