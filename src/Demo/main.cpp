#include <iostream>
#include "main.h"
#include "NSCEngine.h"


struct BaseComponent : public IComponent<Entity>
{
    void Update(Entity* owner) override {};
};

int main()
{
   // Entity e;
   // e.AddComponent<BaseComponent>();
   // 
   // BaseComponent* comp = e.GetComponent<BaseComponent>();

   //if (comp)
   //    comp->Update(&e);
   // else
   //     std::cout << "mama mia";

   // return 0;

    Engine engine;
    engine.Init("Test", 800, 800);

    Entity* e = engine.CreateEntity<Entity>();
    //e->AddComponent<RenderComponent>(new Rectangle(50, 50, UColor{ 255, 0, 0, 255 }));
    e->AddComponent<RenderComponent>(new Triangle(400, 400, UColor{ 255, 0, 255, 255 }));
    e->m_position = { 400, 400 };
    
    engine.Update();
}