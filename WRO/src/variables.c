// 定数 グローバル変数の定義
#include <stdint.h>
#include <stdbool.h>
#include "variables.h"
#include "ev3api.h"
#include "wro_device.h"

#include "surprise.h"
#include "surprise_move.h"

int i;

bool count_cychdr, before_count_cychdr;

int angle_A;
int angle_B;
int angle_C;
int angle_D;
int angle_C_before;
int angle_D_before;
int power_A;
int power_B;
int power_C;
int power_D;

uint8_t col_1;
uint8_t col_2;
uint8_t ref_1;
uint8_t ref_2;

uint8_t col_3;
uint8_t col_4;
rgb_raw_t rgb_3;
rgb_raw_t rgb_4;
int rgb_sum_3;
int rgb_sum_4;

int16_t turntable_now;
int16_t deviceLR_now[2];
int16_t deviceLR_target[2];
int device_color_angle[8];

int block_color_result[4];
int device_color_result[3][2];

int sound_play_color_keep[10];

// 追加分↓
bool device_have[2];
int device_get_position;

int color_get_device[2] = {COLOR_BLACK, COLOR_BLACK};
int color_ring_device[5] = {COLOR_BLACK, -10, -10, -10, -10};

const int turn_get_device = 41;

volatile bool end_turntable_cychdr = true;
volatile bool end_arm_cychdr = true;
volatile bool end_turntable_reset_cychdr = true;

int arm_angle_now;
int arm_angle_before;

// サプライズ用↓
bool block_none[8];
int none_block_color = 0;
