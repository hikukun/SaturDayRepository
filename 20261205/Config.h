#pragma once

namespace Config
{
    // 画面設定
    constexpr int SCREEN_WIDTH = 1280;
    constexpr int SCREEN_HEIGHT = 720;


    // Cubeの大きさ
    constexpr float CUBE_SIZE = 160.0f;

    // 移動速度
    constexpr float MOVE_SPEED = 10.0f;

    // カメラ設定
    constexpr float CAMERA_X = 0.0f;
    constexpr float CAMERA_Y = 250.0f;
    constexpr float CAMERA_Z = -800.0f;

    // カメラの注視点
    constexpr float TARGET_X = 0.0f;
    constexpr float TARGET_Y = 0.0f;
    constexpr float TARGET_Z = 600.0f;
}