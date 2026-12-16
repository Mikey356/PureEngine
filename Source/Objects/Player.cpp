#include "Player.h"

#include "Input/Input.h"
#include "Types/Constants.h"
#include "Backend/Backend.h"

#include <iostream>

void Player::Init(const glm::vec3& initialPosition, const glm::vec3& initialRotation)
{
	SetPosition(initialPosition);
	m_camera.SetRotation(initialRotation);
	
}

void Player::Update(float deltaTime)
{
	// Movement
	float velocity = m_movementSpeed * deltaTime;

	// Compute front vector to restrict player move at ground level (XZ plane)
	glm::vec3 front = glm::normalize(m_camera.GetCameraForward() * glm::vec3(1.0f, 0.0f, 1.0f)); 
	if(Input::KeyDown(PURE_KEY_W)) m_position += (front * velocity);
	if(Input::KeyDown(PURE_KEY_S)) m_position -= (front * velocity);
	if(Input::KeyDown(PURE_KEY_A)) m_position -= (m_camera.GetCameraRight() * velocity);
	if(Input::KeyDown(PURE_KEY_D)) m_position += (m_camera.GetCameraRight() * velocity);
	
	float m_mouseSensititvity = 0.002f;
	m_rotation.x += (float)Input::GetMouseYPosOffset() * m_mouseSensititvity;
	m_rotation.y += (float)-Input::GetMouseXPosOffset() * m_mouseSensititvity;

	// Restrict camera rotation in x direction
	m_rotation.x = glm::clamp(m_rotation.x, static_cast<float>(-PURE_HALF_PI), static_cast<float>(PURE_HALF_PI));
	//Camera
	m_camera.SetPosition(m_position);
	if (Backend::GetCursorMode() == CursorMode::CURSOR_SHOWN) {

		m_camera.SetRotation(glm::vec3(0.0f));
	}
	else {
		m_camera.SetRotation(m_rotation);
	}
	m_camera.Update();

}

void Player::SetPosition(const glm::vec3& position) {
	m_position = position;
}

void Player::SetPosition(const float x, const float y, const float z) {
	m_position = glm::vec3(x, y, z);
}

void Player::SetRotation(const float x, const float y, const float z) {
	m_rotation = glm::vec3(x, y, z);
}
void Player::SetRotation(const glm::vec3& rotation) {
	m_rotation = rotation;
}