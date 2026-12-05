#pragma once

#include <memory>
#include <vector>

#include "Cube.h"

class Game
{
private:
    // 複数のCubeを管理
    std::vector<std::shared_ptr<Cube>> cubes;

    // 操作対象
    int selectedIndex;

    // 描画順
    bool reverseDrawOrder;

    // Zバッファの有効・無効
    bool useZBuffer;

    // キーの状態
    bool previousTKey;
    bool previousRKey;
    bool previousBKey;

    // カメラの高さ
    float cameraY;

private:
    void Init();
    void Update();
    void Draw();

    void UpdateInput();
    void UpdateCamera();

    void DrawObjects();

    void ResetObjects();

public:
    Game();

    void Run();
};