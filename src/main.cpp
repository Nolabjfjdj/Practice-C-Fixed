#include <Geode/modify/LevelCell.hpp>

using namespace geode::prelude;

class $modify(LevelCell) {

    static void onModify(auto& self) {
        (void)self.setHookPriority("LevelCell::loadFromLevel", -4000);
    }

    void loadFromLevel(GJGameLevel* p0)  {
        LevelCell::loadFromLevel(p0);

        if (!p0 || !m_mainLayer) {
            return;
        }

        auto glm = GameLevelManager::get();
        auto level = p0;

        if (p0->m_dailyID.value() > 0) {
            level = glm->getSavedDailyLevel(p0->m_levelID.value());
        } else if (p0->m_gauntletLevel) {
            level = glm->getSavedGauntletLevel(p0->m_levelID.value());
        } else {
            level = glm->getSavedLevel(p0->m_levelID.value());
        }

        if (!level) {
            level = p0;
        }

        if (level->m_practicePercent < 100) {
            return;
        }
        
        auto nameLabel = m_mainLayer->getChildByID("level-name");
        auto likesLabel = m_mainLayer->getChildByID("likes-label");
        auto orbsLabel = m_mainLayer->getChildByID("orbs-label");
        
        if (!nameLabel || !likesLabel) {
            return;
        }
        
        auto checkmark = CCSprite::create("practice_checkmark.png"_spr);
        checkmark->setAnchorPoint({0, 0.5f});
        checkmark->setID("checkmark"_spr);

        m_mainLayer->addChild(checkmark);

        if (m_compactView) {
            auto lbl = orbsLabel ? orbsLabel : likesLabel;
            checkmark->setScale(0.5f);

            auto pos = lbl->getPosition() + CCPoint{lbl->getScaledContentWidth() + 10.f, 1.f};

            if (auto completedCheckmark = m_mainLayer->getChildByID("completed-icon")) {
                pos.x += completedCheckmark->getScaledContentWidth() + 5.f;
            }

            if (auto percentLabel = m_mainLayer->getChildByID("percentage-label")) {
                pos.x += percentLabel->getScaledContentWidth() + 10.f;
            }
            
            checkmark->setPosition(pos);
            
            return;
        }

        checkmark->setScale(0.8f);

        auto pos = nameLabel->getPosition() + CCPoint{nameLabel->getScaledContentWidth() + 10.f, -1};

        if (auto completedCheckmark = m_mainLayer->getChildByID("completed-icon")) {
            pos.x += completedCheckmark->getScaledContentWidth() + 5.f;
        }

        if (auto percentLabel = m_mainLayer->getChildByID("percentage-label")) {
            pos.x += percentLabel->getScaledContentWidth() + 5.f;
        }

        checkmark->setPosition(pos);
    }
    
};