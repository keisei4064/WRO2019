#!/bin/bash

#ディレクトリ移動
cd /home/keise/hrp2/sdk/WRO2019_Japan

#        下↓  のプログラムをコンパイル
make app=WRO

if [ $? -ne 0 ]; then
    #コンパイル失敗
    echo "コンパイル失敗"

else
    #コンパイル成功
    echo "コンパイル成功"
    
    #生成されたappをrun2019の名前でコピー
    cp app run2019

    #run2019をEV3へ転送
    mv -t D:/ev3rt/apps run2019

    if [ $? -ne 0 ]; then
        #転送失敗
        echo "EV3が見つかりません"
    else
        #転送成功
        echo "ダウンロード完了"
    fi
fi
