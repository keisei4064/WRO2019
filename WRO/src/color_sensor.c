/* カラーセンサー関連 */
#include "ev3api.h"
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <math.h>

#include "variables.h"
#include "other.h"
#include "sound.h"
#include "data_log.h"
#include "color_sensor.h"
#include "surprise.h"
#include "surprise_move.h"

// const rgb_ratio_t Red_ratio     = {0.73, 0.19, 0.09, 254}; // 赤のブロックのRGBの比率とsum
// const rgb_ratio_t Blue_ratio    = {0.19, 0.30, 0.51, 350}; // 青のブロックのRGBの比率とsum
// const rgb_ratio_t Green_ratio   = {0.20, 0.49, 0.31, 185}; // 緑のブロックのRGBの比率とsum
// const rgb_ratio_t Yellow_ratio  = {0.47, 0.44, 0.09, 548}; // 黄のブロックのRGBの比率とsum
// const rgb_ratio_t Black_ratio   = {0.28, 0.35, 0.37, 57};  // 黒のブロックのRGBの比率とsum
// const rgb_ratio_t White_ratio   = {0.33, 0.33, 0.33, 765}; // 白のブロックのRGBの比率とsum

const rgb_ratio_t Red_ratio     = {0.61, 0.25, 0.14, 333}; // 赤のブロックのRGBの比率とsum
const rgb_ratio_t Blue_ratio    = {0.17, 0.29, 0.54, 299}; // 青のブロックのRGBの比率とsum
const rgb_ratio_t Green_ratio   = {0.25, 0.43, 0.32, 245}; // 緑のブロックのRGBの比率とsum
const rgb_ratio_t Yellow_ratio  = {0.47, 0.42, 0.11, 546}; // 黄のブロックのRGBの比率とsum
const rgb_ratio_t Black_ratio   = {0.30, 0.34, 0.35, 102}; // 黒のブロックのRGBの比率とsum
const rgb_ratio_t White_ratio   = {0.34, 0.34, 0.32, 762}; // 白のブロックのRGBの比率とsum


int judge_ht_color_block(rgb_raw_t RGB_value) {
    int color_result;
    int sumRGB = RGB_value.r + RGB_value.g + RGB_value.b;
    double min_diff;
    rgb_ratio_t testRatio;
    testRatio.r = (double)RGB_value.r / sumRGB;
    testRatio.g = (double)RGB_value.b / sumRGB;
    testRatio.b = (double)RGB_value.b / sumRGB;
    testRatio.sum = sumRGB;
    // ↓一致率で比べる
    double red_diff    = match_rate(testRatio.r, Red_ratio.r)    + match_rate(testRatio.g, Red_ratio.g)    + match_rate(testRatio.b, Red_ratio.b)    + fabs((double)testRatio.sum / Red_ratio.sum - 1.00);
    double blue_diff   = match_rate(testRatio.r, Blue_ratio.r)   + match_rate(testRatio.g, Blue_ratio.g)   + match_rate(testRatio.b, Blue_ratio.b)   + fabs((double)testRatio.sum / Blue_ratio.sum - 1.00);
    double green_diff  = match_rate(testRatio.r, Green_ratio.r)  + match_rate(testRatio.g, Green_ratio.g)  + match_rate(testRatio.b, Green_ratio.b)  + fabs((double)testRatio.sum / Green_ratio.sum - 1.00);
    double yellow_diff = match_rate(testRatio.r, Yellow_ratio.r) + match_rate(testRatio.g, Yellow_ratio.g) + match_rate(testRatio.b, Yellow_ratio.b) + fabs((double)testRatio.sum / Yellow_ratio.sum - 1.00);
    double black_diff  = match_rate(testRatio.r, Black_ratio.r)  + match_rate(testRatio.g, Black_ratio.g)  + match_rate(testRatio.b, Black_ratio.b)  + fabs((double)testRatio.sum / Black_ratio.sum - 1.00);
    double white_diff  = match_rate(testRatio.r, White_ratio.r)  + match_rate(testRatio.g, White_ratio.g)  + match_rate(testRatio.b, White_ratio.b)  + fabs((double)testRatio.sum / White_ratio.sum - 1.00);
    // ↓差で比べる
    // double red_diff    = fabs(testRatio.r - Red_ratio.r)    + fabs(testRatio.g - Red_ratio.g)    + fabs(testRatio.b - Red_ratio.b)    + fabs((double)testRatio.sum / Red_ratio.sum - 1.00);
    // double blue_diff   = fabs(testRatio.r - Blue_ratio.r)   + fabs(testRatio.g - Blue_ratio.g)   + fabs(testRatio.b - Blue_ratio.b)   + fabs((double)testRatio.sum / Blue_ratio.sum - 1.00);
    // double green_diff  = fabs(testRatio.r - Green_ratio.r)  + fabs(testRatio.g - Green_ratio.g)  + fabs(testRatio.b - Green_ratio.b)  + fabs((double)testRatio.sum / Green_ratio.sum - 1.00);
    // double yellow_diff = fabs(testRatio.r - Yellow_ratio.r) + fabs(testRatio.g - Yellow_ratio.g) + fabs(testRatio.b - Yellow_ratio.b) + fabs((double)testRatio.sum / Yellow_ratio.sum - 1.00);
    // double black_diff  = fabs(testRatio.r - Black_ratio.r)  + fabs(testRatio.g - Black_ratio.g)  + fabs(testRatio.b - Black_ratio.b)  + fabs((double)testRatio.sum / Black_ratio.sum - 1.00);
    // double white_diff  = fabs(testRatio.r - White_ratio.r)  + fabs(testRatio.g - White_ratio.g)  + fabs(testRatio.b - White_ratio.b)  + fabs((double)testRatio.sum / White_ratio.sum - 1.00);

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
    // if(min_diff > black_diff) {
    //     min_diff = black_diff;
    //     color_result = COLOR_BLACK;
    // } 
    if(min_diff > white_diff) {
        min_diff = white_diff;
        color_result = COLOR_WHITE;
    }

    fprintf(data_log, "%d,%d,%d,%d,%d,%1.2f,%1.2f,%1.2f,%1.2f,%1.2f,%1.2f,%1.2f\n", color_result, rgb_4.r, rgb_4.g, rgb_4.b, sumRGB, min_diff, red_diff, blue_diff, green_diff, yellow_diff, black_diff, white_diff);

    return color_result;
}

void judge_ht_color_device(int max_sum_3, int max_sum_4, int *color_result_3, int *color_result_4) {
    if(max_sum_3 < 94) {
        *color_result_3 = COLOR_BLACK;
    } else {
        *color_result_3 = COLOR_WHITE;
    }
    if(max_sum_4 < 171) {
        *color_result_4 = COLOR_BLACK;
    } else {
        *color_result_4 = COLOR_WHITE;
    }
    return;
}
