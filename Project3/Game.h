#pragma once
#include<memory>
#include<vector>
#include"Cube.h"
class Game
{
private:
	std::vector<std::shared_ptr<Cube>>cubes;

	int selectedIndex;

	bool reveseDrawOrder;

	bool previousTKey;

	bool previousRKey;

	float cameraY;

	void Init();

	void Update();

	void Draw();

	void UpdateInput();

	void UpdateCamera();

	void DrawObjects();

	void DrawUI();

	void ResetObjects();

public:
	Game();

	void Run();


};

