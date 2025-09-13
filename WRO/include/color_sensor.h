#pragma once
/* カラーセンサー関連 */

#define AVERAGE_1 27    // ポート1のカラーセンサーの最大値と最小値の平均値
#define AVERAGE_2 32    // ポート2のカラーセンサーの最大値と最小値の平均値
#define MIDDLE_1 22     // ポート1のカラーセンサー ラインの真ん中に車体がくる値 デバイスを置くとき
#define MIDDLE_2 17     // ポート2のカラーセンサー 両脇のデバイスのの真ん中に車体がくる値　デバイスを拾うとき

#define BLACK_1 11  // ポート1の最小値+10
#define BLACK_2 15  // ポート2の最小値+10
#define WHITE_1 43  // ポート1の最大値-10
#define WHITE_2 49  // ポート2の最大値-10

/* RGBの比(double)とRGBの和(int)を格納する構造体
{
    double r; \ 赤の比
    double g; \ 緑の比
    double b; \ 青の比
    int sum;  \ RGB_sum
}*/
typedef struct {
    double r; // 赤
    double g; // 緑
    double b; // 青
    int sum;
} rgb_ratio_t;


/** ブロックを読んだハイテックセンサーのrgbから色を判断してカラーナンバーで出力
 * \RGB_value   判別するhtセンサーのRGBの値
 * \戻り値      求めたカラーナンバー
 */
extern int judge_ht_color_block(rgb_raw_t RGB_value);

/** 2つのデバイスを同時に読んだ値の最大値から黒白を判別してカラーナンバーを引数に入れる
 * \max_sum_3 ポート3のhtセンサーのrgb_sumの最大値
 * \max_sum_4 ポート4のhtセンサーのrgb_sumの最大値
 * \ *color_result_3 結果のカラーナンバーを入れる変数のアドレス
 * \ *color_result_4 結果のカラーナンバーを入れる変数のアドレス
 */
extern void judge_ht_color_device(int max_sum_3, int max_sum_4, int *color_result_3, int *color_result_4);
