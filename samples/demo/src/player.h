#pragma once
#include <rockit/core/function.h>
#include <rockit/core/array.h>

class Component {
private:
public:
    using OnCreateMethod = Rockit::TFunction<void()>;
    using OnDestroyMethod = Rockit::TFunction<void()>;
    using OnStartMethod = Rockit::TFunction<void()>;
    using OnStopMethod = Rockit::TFunction<void()>;
    using OnUpdateMethod = Rockit::TFunction<void(double)>;

    OnCreateMethod onCreate;
    OnDestroyMethod onDestroy;
    OnStartMethod onStart;
    OnStopMethod onStop;
    OnUpdateMethod onUpdate;

    virtual void OnCreate() { if(onCreate) onCreate(); };
    virtual void OnDestroy() { if(onDestroy) onDestroy(); };
    virtual void OnStart() { if(onStart) onStart(); };
    virtual void OnStop() { if(onStop) onStop(); };
    virtual void OnTick(double deltaTime) { if(onUpdate) onUpdate(deltaTime); };
};

class Entity {
public:
    Rockit::MutableArray<Component*> components;

    template<typename Type>
    Type& GetComponent()
    {
        auto typeId = Type::TypeId;
        for(int index = 0; index < components.Count(); index++)
        {
            auto c = components[index];
            if(c.)
        }
    }
};

class Player : Entity{
    void Update(double deltaTime);

};
