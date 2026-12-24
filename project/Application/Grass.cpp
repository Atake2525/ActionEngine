#include "Grass.h"
#include "ParticlePresets.h"
#include "EngineContext.h"
#include "Player.h"
#include "Collision.h"

Grass::Grass() {
}

Grass::~Grass() {
    if (m_object && !m_isBreak) {
        m_appContext->world.collision.DeleteCollision(m_object.get());
    }
}

void Grass::Initialize(const Transform& transform) {
    m_appContext->world.particles.CreateSystem("GlassShards", ParticlePresets::GlassShards());
    m_appContext->engine.assets.audio.LoadMP3("Resources/sound/grass_break.mp3", "break", 0.7f);

    m_object = m_appContext->game.object3dFactory.Create();
    m_model = m_appContext->engine.assets.models.LoadModel("Resources/Model/obj/Grass", "Grass.obj");

    m_object->SetModel(m_model);

    m_appContext->world.collision.AddCollision(m_object.get());
    m_object->SetTransform(transform);
    m_object->SetColor({ 0.5f, 0.5f, 0.5f, 0.5f });
    m_object->SetEnvironmentCoefficient(1.0f);
    m_object->Update();
}

void Grass::Update() {
    if (m_isBreak) return;
    m_object->Update();
    if (m_player->GetPlayerStateId() != PlayerStateId::Slide) return;

    // 押し戻し後に面同士が接している場合も検出する。
    const AABB& bounds = m_object->GetAABB();
    if (!CollisionAABB(bounds, m_player->GetWallContactAABB())) return;

    m_isBreak = true;
    m_appContext->world.collision.DeleteCollision(m_object.get());
    m_appContext->engine.assets.audio.Play("break");

    ParticleSpawnParams spawn;
    spawn.position = Math::CenterAABB(bounds);
    spawn.halfExtent = AABB::GetSize(bounds) * 0.5f;
    spawn.baseVelocity = m_player->GetHorizontalVelocity() * 0.3f;
    spawn.count = 40;
    m_appContext->world.particles.Emit("GlassShards", spawn);
}

void Grass::Draw() {
    if (!m_isBreak)
    {
        m_object->Draw();
    }
}