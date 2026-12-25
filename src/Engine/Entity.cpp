#include "Entity.h"

void Entity::Init()
{
	OnInit();
}

void Entity::Update(float dt)
{
	for (Component* component : m_components)
		component->Update(this);

	OnUpdate();
}

void Entity::Destroy()
{
	OnDestroy();
}

void Entity::AddComponentToList(IComponent<Entity>* component)
{
	m_components.push_back(component);
}
