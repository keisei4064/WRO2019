#pragma once
/* モーターで動く基本動作 */

#define ON_LINE_JUST 165    // BLACK 以下になってからタイヤが黒線の真ん中に来るまで進む角度 LL RL
#define ON_LINE_1_LR 210    // BLACK 以下になってから進む角度 左に曲がってセンサー1が黒線の右に来る
#define ON_LINE_1_RR 120    // BLACK 以下になってから進む角度 右に曲がってセンサー1が黒線の右に来る
#define ON_LINE_2_LL 60     // BLACK 以下になってから進む角度 左に曲がってセンサー2が黒線の左に来る
#define ON_LINE_2_LR 105    // BLACK 以下になってから進む角度 左に曲がってセンサー2が黒線の右に来る
#define ON_LINE_2_RL 260    // BLACK 以下になってから進む角度 右に曲がってセンサー2が黒線の左に来る
#define ON_LINE_2_RR 215    // BLACK 以下になってから進む角度 右に曲がってセンサー2が黒線の右に来る

/** 指定した角度前後移動する関数。マイナスはパワー。ブレーキはしない。角度が0でオンのみ。
 * \power   パワー
 * \angle   回転角度
 */
extern void straight(int power, int angle);

/** 指定した角度タンクで前後移動する関数。マイナスはパワー。ブレーキはしない。角度が0でオンのみ。
 * \C_power     パワー 前は+　後ろは-
 * \D_power     パワー 前は+　後ろは-
 * \angle   回転角度
 */
extern void tank(int C_power, int D_power, int angle);


// 両輪のブレーキ
extern void brake();

// 両輪の角度リセット
extern void CDreset();

/** 両輪で指定した角度になるよう回転。turn_angleが正の値で反時計回り。ブレーキはしない。
 * \power       パワー
 * \turn_angle  回転後の角度
 */
extern void turn_both(int power, int turn_angle);

/** 片輪で指定した角度になるよう回転。turn_angleが正の値で反時計回り。ブレーキはしない。
 * \power       パワー
 * \turn_angle  回転後の角度
 * \back        真の時バックして回転する
 */
extern void turn_one(int power, int turn_angle, bool back);

/** カラーセンサーに黒線がくるまで両輪で曲がる。ブレーキあり
 * \port        線に合わせるセンサーのポート EV3_PORT_1 の形
 * \move_left   真で左に曲がる
 * \line_left  真で線の左側に合わせる 偽で右
 */
extern void lineturn_both(sensor_port_t port, bool move_left, bool line_left);

/** カラーセンサーに黒線がくるまで片輪で曲がる。ブレーキあり
 * \port        線に合わせるセンサーのポート EV3_PORT_1 の形
 * \move_left   真で左に曲がる
 * \line_left  真で線の左側に合わせる 偽で右
 * \back        真の時バックして回転する
 */
extern void lineturn_one(sensor_port_t port, bool move_left, bool line_left, bool back);

/** 指定したカラーセンサーが1本線を飛び越えるまで両輪で回転 ブレーキなし
 * \port        線に合わせるセンサーのポート EV3_PORT_1 の形
 * \move_left   真で左に曲がる
 */
extern void lineturn_both_through(sensor_port_t port, bool move_left);

/** 指定したカラーセンサーが1本線を飛び越えるまで片輪で回転 ブレーキなし
 * \port        線に合わせるセンサーのポート EV3_PORT_1 の形
 * \move_left   真で左に曲がる
 * \back        真の時バックして回転する
 */
extern void lineturn_one_through(sensor_port_t port, bool move_left, bool back);

/** カラーセンサーの左右の値の差が0になるよう回転する。ブレーキ付き。
 */
extern void light_equal();

/** 壁当て ブレーキあり
 * \direction   真で前　偽でバック
 */
extern void wall_push(bool direction);

/** 壁当て ブレーキあり ケーブル取る用
 * \direction   真で前　偽でバック
 */
extern void wall_push_cable(bool direction);


// 未完成
/** 正確な両輪のブレーキ
 * 前進の時のみ
 */
extern void brake_perfect();


/*主にPD制御の黒線までの移動に使う
 *\sensor_port_t  黒線を読むセンサー
 *\count_line  黒線を通る数
 */
void wait_line(sensor_port_t port, int count_line);
