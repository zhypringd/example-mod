#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;

class $modify(MyPlayerObject, PlayerObject) {
    void update(float dt) {
        PlayerObject::update(dt);

        if (m_isDead) return;

        bool disableOnBlocks =
            Mod::get()->getSettingValue<bool>("disable-block-spin");

        int64_t speedLevel =
            Mod::get()->getSettingValue<int64_t>("spin-speed");

        if (disableOnBlocks && m_isOnGround) {
            return;
        }

        float speed = 360.f * static_cast<float>(speedLevel);
        this->setRotation(this->getRotation() + dt * speed);
    }
};