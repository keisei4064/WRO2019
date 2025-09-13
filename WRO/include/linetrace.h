#pragma once
/* ライントレース */

extern float kp;
extern float kd;
extern int power_pd;
extern int p,d;

// ライントレースの速さ
typedef enum {
    LINE_SLOWEST,
    LINE_SLOW,
    LINE_MEDIUM,
    LINE_FAST,
    LINE_FASTEST,
} linetrace_t;

// 計算したpdの値
extern int pd;

// 今回の差
extern int diff1;
// 前回の差
extern int diff2;
//-----------------------------------------------------ここまでグローバル変数の定義

/** pd制御に使う係数の設定
 * \line_type   どの設定をするか
 */
extern void pd_ready(linetrace_t line_type);

/** pd制御の計算
 * \measure 測定値
 * \target  目標値
 */
extern int pd_calc(float measure, float target);

/** 1個のセンサーでライントレース。ループしない。pd_readyをしてから使用する。
 * \port    ライントレースするポート EV3_PORT_1 の形
 * \left    左側でライントレースをするときは１,右側は-1
 */
extern void line_one(int port, int left);

/** 片側ライントレースをしてもう一方のセンサーが黒の時は直進する
 * \port    ライントレースに使うポート EV3_PORT_1 の形
 * \left   左側でライントレースをするときは１,右側は-1
 */
extern void line_one_across(int port, int left);

/** デバイスを取るとき、拾うときのライントレース。ループしない。pd_readyをしてから使用する。
 * \port    ライントレースするポート EV3_PORT_1 の形
 * \left    左側でライントレースをするときは１,右側は-1
 */
extern void line_one_center(int port, int left);

/** 片側ライントレースをしてもう一方のセンサーが黒の時は直進する　デバイスを取るとき、拾うとき
 * \port    ライントレースに使うポート EV3_PORT_1 の形
 * \left   左側でライントレースをするときは１,右側は-1
 */
extern void line_one_across_center(int port, int left);

/** ライントレースの前に指定したポートのカラーセンサーをその場で回転して目標値に合わせる　
 * \port            線に合わせるポート EV3_PORT_1 の形
 * \target_value    カラーセンサーの目標値
 * \left            線の左側で合わせるときは１,右側は-1
 */
extern void line_fit(int port, int target_value, int left);



//             ↓  周期ハンドラ　↓   　　app.hに書く

// // 周期ハンドラ 1のセンサーで黒線の左側でライントレース
// extern void line1l_cychdr(intptr_t unused);
// // 周期ハンドラ 1のセンサーで黒線の右側でライントレース
// extern void line1r_cychdr(intptr_t unused);
// // 周期ハンドラ 2のセンサーで黒線の左側でライントレース
// extern void line2l_cychdr(intptr_t unused);
// // 周期ハンドラ 2のセンサーで黒線の右側でライントレース
// extern void line2r_cychdr(intptr_t unused);
// // 周期ハンドラ 1のセンサーで黒線の左側でライントレース 逆のセンサーが黒を読んだとき直進
// extern void line1l_across_cychdr(intptr_t unused);
// // 周期ハンドラ 1のセンサーで黒線の右側でライントレース 逆のセンサーが黒を読んだとき直進
// extern void line1r_across_cychdr(intptr_t unused);
// // 周期ハンドラ 2のセンサーで黒線の左側でライントレース 逆のセンサーが黒を読んだとき直進
// extern void line2l_across_cychdr(intptr_t unused);
// // 周期ハンドラ 2のセンサーで黒線の右側でライントレース 逆のセンサーが黒を読んだとき直進
// extern void line2r_across_cychdr(intptr_t unused);
