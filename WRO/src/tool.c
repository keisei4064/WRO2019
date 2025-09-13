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
#include "move_base.h"
#include "linetrace.h"
#include "wro_device.h"
#include "color_sensor.h"
#include "data_log.h"

#include "surprise.h"
#include "surprise_move.h"

void tool_port_view() {
    ev3_stp_cyc(EXIT_CYCHDR);

    ev3_motor_config(EV3_PORT_A, LARGE_MOTOR);
    ev3_motor_config(EV3_PORT_B, MEDIUM_MOTOR);
    ev3_motor_config(EV3_PORT_C, MEDIUM_MOTOR);
    ev3_motor_config(EV3_PORT_D, MEDIUM_MOTOR);
    ev3_sensor_config(EV3_PORT_1, COLOR_SENSOR);
    ev3_sensor_config(EV3_PORT_2, COLOR_SENSOR);
    ev3_sensor_config(EV3_PORT_3, HT_NXT_COLOR_SENSOR);
    ev3_sensor_config(EV3_PORT_4, HT_NXT_COLOR_SENSOR);

    ev3_lcd_set_font(EV3_FONT_MEDIUM);

    int i;

    int display_mode = 600;

    char A_motor[10];
    char B_motor[10];
    char C_motor[10];
    char D_motor[10];
    int A_angle;
    int B_angle;
    int C_angle;
    int D_angle;

    char color_1[10];
    char color_2[10];
    char reflect_1[10];
    char reflect_2[10];
    int col_1;
    int col_2;
    int ref_1;
    int ref_2;

    char str_maxmin_1[20];
    char str_maxmin_2[20];
    char str_average_1[20];
    char str_average_2[20];
    int max_1 = 0;
    int max_2 = 0;
    int min_1 = 100;
    int min_2 = 100;
    bool hold_maxmin = false;

    char ht_color_3[20];
    char ht_color_4[20];
    char ht_Red_3[10];
    char ht_Red_4[10];
    char ht_Green_3[10];
    char ht_Green_4[10];
    char ht_Blue_3[10];
    char ht_Blue_4[10];
    char ht_Sum_3[10];
    char ht_Sum_4[10];

    uint8_t ht_col_3;
    uint8_t ht_col_4;
    rgb_raw_t rgb_3;
    rgb_raw_t rgb_4;

    int mA, mV;
    char voltage[10], current[10];

    ev3_motor_reset_counts(EV3_PORT_A);
    ev3_motor_reset_counts(EV3_PORT_B);
    ev3_motor_reset_counts(EV3_PORT_C);
    ev3_motor_reset_counts(EV3_PORT_D);

    for (;;)
    {
        // モーター
        A_angle = ev3_motor_get_counts(EV3_PORT_A);
        B_angle = ev3_motor_get_counts(EV3_PORT_B);
        C_angle = ev3_motor_get_counts(EV3_PORT_C);
        D_angle = ev3_motor_get_counts(EV3_PORT_D);

        sprintf(A_motor, "A:%5d", A_angle);
        sprintf(B_motor, "B:%5d", B_angle);
        sprintf(C_motor, "C:%5d", C_angle);
        sprintf(D_motor, "D:%5d", D_angle);

        if (ev3_button_is_pressed(BACK_BUTTON))
        { // 角度リセット
            ev3_motor_reset_counts(EV3_PORT_A);
            ev3_motor_reset_counts(EV3_PORT_B);
            ev3_motor_reset_counts(EV3_PORT_C);
            ev3_motor_reset_counts(EV3_PORT_D);

            while (ev3_button_is_pressed(BACK_BUTTON))
                ;
        }

        // カラーセンサー
        /* カラーモード */
        col_1 = ev3_color_sensor_get_color(EV3_PORT_1);
        col_2 = ev3_color_sensor_get_color(EV3_PORT_2);

        sprintf(color_1, "iro:%3d", col_1);
        sprintf(color_2, "iro:%3d", col_2);

        /* 反射モード */
        ref_1 = ev3_color_sensor_get_reflect(EV3_PORT_1);
        ref_2 = ev3_color_sensor_get_reflect(EV3_PORT_2);

        sprintf(reflect_1, "ref:%3d", ref_1);
        sprintf(reflect_2, "ref:%3d", ref_2);

        // 反射 最大値と最小値
        if (abs(display_mode % 6) == 2)
        {
            if (hold_maxmin == false)
            {

                if (ref_1 > max_1)
                    max_1 = ref_1;
                if (ref_1 < min_1)
                    min_1 = ref_1;
                if (ref_2 > max_2)
                    max_2 = ref_2;
                if (ref_2 < min_2)
                    min_2 = ref_2;

                sprintf(str_maxmin_1, "1:max:%2d,min:%2d", max_1, min_1);
                sprintf(str_maxmin_2, "2:max:%2d,min:%2d", max_2, min_2);
                sprintf(str_average_1, "1:ave:%2d", (max_1 + min_1) / 2);
                sprintf(str_average_2, "2:ave:%2d", (max_2 + min_2) / 2);
            }

            if (ev3_button_is_pressed(DOWN_BUTTON))
                hold_maxmin = true; // 記録を固定
            if (ev3_button_is_pressed(BACK_BUTTON))
            { // 記録リセット hold解除
                max_1 = 0;
                max_2 = 0;
                min_1 = 100;
                min_2 = 100;
                hold_maxmin = false;
                while (ev3_button_is_pressed(BACK_BUTTON))
                    ;
            }
        }

        // ハイテックカラーセンサー
        if (abs(display_mode % 6) == 3)
        {
            /* カラーモード */
            ht_nxt_color_sensor_measure_color(EV3_PORT_3, &ht_col_3);
            ht_nxt_color_sensor_measure_color(EV3_PORT_3, &ht_col_4);

            sprintf(ht_color_3, "3_color:%3d", ht_col_3);
            sprintf(ht_color_4, "4_color:%3d", ht_col_4);
        }
        if (abs(display_mode % 6) == 4)
        {
            /* RGBモード */
            ht_nxt_color_sensor_measure_rgb(EV3_PORT_3, &rgb_3);
            ht_nxt_color_sensor_measure_rgb(EV3_PORT_3, &rgb_4);

            /* RGBの値を変数に入れて整理 */
            sprintf(ht_Red_3, "%3d", rgb_3.r);
            sprintf(ht_Red_4, "%3d", rgb_4.r);
            sprintf(ht_Green_3, "%3d", rgb_3.g);
            sprintf(ht_Green_4, "%3d", rgb_4.g);
            sprintf(ht_Blue_3, "%3d", rgb_3.b);
            sprintf(ht_Blue_4, "%3d", rgb_4.b);
            sprintf(ht_Sum_3, "%3d", rgb_3.r + rgb_3.g + rgb_3.b);
            sprintf(ht_Sum_4, "%3d", rgb_4.r + rgb_4.g + rgb_4.b);
        }

        // 電圧、電流
        if (abs(display_mode % 6) == 5)
        {
            mA = ev3_battery_current_mA();
            mV = ev3_battery_voltage_mV();
            sprintf(current, "%dmA", mA);
            sprintf(voltage, "%dmV", mV);
        }

        // 表示モード変更
        if (ev3_button_is_pressed(ENTER_BUTTON))
        {
            display_mode++;
            while (ev3_button_is_pressed(ENTER_BUTTON))
                ;

            // 画面リセット
            for (i = 0; i < 12; i++)
            {
                ev3_lcd_draw_string("                            ", 0, 10 * i);
            }
        }
        if (ev3_button_is_pressed(RIGHT_BUTTON))
        {
            display_mode++;
            while (ev3_button_is_pressed(RIGHT_BUTTON))
                ;

            // 画面リセット
            for (i = 0; i < 12; i++)
            {
                ev3_lcd_draw_string("                            ", 0, 10 * i);
            }
        }
        if (ev3_button_is_pressed(LEFT_BUTTON))
        {
            display_mode--;
            while (ev3_button_is_pressed(LEFT_BUTTON))
                ;

            // 画面リセット
            for (i = 0; i < 12; i++)
            {
                ev3_lcd_draw_string("                            ", 0, 10 * i);
            }
        }

        // 表示
        switch (abs(display_mode % 6))
        {
        case 0: // Motor
            ev3_lcd_draw_string("Motor", 0, 10);

            ev3_lcd_draw_string(A_motor, 10, 40);
            ev3_lcd_draw_string(B_motor, 10, 60);
            ev3_lcd_draw_string(C_motor, 10, 80);
            ev3_lcd_draw_string(D_motor, 10, 100);
            break;

        case 1: // Color_sensor
            ev3_lcd_draw_string("Color_sensor", 0, 10);

            ev3_lcd_draw_string("1", 0, 40);
            ev3_lcd_draw_string(color_1, 15, 40);
            ev3_lcd_draw_string(reflect_1, 15, 60);

            ev3_lcd_draw_string("2", 0, 80);
            ev3_lcd_draw_string(color_2, 15, 80);
            ev3_lcd_draw_string(reflect_2, 15, 100);
            break;

        case 2: // Color_sensor reflect 最大値　最小値　平均値
            ev3_lcd_draw_string("max,min,average", 0, 10);

            ev3_lcd_draw_string(str_maxmin_1, 0, 40);
            ev3_lcd_draw_string(str_maxmin_2, 0, 60);
            ev3_lcd_draw_string(str_average_1, 0, 90);
            ev3_lcd_draw_string(str_average_2, 0, 110);
            break;

        case 3: // HT_color_sensor カラー
            ev3_lcd_draw_string("HT_color", 0, 10);

            ev3_lcd_draw_string(ht_color_3, 0, 40);
            ev3_lcd_draw_string(ht_color_4, 0, 60);

            break;

        case 4: // HT_color_sensor RGB
            ev3_lcd_draw_string("HT_RGB", 0, 0);

            ev3_lcd_draw_string("sum", 20, 25);
            ev3_lcd_draw_string("R", 70, 25);
            ev3_lcd_draw_string("G", 110, 25);
            ev3_lcd_draw_string("B", 150, 25);

            ev3_lcd_draw_string("3", 0, 45);
            ev3_lcd_draw_string("4", 0, 65);

            // 横線
            ev3_lcd_draw_line(0, 84, 180, 84);
            // 縦線
            ev3_lcd_draw_line(15, 25, 15, 84);
            ev3_lcd_draw_line(55, 25, 55, 84);
            ev3_lcd_draw_line(95, 25, 95, 84);
            ev3_lcd_draw_line(135, 25, 135, 84);

            // 値出力
            ev3_lcd_draw_string(ht_Sum_3, 20, 45);
            ev3_lcd_draw_string(ht_Sum_4, 20, 65);
            ev3_lcd_draw_string(ht_Red_3, 60, 45);
            ev3_lcd_draw_string(ht_Red_4, 60, 65);
            ev3_lcd_draw_string(ht_Green_3, 100, 45);
            ev3_lcd_draw_string(ht_Green_4, 100, 65);
            ev3_lcd_draw_string(ht_Blue_3, 140, 45);
            ev3_lcd_draw_string(ht_Blue_4, 140, 65);

            break;

        case 5: // 電流　電圧
            ev3_lcd_draw_string("Current,Voltage", 0, 10);

            ev3_lcd_draw_string(current, 10, 40);
            ev3_lcd_draw_string(voltage, 10, 60);
        }
        tslp_tsk(1);
    }
    return;
}

void tool_try_line() {
    char str_kp[10];
    char str_kd[10];
    int select = 300;

    lcd_reset();
    ev3_stp_cyc(EXIT_CYCHDR);

    pd_ready(LINE_SLOWEST);
    while (ev3_button_is_pressed(ENTER_BUTTON));

    for (;;) {
        while (!ev3_button_is_pressed(ENTER_BUTTON)) {
            // ライントレースのモード切替
            if (ev3_button_is_pressed(BACK_BUTTON)) {
                select++;
                pd_ready(select % 5); // LINE_SLOWEST(０)からLINE_FASTEST(４)まで
                while (ev3_button_is_pressed(BACK_BUTTON))
                    ;
                // 画面リセット
                lcd_reset();
            }

            // kp変更
            if (ev3_button_is_pressed(UP_BUTTON)) {
                kp += 0.05;
                while (ev3_button_is_pressed(UP_BUTTON))
                    ;
            }
            if (ev3_button_is_pressed(DOWN_BUTTON)) {
                kp -= 0.05;
                while (ev3_button_is_pressed(DOWN_BUTTON))
                    ;
            }
            // kd変更
            if (ev3_button_is_pressed(RIGHT_BUTTON)) {
                kd += 0.5;
                while (ev3_button_is_pressed(RIGHT_BUTTON))
                    ;
            }
            if (ev3_button_is_pressed(LEFT_BUTTON)) {
                kd -= 0.5;
                while (ev3_button_is_pressed(LEFT_BUTTON))
                    ;
            }

            // 表示
            sprintf(str_kp, "kp:%1.2f", kp);
            sprintf(str_kd, "kd:%1.2f", kd);
            switch (select % 5) {
            case 0:
                ev3_lcd_draw_string("LINE_SLOWEST", 0, 20);
                break;
            case 1:
                ev3_lcd_draw_string("LINE_SLOW", 0, 20);
                break;
            case 2:
                ev3_lcd_draw_string("LINE_MEDIUM", 0, 20);
                break;
            case 3:
                ev3_lcd_draw_string("LINE_FAST", 0, 20);
                break;
            case 4:
                ev3_lcd_draw_string("LINE_FASTEST", 0, 20);
                break;
            }
            ev3_lcd_draw_string(str_kp, 0, 50);
            ev3_lcd_draw_string(str_kd, 0, 70);
        }

        // ファイル作成
        // log_reset();
        switch (select % 5) {
        case 0:
            fprintf(line_log, "LINE_SLOWEST\n");
            break;
        case 1:
            fprintf(line_log, "LINE_SLOW\n");
            break;
        case 2:
            fprintf(line_log, "LINE_MEDIUM\n");
            break;
        case 3:
            fprintf(line_log, "LINE_FAST\n");
            break;
        case 4:
            fprintf(line_log, "LINE_FASTEST\n");
            break;
        }
        fprintf(line_log, "kp:%0.3f   kd:%0.3f   power:%d\n", kp, kd, power_pd);
        fprintf(line_log, "pid,p,d,diff1,ref_2\n");

        // 走行
        ev3_sta_cyc(LINE1L_ACROSS_CYCHDR);
        while (ev3_motor_get_counts(EV3_PORT_D) < 2000) {
            if (count_cychdr != before_count_cychdr)
            {
                fprintf(line_log, "%d,%d,%d,%d,%d\n", pd, p, d, diff1, ref_2);
                before_count_cychdr = count_cychdr;
            }
        }
        ev3_stp_cyc(LINE1L_ACROSS_CYCHDR);
        brake();

        log_close();
        ev3_motor_reset_counts(EV3_PORT_D);
    }
}

void tool_test_read_block() {
    // 色を求めるための変数
    int block_average_rgb[4][3] = {{}, {}, {}, {}};
    int block_sum_rgb[3] = {};
    int block_color_count[4][8] = {{}, {}, {}, {}};
    int count = 0;
    
    // ev3_motor_reset_counts(EV3_PORT_3);
    pd_ready(LINE_MEDIUM);
    ev3_sta_cyc(LINE2R_CYCHDR);
    ht_nxt_color_sensor_measure_rgb(EV3_PORT_4, &rgb_4);

    // ブロック4つのRGBの平均を求める
    for (int i = 0; i < 4; i++) {
        do {
            tslp_tsk(8);
            ht_nxt_color_sensor_measure_rgb(EV3_PORT_4, &rgb_4);
            // RGBを全て記録
            fprintf(block_color_log, "%d,%d,%d,%d\n", rgb_4.r, rgb_4.g, rgb_4.b, rgb_4.r + rgb_4.g + rgb_4.b);
        } while (rgb_4.r + rgb_4.g + rgb_4.b < 150);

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
        count--;
        block_sum_rgb[0] -= rgb_4.r;
        block_sum_rgb[1] -= rgb_4.g;
        block_sum_rgb[2] -= rgb_4.b;


        // 平均を求める
        block_average_rgb[i][0] = block_sum_rgb[0] / count;
        block_average_rgb[i][1] = block_sum_rgb[1] / count;
        block_average_rgb[i][2] = block_sum_rgb[2] / count;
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
            fprintf(data_log, "error\n");
            break;
        }

        // 書き込み
        fprintf(data_log, "%d:%s block\n", i + 1, color_name);
        fprintf(data_log, "\n");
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
    fprintf(block_color_set_value, "\n");

    // 色を音で知らせる
    for (int i = 0; i < 4; i++) {
        sound_play_color(block_color_result[i]);
        tslp_tsk(500);
    }
    for (int i = 0; i < 4; i++) {
        sound_play_color_keep[i] = block_color_result[i];
    }

    fclose(block_color_log);
}


void tool_test_read_device() {
    int rgb_sum_max[2][2]; // [横列(0が黒、1が白)][縦列(左が0,右が1)]
    int rgb_sum_min[2][2]; // [横列(0が黒、1が白)][縦列(左が0,右が1)]
    int line;

    for(line = 0; line < 2; line++) {
        pd_ready(LINE_SLOWEST);
        ev3_sta_cyc(LINE_DEVICE_GET_CYCHDR);
        rgb_sum_max[line][0] = 0;
        rgb_sum_max[line][1] = 0;
        rgb_sum_min[line][0] = 765;
        rgb_sum_min[line][1] = 765;

        ht_nxt_color_sensor_measure_rgb(EV3_PORT_3, &rgb_3);
        ht_nxt_color_sensor_measure_rgb(EV3_PORT_4, &rgb_4);
        tslp_tsk(10);

        // グラフ　何段目　列名　設定
        fprintf(device_color_log, "element:%d\n", line + 1);
        fprintf(device_color_log, "port3,port4,max3,max4\n");

        // 黒線の上の時だけ測る
        while(ev3_color_sensor_get_reflect(EV3_PORT_1) < WHITE_1);
        while(ev3_color_sensor_get_reflect(EV3_PORT_1) > AVERAGE_1);
        ht_nxt_color_sensor_measure_rgb(EV3_PORT_3, &rgb_3);
        ht_nxt_color_sensor_measure_rgb(EV3_PORT_4, &rgb_4);
        ht_nxt_color_sensor_measure_rgb(EV3_PORT_3, &rgb_3);
        ht_nxt_color_sensor_measure_rgb(EV3_PORT_4, &rgb_4);
        tslp_tsk(10);
        ht_nxt_color_sensor_measure_rgb(EV3_PORT_3, &rgb_3);
        ht_nxt_color_sensor_measure_rgb(EV3_PORT_4, &rgb_4);
        ht_nxt_color_sensor_measure_rgb(EV3_PORT_3, &rgb_3);
        ht_nxt_color_sensor_measure_rgb(EV3_PORT_4, &rgb_4);
        tslp_tsk(10);
        
        while(ev3_color_sensor_get_reflect(EV3_PORT_1) <= AVERAGE_1) {
            tslp_tsk(10);
            ht_nxt_color_sensor_measure_rgb(EV3_PORT_3, &rgb_3);
            ht_nxt_color_sensor_measure_rgb(EV3_PORT_4, &rgb_4);
            rgb_sum_3 = rgb_3.r + rgb_3.g + rgb_3.b;
            rgb_sum_4 = rgb_4.r + rgb_4.g + rgb_4.b;

            // 最大値を求める
            if(rgb_sum_max[line][0] < rgb_sum_3) {
                rgb_sum_max[line][0] = rgb_sum_3;
            }
            if(rgb_sum_max[line][1] < rgb_sum_4) {
                rgb_sum_max[line][1] = rgb_sum_4;
            }

            // 最小値を求める
            if(rgb_sum_min[line][0] > rgb_sum_3) {
                rgb_sum_min[line][0] = rgb_sum_3;
            }
            if(rgb_sum_min[line][1] > rgb_sum_4) {
                rgb_sum_min[line][1] = rgb_sum_4;
            }

            fprintf(device_color_log, "%d,%d,%d,%d\n", rgb_sum_3, rgb_sum_4, rgb_sum_max[line][0], rgb_sum_max[line][1]);
        }
        judge_ht_color_device(rgb_sum_max[line][0], rgb_sum_max[line][1], &device_color_result[line][0], &device_color_result[line][1]);
        if(line == 0) {
            device_get_position = 0;
            ev3_stp_cyc(LINE_DEVICE_GET_CYCHDR);
            brake();
            side_device_get(true, true);
            ev3_sta_cyc(LINE_DEVICE_GET_CYCHDR);
        }
    }
    ev3_stp_cyc(LINE_DEVICE_GET_CYCHDR);
    brake();
    tslp_tsk(100);

    // 残りの1列をを求める
    bool white_exist[2] = {false, false}; // 列の白の存在
    for(int i = 0; i < 2; i++) {
        for(int j = 0; j < 2; j++) {
            if(device_color_result[i][j] == COLOR_WHITE) {
                white_exist[j] = true;
            }
        }
    }
    for(int j = 0; j < 2; j++) {
        if(white_exist[j] == true) {
            device_color_result[2][j] = COLOR_BLACK;
        } else {
            device_color_result[2][j] = COLOR_WHITE;
        }
    }

    // 書き込み
    // プログラムに入れる求めた定数
    fprintf(block_color_set_value, "device_rgb_sum_value\n");
    fprintf(block_color_set_value, "if(max_sum_3 < %d) {\n", rgb_sum_max[1][0] - 50);
    fprintf(block_color_set_value, "if(max_sum_4 < %d) {\n", rgb_sum_max[1][1] - 50);
    // 最大値、最小値
    fprintf(data_log, ",maxBlack,minBlack,maxWhite,minWhite\n");
    fprintf(data_log, "port3,%d,%d,%d,%d\n", rgb_sum_max[0][0], rgb_sum_min[0][0], rgb_sum_max[1][0], rgb_sum_min[1][0]);
    fprintf(data_log, "port4,%d,%d,%d,%d\n", rgb_sum_max[0][1], rgb_sum_min[0][1], rgb_sum_max[1][1], rgb_sum_min[1][1]);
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
    fclose(device_color_log);
}
