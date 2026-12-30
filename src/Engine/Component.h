#pragma once

#pragma region BaseComponent

template<typename T>
struct IComponent
{
	virtual void Update(T* owner) = 0;
};

#pragma endregion

//Maybe am gonna move it cause it's sucks (maybe a "EntityComponent.h" <- yeah that's actually way more smart)
#pragma region Components

class Entity;


class Shape;

struct RenderComponent : public IComponent<Entity>
{
	Shape* p_shape = nullptr;

	~RenderComponent();

	RenderComponent(Shape* shape) :
		p_shape(shape)
	{ };

	void Update(Entity* owner) override { /*Do nothing only render*/ };
};


#pragma endregion