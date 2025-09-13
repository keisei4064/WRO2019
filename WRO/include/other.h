#pragma once
// 関数色々

/** 数値が範囲の中にあるか確かめる関数　double型
 * \test_value   試験値
 * \min          範囲の最小値　等値を含む
 * \max          範囲の最大値　等値を含む
 * \戻り値 bool   試験値が範囲内であるかの真偽
 */
extern bool rangeCheck(double test_value, double min, double max);

/** 試験値と比較値の一致してない率を返す
 * \test_value          試験値
 * \comparison_value    比較値
 * \戻り値              一致してない率(絶対値)
 */
extern double match_rate(double test_value, double comparison_value);

/** 入力された車体の回転角の状態まで回転するためのモーターの回転角度を返す
 * \turn_angle  目標の車体が回転する角度
 */
extern int turn_motor_angle_calculate(int turn_angle);

/** ライントレース以外の周期ハンドラがすべて終了するまで待機 */
extern void wait_cychdr_end();
