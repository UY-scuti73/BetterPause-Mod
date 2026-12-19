#pragma once

#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <string>

using namespace geode::prelude;

// Forward declarations
class MyPauseLayer;
class MyPlayLayer;

// MyPauseLayer declaration
class $modify(MyPauseLayer, PauseLayer) {
    public:
    void customSetup() override;

#if defined(GEODE_IS_WINDOWS) || defined(GEODE_IS_ANDROID)
    void onToggleUI(CCObject* sender);
#endif

    private:
    struct Params {
        GJFeatureState feature_state;
        int difficulty;
        int stars;
        bool is_platformer;
        std::string time;
        std::string timeLabel;
        int downloads;
        int likes;
        std::string creator;
        int creator_points;
        std::string id;
        std::string update;
        std::string orbs;
        std::string diamonds;
        bool hasOrbs;
        bool hasDiamonds;
        Params();
    };

    struct Config {
        bool difficultySet;
        bool timeSet;
        bool statsSet;
        bool creatorSet;
        bool idSet;
        bool rewardsSet;
        float x_offset;
        float y_offset;
        bool easterEggs;
        Config();
    };

    class assetManager {
        public:
        std::vector<CCNode*> children;
        void add_child(CCNode* child, PauseLayer* parent) {
            children.push_back(child);
            parent->addChild(child);
        }
        void remove_all(PauseLayer* parent) {
            for (auto child : children) {
                parent->removeChild(child);
            }
            children.clear();
        }
    };

    void setup(const Params& params, Config config);
    Params getParams(GJGameLevel* level, PlayLayer* playLayer);

    // Setup sections
    void better_setup();
    void setup_difficulty(GJFeatureState feature_state, int difficulty, int stars, bool is_platformer, int offsetY, int offsetX);
    void setup_time(std::string v_time, std::string v_timeLabel, int offsetY, int offsetX);
    void setup_stats(int intDownloads, int intLikes, int offsetY, int offsetX);
    void setup_creator(std::string creatorName, int intCreatorPoints, int offsetY, int offsetX);
    void setup_id(std::string stringID, std::string stringUpdate, int offsetY, int offsetX);
    void setup_rewards(bool hasOrbs, bool hasDiamonds, std::string orbs, std::string diamonds, int offsetY, int offsetX);
    void add(CCNode* child);

    // Helper functions
    int calculateXOffset(float offset);
    int calculateYOffset(float offset);
    cocos2d::CCPoint getPosition(int xmod, int ymod);
    std::string condence(int val);
    int getCreatorPoints(int id);

    // Reward helpers
    int getCurrentOrbs(int percentage, int max_orbs);
    int getCurrentDiamonds(int percentage, int max_diamonds);
    void getRewards(int stars, int& max_orbs, int& max_diamonds);
    bool hasDiamonds(GJGameLevel* level);

    // Exceptions
    void checkMainLevels(Params* params, GJGameLevel* level);
    void constructRobtopLevelParam(Params* params, std::string difficulty, int percentage, int max_orbs, std::string update);
    void constructRobtopPlatformerParam(Params* params, std::string difficulty, int percentage, int max_orbs, std::string update);
    int convertDifficulty(std::string difficulty);

    void checkEasterEggs(Params* params, GJGameLevel* level);

    public:
    struct Fields {
        assetManager cur_assetManager;
    };
};

// MyPlayLayer declaration
class $modify(MyPlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool dontCreateObjects);
};