#pragma once
//#include <memory_resource>
#include <vector>
#include "math.h"
#include <rockit/core/actor.h>
#include <rockit/core/array.h>
#include <rockit/core/pointer.h>

struct Component {
    virtual void OnCreate() {};
    virtual void OnDestroy() {};
    virtual void OnUpdate() {};
    virtual void OnPhysicsUpdate() {};
    virtual void OnRender() {};
};

//struct Entity {
//    bool isActive = true;
//    bool isVisible = true;
//    Vec2 position;
//    std::vector<Component*> components;
//
//    template<typename T>
//    bool AddComponent() {
//        T* newComponent = new T();
//        components.push_back(newComponent);
//        newComponent->
//    }
//};
//
//template<typename T>
//struct Pool {
//    T* first = nullptr;
//    T* last = nullptr;
//    void Insert(T* element)
//    {
//        if(last) {
//            last->next = element;
//            element->previous = last;
//            element->next = nullptr;
//            last = element;
//        }
//        else {
//            first = last = element;
//            element->next = element->previous = nullptr;
//        }
//    }
//    void Remove(T* element);
//
//};
struct World {
    Rockit::MutableArray<Rockit::SharedPointer<Rockit::Actor>> actors;

    void NewActor() {
        auto actor = Rockit::MakeSharedPointer<Rockit::Actor>();
        actors.Add(actor);
        actor->Create();
    }

    void AddActor(Rockit::SharedPointer<Rockit::Actor> actor) {
        actors.Add(actor);
    }

    void UpdateActors(double deltaTime) {
        auto actorCount = actors.Count();
        for(auto i = 0; i < actorCount; i++) {
            auto actor = actors[i];
            actor->Update(deltaTime);
        }
    }
};