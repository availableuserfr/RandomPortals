#include <Geode/modify/GJBaseGameLayer.hpp>
#include "../utils/RPUtils.hpp"
#include <vector>
#include <utility>

using namespace geode::prelude;

class $modify(GJBaseGameLayer) {
    void update(float dt) {
        GJBaseGameLayer::update(dt);

        if (m_isEditor && !getSettingFast<"enable-in-editor", bool>())
            return;

        auto playLayer = PlayLayer::get();

        if (playLayer && getSettingFast<"easyMode", bool>() && playLayer->m_isPracticeMode) {
            playLayer->onQuit();
        }

        if (!m_objects)
            return;

        auto frames = CCSpriteFrameCache::sharedSpriteFrameCache();
        auto disableBlending = getSettingFast<"disableBlending", bool>();

        // CHANGED: instead of cycling through every vanilla texture (1-15)
        // on every portal, each portal now shows the texture matching its
        // OWN current (already randomized) type.

        // First pass: record where each real portal front is, and which
        // vanilla texture it should show, so back pieces (which don't
        // carry their own portal-type ID) can find their match by position.
        std::vector<std::pair<CCPoint, int>> fronts;
        fronts.reserve(8);

        for (auto* obj : m_objects->asExt<GameObject>()) {
            if (!obj)
                continue;

            int texIndex = RPUtils::textureIndexForPortalID(obj->m_objectID);
            if (texIndex != 0) {
                fronts.push_back({obj->getPosition(), texIndex});
            }
        }

        for (auto* obj : m_objects->asExt<GameObject>()) {
            if (!obj)
                continue;

            if (obj->getZOrder() == -89 ||
                obj->getZOrder() == -90) { // Yeah, the only way to get the back object for the
                                           // portal is only with Z order, sadly, yes
                for (auto& [pos, texIndex] : fronts) {
                    if (obj->getPosition().getDistanceSq(pos) < 1.f) {
                        RPUtils::updateBackSprite(obj, frames, texIndex);
                        break;
                    }
                }
            }

            int texIndex = RPUtils::textureIndexForPortalID(obj->m_objectID);
            if (texIndex != 0) {
                RPUtils::updateFrontSprite(obj, frames, texIndex);
                RPUtils::updatePortalParticle(obj, disableBlending);
            }
        }
    }
};
