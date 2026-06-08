#pragma once

#include "app/Application.h"
#include "ecs/Entity.hpp"
#include "ecs/World.hpp"
#include "renderer/Renderer.h"
#include "resource/MeshGenerator.h"
#include "scene/CameraController.h"
#include "scene/Scene.h"
#include "systems/CameraSystem.h"
#include "systems/RenderSystem.h"
#include "systems/ScriptSystem.h"
#include "systems/TransformSystem.h"

class BowlingApp : public Application {
public:
    BowlingApp(int width, int height, const char* title);

protected:
    void OnInit() override;
    void OnUpdate(float dt) override;
    void OnFixedUpdate() override;
    void OnRender() override;

private:
    Renderer m_renderer;
    Scene m_scene;
    World m_world;
    CameraController m_cameraController;
    Entity m_cameraEntity = NULL_ENTITY;
    Entity m_ballEntity = NULL_ENTITY;
    Entity m_laneEntity = NULL_ENTITY;
    Entity m_wallLEntity = NULL_ENTITY;
    Entity m_wallREntity = NULL_ENTITY;
    Mesh m_ballMesh;
    Mesh m_laneMesh;
    Mesh m_pinMesh;
    Entity m_pinEntities[10] = {};
};
