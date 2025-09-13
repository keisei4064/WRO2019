#pragma once
/* デバイスのを持ったり外したり回転させたり */

// ターンテーブルの遊び
#define TURNTABLE_PLAY 45

// turntable_cychdrのモード
typedef enum {
    TURNTABLE_STOP,
    TURNTABLE_FIX_PLAY,
    TURNTABLE_ROTATE,
} turntable_cychdr_mode_t;

// アームの状態
typedef enum {
    ARM_CONDITION_CLOSE = 0,          // 完全に閉じた状態
    ARM_CONDITION_OPEN_LITTLE = -170,    // ターンテーブルが回転するよう最低限開いた状態
    ARM_CONDITION_OPEN_MEDIUM = -200,    // ターンテーブルを拾うときにぎりぎり当たらないよう開いた状態
    ARM_CONDITION_OPEN_MUCH = -300,      // デバイスを置く直前のケーブルが壁より高くなるよう開いた状態
    ARM_CONDITION_OPEN_FULL = -475,      // 完全に開いた状態
} arm_cychdr_condition_t;
// arm_cychdrのモード
typedef enum {
    ARM_STOP,
    ARM_ROTATE,
    ARM_FULL_OPEN,
    ARM_FULL_CLOSE,
} arm_cychdr_mode_t;


/** デバイスを持ったり置いたり　
 * end_arm_cychdrで終了確認
 * \how 0:デバイスをとる 完了待ち
 *      1:アームを閉じる
 *      2:ARM_CONDITION_OPEN_LITTLEの状態にする
 *      3:ARM_CONDITION_OPEN_MEDIUMの状態にする
 *      4:ARM_CONDITION_OPEN_MUCHの状態にする
 *      5:デバイスをそっと離す 完了待ち
 *      6:デバイスを枠の中に置く 完了待ち
 */
extern void arm_move(int how);

/** デバイスの回転台を初期位置にリセット 
 * arm_up が真のとき end_turntable_reset_cychdr で終了確認
 * arm_up が偽のとき end_turntable_cychdr で終了確認
 * アームがターンテーブルが回るよう開いている状態で使う
 * \arm_up  真でアームをたたんでリセット　偽でアームは動かさずターンテーブルだけリセット
 */
extern void rotation_reset_device(bool arm_up);

/** デバイスの回転
 * end_turntable_cychdrで終了確認
 * \angle   回す角度　左のターンテーブルが時計回り、右が反時計で正
 */
extern void rotation_device(int angle);

/** 回すべきターンテーブルの回転角度の計算
 * target_device    拾うデバイスの目標の角度
 * 戻り値           回すべきターンテーブルの回転角度
 */
extern int calc_rotation_angle_turntable(int target_device);

/** ()今のターンテーブルの角度と目標の角度との差を求める
 * \target_angle    目標のターンテーブルの角度
 * 戻り値           目標と今のターンテーブルの角度の差
 */
extern int calc_diff_turntable(int target_angle);

/** ターンテーブルの遊びによるずれを直す 
 * end_turntable_cychdrで終了確認
*/
extern void rotation_fix_play();

/** 今いる場所で横に拾えるデバイスがあれば拾う
 * \get_left_side   左のデバイスを拾う場合真
 * \get_right_side  右のデバイスを拾う場合真
 * 戻り値　拾ったか拾っていないか(真偽)
*/
extern bool side_device_get(bool get_left_side, bool get_right_side);

/** 今いる場所で後ろに拾えるデバイスがあれば拾う
 * \get_left_side   左のデバイスを拾う場合真
 * \get_right_side  右のデバイスを拾う場合真
 * 戻り値　拾ったか拾っていないか(真偽)
*/
extern bool behind_device_get(bool get_left_side, bool get_right_side);

/** 引数に入れた色のデバイスは輪っかがついてるか否か
 * \test_color  調べる色
 */
extern bool check_ring_device(int test_color);


/** ゆっくりARM_CONDITION_OPEN_MEDIUMの状態にする
 * end_arm_cychdrで終了確認
 */
extern void arm_up_to_medium_slow();

/** ゆっくりARM_CONDITION_OPEN_LITTLEの状態にする
 * end_arm_cychdrで終了確認
 */
extern void arm_up_to_little_slow();
