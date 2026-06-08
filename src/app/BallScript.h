#pragma once

#include "ecs/Registry.hpp"
#include "input/InputCodes.h"
#include "input/InputManager.h"
#include "physics/RigidBody.h"
#include "scene/Transform.h"
#include "script/IScript.h"

class BallScript : public IScript {
public:
    Vec3 spawnPos;

    explicit BallScript(Vec3 spawn) : spawnPos(spawn) {}

    void OnUpdate(Entity self, Registry& reg, float dt) override {
        auto& input = InputManager::Get();
        auto& rb = reg.get<RigidBody>(self);
        auto& t  = reg.get<Transform>(self);

        if (!m_fired && input.JustPressed(KeyCode::Space)) {
            rb.velocity = {0.0f, 0.0f, -16.0f};
            m_fired = true;
        }

        if (input.JustPressed(KeyCode::R)) {
            t.SetLocalPos(spawnPos, reg);
            rb.velocity        = {0, 0, 0};
            rb.angularVelocity = {0, 0, 0};
            m_fired = false;
        }
    }

private:
    bool m_fired = false;
};
