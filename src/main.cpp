
#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;

class $modify(MyPlayerObject, PlayerObject) {
    struct Fields {
        float m_spinAngle = 0.f;
    };

    void update(float dt) {
        PlayerObject::update(dt);

        if (m_isDead) return;

        bool spinEnabled = Mod::get()->getSettingValue<bool>("enable-spin");
        if (!spinEnabled) return;

        bool disableOnBlocks = Mod::get()->getSettingValue<bool>("disable-block-spin");
        if (disableOnBlocks && m_isOnGround) return;

        int64_t speedLevel = Mod::get()->getSettingValue<int64_t>("spin-speed");
        float speed = 360.f * static_cast<float>(speedLevel);

        auto fields = m_fields.self();
        fields->m_spinAngle += dt * speed;
        if (fields->m_spinAngle > 360.f) {
            fields->m_spinAngle -= 360.f;
        }

        // Force-set every frame so it overrides the engine's own rotation logic
        this->setRotation(fields->m_spinAngle);
    }
};