#include "app/BowlingApp.h"

#include "app/BallScript.h"
#include "physics/Collider.h"
#include "physics/RigidBody.h"
#include "renderer/MeshRenderer.h"
#include "scene/Transform.h"
#include "script/ScriptComponent.h"
#include "systems/CollisionSystem.h"
#include "systems/InputSystem.h"
#include "systems/PhysicsSystem.h"

BowlingApp::BowlingApp(int width, int height, const char* title)
    : Application(width, height, title)
    , m_renderer(width, height)
    , m_world(m_scene.GetRegistry()) {
}

void BowlingApp::OnInit() {
    m_cameraEntity = m_scene.CreateEntity();
    Camera camera;
    camera.eye = { 0.0f, 4.0f, 12.0f };
    camera.target = { 0.0f, 0.0f, -2.0f };
    camera.aspect = GetWindow().Width() / static_cast<float>(GetWindow().Height());
    m_scene.GetRegistry().add<Camera>(m_cameraEntity, camera);
    m_scene.SetActiveCamera(m_cameraEntity);

    Entity lightEntity = m_scene.CreateEntity();
    Light light;
    light.position = { 3.0f, 6.0f, 10.0f };
    light.color = { 1.0f, 1.0f, 1.0f };
    light.ambient = 0.18f;
    light.diffuse = 0.78f;
    light.specular = 0.45f;
    light.shininess = 32.0f;
    m_scene.GetRegistry().add<Light>(lightEntity, light);
    m_scene.SetActiveLight(lightEntity);

    m_laneMesh = MeshGenerator::CreateGrid(10, 80, 1.0f);
    m_laneEntity = m_scene.CreateEntity();
    MeshRenderer laneRenderer;
    laneRenderer.mesh = &m_laneMesh;
    laneRenderer.material.tint = { 0.6f, 0.5f, 0.4f };
    laneRenderer.material.albedo = nullptr;
    laneRenderer.material.normalMap = nullptr;
    laneRenderer.material.shininess = light.shininess;
    Transform laneTransform;
    laneTransform.localPos = { 0.0f, 0.0f, -4.0f };
    m_scene.GetRegistry().add<Transform>(m_laneEntity, laneTransform);
    m_scene.GetRegistry().add<MeshRenderer>(m_laneEntity, laneRenderer);
    Collider laneCollider;
    laneCollider.shape = ColliderShape::AABB;
    laneCollider.halfExtents = { 5.0f, 0.1f, 40.0f };
    m_scene.GetRegistry().add<Collider>(m_laneEntity, laneCollider);

    m_wallLEntity = m_scene.CreateEntity();
    Transform wallLTransform;
    wallLTransform.localPos = { -1.05f, 0.3f, -4.0f };
    m_scene.GetRegistry().add<Transform>(m_wallLEntity, wallLTransform);
    Collider wallLCollider;
    wallLCollider.shape = ColliderShape::AABB;
    wallLCollider.halfExtents = { 0.05f, 0.5f, 40.0f };
    m_scene.GetRegistry().add<Collider>(m_wallLEntity, wallLCollider);

    m_wallREntity = m_scene.CreateEntity();
    Transform wallRTransform;
    wallRTransform.localPos = { 1.05f, 0.3f, -4.0f };
    m_scene.GetRegistry().add<Transform>(m_wallREntity, wallRTransform);
    Collider wallRCollider;
    wallRCollider.shape = ColliderShape::AABB;
    wallRCollider.halfExtents = { 0.05f, 0.5f, 40.0f };
    m_scene.GetRegistry().add<Collider>(m_wallREntity, wallRCollider);

    m_ballMesh = MeshGenerator::CreateSphere(16, 16, 1.0f);
    m_ballEntity = m_scene.CreateEntity();
    MeshRenderer ballRenderer;
    ballRenderer.mesh = &m_ballMesh;
    ballRenderer.material.tint = { 0.1f, 0.1f, 0.8f };
    ballRenderer.material.albedo = nullptr;
    ballRenderer.material.normalMap = nullptr;
    ballRenderer.material.shininess = light.shininess;
    Transform ballTransform;
    ballTransform.localPos = { 0.0f, 1.0f, 5.0f };
    m_scene.GetRegistry().add<Transform>(m_ballEntity, ballTransform);
    m_scene.GetRegistry().add<MeshRenderer>(m_ballEntity, ballRenderer);
    Collider ballCollider;
    ballCollider.shape = ColliderShape::Sphere;
    ballCollider.radius = 1.0f;
    ballCollider.restitution = 0.05f;
    ballCollider.friction = 0.6f;
    m_scene.GetRegistry().add<Collider>(m_ballEntity, ballCollider);
    RigidBody ballBody;
    ballBody.mass = 4.0f;
    ballBody.drag = 0.02f;
    ballBody.useGravity = true;
    m_scene.GetRegistry().add<RigidBody>(m_ballEntity, ballBody);
    ScriptComponent ballScript;
    ballScript.script = std::make_shared<BallScript>(Vec3{0.0f, 1.0f, 5.0f});
    m_scene.GetRegistry().add<ScriptComponent>(m_ballEntity, ballScript);

    // 핀 배치 — X 간격 3.0, Z 간격 5.0, 앞줄이 Z=-18
    // 1
    // 2 3
    // 4 5 6
    // 7 8 9 10
    const Vec3 pinPositions[10] = {
        { 0.0f,  1.1f, -18.0f },
        {-1.5f,  1.1f, -23.0f }, { 1.5f,  1.1f, -23.0f },
        {-3.0f,  1.1f, -28.0f }, { 0.0f,  1.1f, -28.0f }, { 3.0f,  1.1f, -28.0f },
        {-4.5f,  1.1f, -33.0f }, {-1.5f,  1.1f, -33.0f }, { 1.5f,  1.1f, -33.0f }, { 4.5f,  1.1f, -33.0f },
    };

    m_pinMesh = MeshGenerator::CreateSphere(8, 8, 0.5f);

    for (int i = 0; i < 10; ++i) {
        m_pinEntities[i] = m_scene.CreateEntity();

        Transform pinTransform;
        pinTransform.localPos = pinPositions[i];
        m_scene.GetRegistry().add<Transform>(m_pinEntities[i], pinTransform);

        MeshRenderer pinRenderer;
        pinRenderer.mesh = &m_pinMesh;
        pinRenderer.material.tint = { 1.0f, 1.0f, 1.0f };
        pinRenderer.material.albedo = nullptr;
        pinRenderer.material.normalMap = nullptr;
        pinRenderer.material.shininess = light.shininess;
        m_scene.GetRegistry().add<MeshRenderer>(m_pinEntities[i], pinRenderer);

        Collider pinCollider;
        pinCollider.shape = ColliderShape::AABB;
        pinCollider.halfExtents = { 0.5f, 1.0f, 0.5f };
        m_scene.GetRegistry().add<Collider>(m_pinEntities[i], pinCollider);

        RigidBody pinBody;
        pinBody.mass = 0.7f;
        pinBody.useGravity = true;
        m_scene.GetRegistry().add<RigidBody>(m_pinEntities[i], pinBody);
    }

    m_world.add_system<InputSystem>();
    m_world.add_system<ScriptSystem>();
    m_world.add_system<TransformSystem>();
    m_world.add_system<CameraSystem>(m_cameraController, m_cameraEntity);
    m_world.add_system<RenderSystem>(m_renderer, m_scene, GetWindow());
    m_world.add_fixed_system<PhysicsSystem>();
    m_world.add_fixed_system<CollisionSystem>();
}

void BowlingApp::OnUpdate(float dt) {
    m_world.update(dt);
}

void BowlingApp::OnFixedUpdate() {
    m_world.fixed_update(1.0f / 60.0f);
}

void BowlingApp::OnRender() {
}
