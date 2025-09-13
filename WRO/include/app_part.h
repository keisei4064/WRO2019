#pragma once
// app.cをパーツ分けしたもの

// 初期設定 エンターボタンを押すまで待機
extern void setting();

// パート　デバイスを2個拾ってデバイス地帯から抜ける
extern void part_get_device();

// パート　デバイス，コードを置く
extern void part_put_device();

/** パート　ケーブルを拾う
 * \linetrace_angle     ライントレースする角度
 */
extern void part_get_cable(int linetrace_angle);

// パート　デバイスを拾う線に乗ってから1段目のデバイスまでライントレース
extern void part_linetrace_to_device_get_place();
