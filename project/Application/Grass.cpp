#include "Grass.h"
#include "EngineContext.h"
#include "Player.h"
#include "Collision.h"

Grass::Grass() {
}

Grass::~Grass() {}

void Grass::Initialize() {
    m_appContext->engine.assets.audio.LoadMP3("Resources/sound/grass_break.mp3", "break", 0.7f);

    m_object = m_appContext->game.object3dFactory.Create();
    m_model = m_appContext->engine.assets.models.LoadModel("Resources/Model/obj/Grass", "Grass.obj");

    m_object->SetModel(m_model);

    m_appContext->world.collision.AddCollision(m_object.get());
    m_object->SetPosition({ 0.0f, 1.0f, 5.0f });
    m_object->SetColor({ 0.5f, 0.5f, 0.5f, 0.5f });
    m_object->SetEnvironmentCoefficient(1.0f);
    m_object->Update();
}

void Grass::Update() {
    if (CollisionAABB(m_object->GetAABB(), m_player->GetAABB()) && !m_isBreak &&
        /*スライディング中にしか割れないように*/ m_player->GetPlayerStateId() == PlayerStateId::Slide)
    {
        m_isBreak = true;
        m_appContext->engine.assets.audio.Play("break");
    }

    m_object->Update();
}

void Grass::Draw() {
    if (!m_isBreak)
    {
        m_object->Draw();
    }
}