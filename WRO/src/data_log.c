/* データロギング */
#include "ev3api.h"
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdarg.h>
#include "variables.h"
#include "sound.h"
#include "data_log.h"
#include "surprise.h"
#include "surprise_move.h"

FILE *now_log;

FILE *data_log;
FILE *block_color_log;
FILE *device_color_log;
FILE *line_log;
FILE *block_color_set_value;

void log_reset() {
    // ファイル作成
    data_log = fopen("data_log.csv","w");
    fprintf(data_log, "General\n");
    
    block_color_log = fopen("block_color_log.csv","w");
    fprintf(block_color_log, "block_color_log\n");
    fprintf(block_color_log, "R,G,B,sum\n"); // グラフ　列名　設定
    
    device_color_log = fopen("device_color_log.csv","w");
    fprintf(device_color_log, "device_color_log\n");

    line_log = fopen("line_log.csv","w");
    fprintf(line_log, "Linetrace\n");

    block_color_set_value = fopen("block_color_set_value.txt","a");
    fprintf(block_color_set_value, "\nColor_set_value\n");
}

void log_close() {
    fclose(data_log);
    fclose(block_color_log);
    fclose(device_color_log);
    fclose(line_log);
    fclose(block_color_set_value);
}

void lcd_reset() {
    for(i = 0; i < 12; i++) {
        ev3_lcd_draw_string("                            ", 0, 10 * i);
    }
}
