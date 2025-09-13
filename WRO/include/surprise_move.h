#pragma once


/** 2回目のデバイスを置いた後曲がる
 * \left    真で左に曲がり、ポート1のカラーセンサーが線の右に来る
 *          偽で右に曲がり、ポート2のカラーセンサーが線の右に来る
 */
void surprise_lineturn_after_put_device(bool left);

// 2回目のデバイスを置いた後1個目のケーブルの前まで移動
extern void surprise_move_device_put2_to_cable1();

// 2回目のデバイスを置いてからもう一度デバイスを拾う位置まで移動する
extern void surprise_onemore_device();

// デバイスを拾ったところからゴール
extern void surprise_goal_from_get_device();

// 二個目を置いた後に色デバイスを回収してゴール
extern void surprise_goal_with_color();

/** デバイスを枠に置いて曲がった後から ライントレースしてlineturn_one
 * \left_side   真でLINE1R_ACROSS_CYCHDR　偽でLINE2R_ACROSS_CYCHDR
 * \turn_left   真でポート2のカラーセンサーが線の右、偽でポート1のカラーセンサーが線の右　に来るよう曲がる
 */
void surprise_linetrace_lineturn_one_from_middle_line(bool left_side, bool turn_left);
