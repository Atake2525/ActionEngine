#pragma once

#include "Object3d.h"
#include <memory>

struct AppContext;
class Player;

class Grass
{
public:
    Grass();
    ~Grass();

    void SetContext(AppContext& context) { m_appContext = &context; }
    void SetPlayer(Player& player) { m_player = &player; }

    void Initialize(const Transform& transform);
    void Update();
    void Draw();

private:
    AppContext* m_appContext = nullptr;
    Player* m_player = nullptr;
    std::unique_ptr<Object3d> m_object = nullptr;
    Model* m_model = nullptr;
    bool m_isBreak = false;
};

