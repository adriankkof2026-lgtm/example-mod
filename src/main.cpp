#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(AutoDodgeLayer, PlayLayer) {
    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);

        if (!m_player1 || m_player1->m_isDead) return;

        auto playerPos = m_player1->getPosition();

        for (auto obj : CCArrayExt<GameObject*>(m_objects)) {
            if (obj->m_objectType == GameObjectType::Hazard) {
                auto objPos = obj->getPosition();
                float distX = objPos.x - playerPos.x;
                float distY = std::abs(objPos.y - playerPos.y);

                if (distX > 0 && distX < 65.0f && distY < 30.0f) {
                    m_player1->pushButton(PlayerButton::Jump);
                    m_player1->releaseButton(PlayerButton::Jump);
                    break;
                }
            }
        }
    }
};
