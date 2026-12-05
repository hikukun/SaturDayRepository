#include "Game.h"
#include "Config.h"

#include "DxLib.h"

//----------------------------------------
// コンストラクタ
//----------------------------------------
Game::Game()
{
    selectedIndex = 0;

    reverseDrawOrder = false;

    // Zバッファを有効にする
    useZBuffer = true;

    previousTKey = false;
    previousRKey = false;
    previousBKey = false;

    cameraY = Config::CAMERA_Y;
}

//----------------------------------------
// 初期化
//----------------------------------------
void Game::Init()
{
    // Zバッファの設定
    SetUseZBuffer3D(TRUE);
    SetWriteZBuffer3D(TRUE);

    // 赤いCube
    cubes.push_back(
        std::make_shared<Cube>
        (VGet(0.0f, 0.0f, 400.0f),
            Config::CUBE_SIZE,
            GetColor(255, 0, 0)
        )
    );

    // 青いCube
    cubes.push_back(
        std::make_shared<Cube>(
            VGet(0.0f, 0.0f, 700.0f),
            Config::CUBE_SIZE,
            GetColor(0, 0, 255)
        )
    );

    // 緑のCube
    cubes.push_back(
        std::make_shared<Cube>(
            VGet(0.0f, 0.0f, 1000.0f),
            Config::CUBE_SIZE,
            GetColor(0, 255, 0)
        )
    );

    UpdateCamera();
}

//----------------------------------------
// カメラ更新
//----------------------------------------
void Game::UpdateCamera()
{
    VECTOR cameraPosition =
    {
        Config::CAMERA_X,
        cameraY,
        Config::CAMERA_Z
    };

    VECTOR targetPosition =
    {
        Config::TARGET_X,
        cameraY - Config::CAMERA_Y,
        Config::TARGET_Z
    };

    SetCameraPositionAndTarget_UpVecY(
        cameraPosition,
        targetPosition
    );
}

//----------------------------------------
// キー入力
//----------------------------------------
void Game::UpdateInput()
{
    // 操作対象を選択
    if (CheckHitKey(KEY_INPUT_1))
    {
        selectedIndex = 0;
    }

    if (CheckHitKey(KEY_INPUT_2))
    {
        selectedIndex = 1;
    }

    if (CheckHitKey(KEY_INPUT_3))
    {
        selectedIndex = 2;
    }

    // 選択中のCube
    std::shared_ptr<Cube> selectedCube =
        cubes[selectedIndex];

    // W：奥へ移動
    if (CheckHitKey(KEY_INPUT_W))
    {
        selectedCube->Move(
            0.0f, 0.0f, Config::MOVE_SPEED
        );
    }

    // S：手前へ移動
    if (CheckHitKey(KEY_INPUT_S))
    {
        selectedCube->Move(
            0.0f, 0.0f, -Config::MOVE_SPEED
        );
    }

    // A：左へ移動
    if (CheckHitKey(KEY_INPUT_A))
    {
        selectedCube->Move(
            -Config::MOVE_SPEED, 0.0f, 0.0f
        );
    }

    // D：右へ移動
    if (CheckHitKey(KEY_INPUT_D))
    {
        selectedCube->Move(
            Config::MOVE_SPEED, 0.0f, 0.0f
        );
    }

    // カメラの上下移動
    if (CheckHitKey(KEY_INPUT_UP))
    {
        cameraY += Config::MOVE_SPEED;
    }

    if (CheckHitKey(KEY_INPUT_DOWN))
    {
        cameraY -= Config::MOVE_SPEED;
    }

    // T：描画順を切り替える
    bool tKey = CheckHitKey(KEY_INPUT_T);

    if (tKey && !previousTKey)
    {
        reverseDrawOrder = !reverseDrawOrder;
    }

    previousTKey = tKey;

    // B：Zバッファを切り替える
    bool bKey = CheckHitKey(KEY_INPUT_B);

    if (bKey && !previousBKey)
    {
        useZBuffer = !useZBuffer;

        SetUseZBuffer3D(useZBuffer);
        SetWriteZBuffer3D(useZBuffer);
    }

    previousBKey = bKey;

    // R：初期状態に戻す
    bool rKey = CheckHitKey(KEY_INPUT_R);

    if (rKey && !previousRKey)
    {
        ResetObjects();
    }

    previousRKey = rKey;
}

//----------------------------------------
// リセット
//----------------------------------------
void Game::ResetObjects()
{
    for (auto& cube : cubes)
    {
        cube->Reset();
    }

    selectedIndex = 0;
    reverseDrawOrder = false;
    useZBuffer = true;

    SetUseZBuffer3D(TRUE);
    SetWriteZBuffer3D(TRUE);

    cameraY = Config::CAMERA_Y;
}

//----------------------------------------
// 更新
//----------------------------------------
void Game::Update()
{
    UpdateInput();
    UpdateCamera();
}

//----------------------------------------
// Cubeの描画
//----------------------------------------
void Game::DrawObjects()
{
    if (!reverseDrawOrder)
    {
        // 通常の描画順
        for (auto& cube : cubes)
        {
            cube->Draw();
        }
    }
    else
    {
        // 逆の描画順
        for (int i = static_cast<int>(cubes.size()) - 1; i >= 0; i--)
        {
            cubes[i]->Draw();
        }
    }
}


//----------------------------------------
// 描画
//----------------------------------------
void Game::Draw()
{
    DrawObjects();
}

//----------------------------------------
// ゲーム開始
//----------------------------------------
void Game::Run()
{
    ChangeWindowMode(TRUE);

    // 画面設定
    SetGraphMode(Config::SCREEN_WIDTH, Config::SCREEN_HEIGHT, 32);

    // DxLib初期化
    if (DxLib_Init() == -1) { return; }

    // 裏画面に描画
    SetDrawScreen(DX_SCREEN_BACK);

    Init();

    // ゲームループ
    while (ProcessMessage() == 0)
    {
        if (CheckHitKey(KEY_INPUT_ESCAPE))
        {
            break;
        }

        // 画面をクリア
        ClearDrawScreen();

        // 更新
        Update();

        // 描画
        Draw();

        // 画面更新
        ScreenFlip();
    }

    DxLib_End();
}