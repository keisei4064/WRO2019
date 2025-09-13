#include "ev3api.h"
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include "variables.h"
#include "data_log.h"

#include "surprise.h"
#include "surprise_move.h"

bool rangeCheck(double test_value, double min, double max) {
    return (min <= test_value && test_value <= max);
}

double match_rate(double test_value, double comparison_value) {
    return fabs(test_value / comparison_value - 1);
}

int turn_motor_angle_calculate(int turn_angle) {
    // return 177 / 62.4 * turn_angle;
    return 180 / 62.1 * turn_angle; 
}

void wait_cychdr_end() {
    char end_arm_cychdr_str[20];
    char end_turntable_cychdr_str[20];
    char end_turntable_reset_cychdr_str[20];

    lcd_reset();
    while(end_arm_cychdr != true || end_turntable_cychdr != true || end_turntable_reset_cychdr != true) {
        // どの周期ハンドラが終わっていないか確認
        sprintf(end_arm_cychdr_str, "arm:%d", end_arm_cychdr);
        sprintf(end_turntable_cychdr_str, "turntable:%d", end_turntable_cychdr);
        sprintf(end_turntable_reset_cychdr_str, "turntable_reset:%d", end_turntable_reset_cychdr);

        ev3_lcd_draw_string("check_cychdr_end", 0, 0);
        ev3_lcd_draw_string(end_arm_cychdr_str, 10, 30);
        ev3_lcd_draw_string(end_turntable_cychdr_str, 10, 50);
        ev3_lcd_draw_string(end_turntable_reset_cychdr_str, 10, 70);
    }
}
