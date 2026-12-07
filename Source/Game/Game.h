#pragma once
#include "Objects/GameObject.h"
#include "Objects/Player.h"

#include <vector>

namespace Game
{
	void Init();
	void Update();

	Player& GetPlayer();
	/*const float GetDeltaTime();*/

	std::vector<GameObject>& GetGameObjects();
}