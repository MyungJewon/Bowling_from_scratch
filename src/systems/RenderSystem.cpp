#include "systems/RenderSystem.h"

RenderSystem::RenderSystem(Renderer& renderer, Scene& scene, IWindow& window)
    : m_renderer(renderer)
    , m_scene(scene)
    , m_window(window) {
}

void RenderSystem::update(Registry& reg, float) {
    // 시스템이 갱신한 Registry를 그대로 렌더링한다.
    m_renderer.Render(reg, m_scene.GetActiveCamera(), m_scene.GetActiveLight(), m_window);
}
