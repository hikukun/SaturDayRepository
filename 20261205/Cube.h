#pragma once

#include "DxLib.h"

class Cube
{
private:
    // 現在位置
    VECTOR position;

    // 初期位置
    VECTOR initialPosition;

    // 大きさ
    float size;

    // 色
    unsigned int color;

public:
    Cube(VECTOR position, float size, unsigned int color);

    // 行列を使った移動
    void Move(float x, float y, float z);

    // 描画
    void Draw() const;

    // 初期位置に戻す
    void Reset();

    // 現在位置を取得
    VECTOR GetPosition() const;
};