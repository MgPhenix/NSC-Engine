#include "Entity.h"

Entity::~Entity()
{
	for (Component* component : m_components)
		delete component;
	m_components.clear();
}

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
