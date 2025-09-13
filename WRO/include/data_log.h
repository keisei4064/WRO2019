#pragma once
// データロギング

extern FILE *now_log; // 今読み書き中のデータ

extern FILE *data_log; // プログラム全体のログ
extern FILE *block_color_log;   // 最初のブロックを読むときのセンサーのすべての値
extern FILE *device_color_log;  // デバイスを読むときのセンサーのすべての値
extern FILE *line_log; // ライントレースのログ
extern FILE *block_color_set_value; // 色の設定値を求めた結果


// すべてのファイルを空にし作る
extern void log_reset();

// すべてのファイルを閉じる
extern void log_close();

// EV3の画面リセット
extern void lcd_reset();
