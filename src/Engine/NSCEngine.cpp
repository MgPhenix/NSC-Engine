#include "NSCEngine.h"
#include <SDL3/SDL.h>
#include "Component.h"
#include "GPU.h"

void Engine::Init(const char* title, int width, int height)
{
	m_window.CreateWindow(title, width, height, SDL_WINDOW_RESIZABLE);
	m_render.InitRenderSystem(&m_window);
}

void Engine::Update()
{

	while (m_running)
	{
		// Event

		SDL_Event event;
		while (SDL_PollEvent(&event))
		{
			if (event.type == SDL_EVENT_QUIT)
				m_running = false;

			for (int i = 0; i < m_entity_manager.m_count; i++)
				m_entity_manager[i]->OnEvent(event);
		}

		// Update

		m_entity_manager.Update(m_deltaTime);

		Render();

		// Purge
		m_entity_manager.Purge();
	}

	Quit();
}

void Engine::Render()
{
	RenderFrame* renderer = NewFrame(&m_window);

	std::vector<Drawable> drawable_objects;
	for (Entity* e : m_entity_manager.m_list)
	{
		if (RenderComponent* render = e->GetComponent<RenderComponent>())
			drawable_objects.emplace_back(render->p_shape, e->m_position);
	}

	m_render.Draw(&m_window, renderer, drawable_objects);

	EndAndSubmit(renderer);
}

void Engine::Quit()
{
	m_entity_manager.Clear();
	m_render.Destroy();
	GPU::GetInstance().Destroy(m_window.GetWindow());
	m_window.Destroy();
}
