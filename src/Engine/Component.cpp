#include "Component.h"
#include "Shape.h"

RenderComponent::~RenderComponent()
{
	delete p_shape;
}
