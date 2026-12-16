#include "Game.h"

#include "Backend/Backend.h"
#include "Objects/GameObject.h"
#include "Debug/Debug.h"

#include <vector>

namespace Game
{
	std::vector<GameObject> g_gameObjects;
	Player g_player;
	float g_deltaTime = 0;
	float g_currentFrame = 0;
	float g_lastFrame = 0;

	void Init()
	{
		glm::vec3 position(0.0f, 0.0f, -1.0f);
		glm::vec3 rotation(0.0f, 0.0f, 0.0f);
		g_player.Init(position, rotation);

		GameObject& gameObject = g_gameObjects.emplace_back();
		gameObject.SetModelName("Mech");
		gameObject.SetPosition(glm::vec3(0.0f, 0.0f, 0.0f));

		GameObject& gameObject2 = g_gameObjects.emplace_back();
		gameObject2.SetModelName("Mech");
		gameObject2.SetPosition(glm::vec3(2.5f, 0.0f, 0.0f));
		gameObject2.SetScale(glm::vec3(1.5f));
	}

	void Update()
	{
		g_currentFrame = static_cast<float>(Backend::GetGlfwTime());
		g_deltaTime = g_currentFrame - g_lastFrame;
		g_lastFrame = g_currentFrame;

		g_player.Update(g_deltaTime);
		
		for (GameObject& gameObject : GetGameObjects()) {
			gameObject.Update(g_deltaTime);
		}
	}

	//// Idk if this has a purpose, if it does uncomment it
	//const float& GetDeltaTime()
	//{
	//	return g_deltaTime;
	//}

	Player& GetPlayer()	{
		return g_player;
	}

	std::vector<GameObject>& GetGameObjects() {
		return g_gameObjects;
	}
}