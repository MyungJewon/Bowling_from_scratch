#include "systems/TransformSystem.h"
#include "ecs/Entity.hpp"
#include "scene/Transform.h"

void TransformSystem::update(Registry& reg, float) {
    // 렌더링 전에 모든 Transform의 월드 행렬을 최신 상태로 만든다.
    for (auto [tf] : reg.view<Transform>()) {
        tf.GetWorldMatrix(reg);
    }
}
