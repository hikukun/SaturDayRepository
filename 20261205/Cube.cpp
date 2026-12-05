#include "Cube.h"

//----------------------------------------
// コンストラクタ
//----------------------------------------
Cube::Cube(VECTOR position, float size, unsigned int color)
{
    this->position = position;
    this->initialPosition = position;
    this->size = size;
    this->color = color;
}

//----------------------------------------
// 行列を使った移動
//----------------------------------------
void Cube::Move(float x, float y, float z)
{
    // 移動行列を作成する
    MATRIX moveMatrix = MGetTranslate(VGet(x, y, z));

    // 現在の座標に移動行列を適用する
    position = VTransform(position, moveMatrix);
}

//----------------------------------------
// Cubeの描画
//----------------------------------------
void Cube::Draw() const
{
    // Cubeの最小座標
    VECTOR minPosition =
    {
        position.x - size,
        position.y - size,
        position.z - size
    };

    // Cubeの最大座標
    VECTOR maxPosition =
    {
        position.x + size,
        position.y + size,
        position.z + size
    };

    // 立方体を描画
    DrawCube3D(minPosition, maxPosition, color, GetColor(0, 0, 0), TRUE);
}

//----------------------------------------
// 初期位置に戻す
//----------------------------------------
void Cube::Reset()
{
    position = initialPosition;
}

//----------------------------------------
// 現在位置を取得
//----------------------------------------
VECTOR Cube::GetPosition() const
{
    return position;
}