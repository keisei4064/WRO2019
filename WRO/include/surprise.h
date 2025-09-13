#pragma once

// サプライズルール関係

// 黒を含めて最初の4つのブロックを読む
// 1:
extern void surprise_block_color_allread();

// ブロックの色を読んだ後の場所からデバイスの色全てを読んでケーブルを拾ってデバイスを拾うところまで移動
// 3～5:
extern void surprise_device_color_allread();

/** デバイスの色をすべて読む だけ */
extern void surprise_tool_test_read_all_device();

/** ブロックを読んだハイテックセンサーのrgbから"デバイスの色"(赤青緑黄白黒)を判断してカラーナンバーで出力
 * \port        デバイスを読んだHTカラーセンサーのポート
 * \RGB_value   判別するhtセンサーのRGBの値
 * \戻り値      求めたカラーナンバー
 */
extern int surprise_judge_ht_color_device(int port, rgb_raw_t RGB_value);

/** 指定した色のデバイスを拾う
 * \get_device_color    拾うデバイスの色
 * \get_left_side   左のデバイスを拾う場合真
 * \get_right_side  右のデバイスを拾う場合真
 * \two_device_get  2個拾う場合真　1個の場合偽
 */
extern void surprise_part_get_device(int get_device_color, bool get_left_side, bool get_right_side, bool two_device_get);

/** 指定した色のデバイスを前で拾う　1個
 * \get_device_color    拾うデバイスの色
 */ 
extern void surprise_part_get_device_front(int get_device_color);

/** ケーブルか前で撮ったデバイスを真ん中の四角の中に入れる
 * 四角の前の線の上にタイヤがある状態で使う
 * \first_turn_left     最初に左に曲がる場合真　右に曲がる場合偽
 * \last_turn_left      最後に左に曲がる場合真　右に曲がる場合偽
 */
extern void surprise_put_center_square(bool first_turn_left, bool last_turn_left);

//…待ちます一秒
extern void surprise_wait();
