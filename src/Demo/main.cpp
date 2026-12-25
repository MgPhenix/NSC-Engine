#include <iostream>
#include "main.h"
#include "Entity.h"


struct BaseComponent : public IComponent<Entity>
{
    void Update(Entity* owner) override {};
};

int main()
{
    Entity e;
    e.AddComponent<BaseComponent>();
    
    BaseComponent* comp = e.GetComponent<BaseComponent>();

   if (comp)
       comp->Update(&e);
    else
        std::cout << "mama mia";

    return 0;
}