#pragma once

// calling getSettingValue inside update() is expensive, so we use this instead
template <geode::utils::string::ConstexprString S, typename T>
T const& getSettingFast() {
    static T value = (
        geode::listenForSettingChanges<T>(S.data(), [](T val) {
            value = std::move(val);
        }),
        geode::getMod()->getSettingValue<T>(S.data())
    );
    return value;
}

class RPUtils {
  public:
    static bool isPortalObject(int objectID);
    static bool isBackObject(cocos2d::CCSize size);

    // NEW: returns the real vanilla portal texture ID for a given portal
    // object ID (12/13/47/111/660/745/1331/1933), or 0 if it isn't a
    // portal. This is the same texture ID used in PlayLayer::resetLevel's
    // portalTypes table, so a portal's CURRENT (already randomized)
    // m_objectID always maps to its correct real appearance.
    static int textureIndexForPortalID(int objectID);

    static void updatePortalParticle(GameObject* object, bool disableBlending);
    static void updateBackSprite(GameObject* object, cocos2d::CCSpriteFrameCache* frames, int texIndex);
    static void updateFrontSprite(GameObject* object, cocos2d::CCSpriteFrameCache* frames, int texIndex);
};
