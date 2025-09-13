#pragma once
// PortView 無限ループ
extern void tool_port_view();

// ライントレースを値を調整しながら試すことができる 無限ループ
extern void tool_try_line();

/** 普段のプログラムにも使う
 * ライントレースで４つのブロックを読んで色によるRGBの比率を調べる
 * 色を確かめるときの並べ方　赤→青→緑→黄
 */
extern void tool_test_read_block();

/** 普段のプログラムにも使う
 * ライントレースで４つのデバイスを読んで黒と白のsum_rgbの最大値を調べる
 * 並べ方は 1列目黒 2列目白
 */
extern void tool_test_read_device();
