#pragma once
#include "RenderSystem.h"
#include "Window.h"
#include "Entity.h"
#include "Manager.h"

class Engine
{
private:

	RenderSystem m_render;
	Window		 m_window;

	bool m_running = true;

	float m_totalTime = 0.f;
	float m_deltaTime = 0.f;
	float m_fixedDT   = 0.f;

private:

	Manager<Entity> m_entity_manager;

public:

	void Init(const char* title, int width, int height);
	void Update();
	void Render();
	void Quit();

	template<typename E, typename... Args>
	E* CreateEntity(Args&&... args);

};


template<typename E, typename ...Args>
inline E* Engine::CreateEntity(Args && ...args)
{
	static_assert(std::is_base_of_v<Entity, E>, "E must be derived from entity");

	E* entity = m_entity_manager.Create(args...);

	static_cast<Entity*>(entity)->Init();

	return entity;
}