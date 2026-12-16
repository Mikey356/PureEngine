#include "Backend/Backend.h"
#include "Renderer/Renderer.h"
#include "Debug/Debug.h"

#include "Input/Input.h"
#include "Game/Game.h"
#include "AssetManager/AssetManager.h"

#include <iostream>

void HotKeys();

int main()
{
	Backend::Init("Hog", 1280, 720);
	AssetManager::Init();
	Renderer::Init();
	Game::Init();
	while (!Backend::WindowShouldClose())
	{
		HotKeys();
		Backend::BeginFrame();
		Debug::BeginFrame();
		Game::Update();
		Backend::EndFrame();
		Renderer::RenderFrame();
		
	}

	Renderer::Cleanup();
	Backend::Cleanup();
	return 0; 
}

void HotKeys()
{
	if (Input::KeyPressed(PURE_KEY_ESCAPE)) Backend::ForceCloseWindow();
	
	if (Input::KeyPressed(PURE_KEY_X)) Renderer::ToggleWireFrame();

	if (Input::KeyPressed(PURE_KEY_H)) 
	{
		std::cout << "Hot load shaders\n";
		Renderer::HotLoadShaders();
	}

	if(Input::KeyPressed(PURE_KEY_F))	Backend::ToggleFullScreen();
	if (Input::KeyPressed(PURE_KEY_TAB)) Backend::ToggleCursor();
}