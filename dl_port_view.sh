#!/bin/bash

#ディレクトリ移動
cd /home/keise/hrp2/sdk/WRO2019_Toyama

#        下↓  のプログラムをコンパイル
make app=port_view_toyama

if [ $? -ne 0 ]; then
    #コンパイル失敗
    echo "コンパイル失敗"

else
    #コンパイル成功
    echo "コンパイル成功"
    
    #生成されたappをPort_viewの名前でコピー
    cp app port_view

    #Port_viewをEV3へ転送
    mv -t F:/ev3rt/apps port_view

    if [ $? -ne 0 ]; then
        #転送失敗
        echo "EV3が見つかりません"
    else
        #転送成功
        echo "ダウンロード完了"
    fi
fi
