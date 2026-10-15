#include <Geode/modify/LevelCell.hpp>

using namespace geode::prelude;

class $modify(LevelCell) {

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
        
        if (!nameLabel) {
            return;
        }
        
        auto checkmark = CCSprite::create("practice_checkmark.png"_spr);
        checkmark->setID("checkmark"_spr);

        m_mainLayer->addChild(checkmark);

        if (m_compactView) {
            checkmark->setScale(0.5f);

            auto pos = CCPoint{276, 25};

            if (auto completedCheckmark = m_mainLayer->getChildByID("completed-icon")) {
                completedCheckmark->setPositionX(completedCheckmark->getPositionX() - (completedCheckmark->getScaledContentWidth() / 2.f) - (checkmark->getScaledContentWidth() / 2.f) - 2.f);
            }

            if (auto percentLabel = m_mainLayer->getChildByID("percentage-label")) {
                percentLabel->setPositionX(percentLabel->getPositionX() - (percentLabel->getScaledContentWidth() / 2.f) - (checkmark->getScaledContentWidth() / 2.f) - 2.f);
            }

            checkmark->setPosition(pos);

            return;
        }

        checkmark->setScale(0.8f);
        checkmark->setAnchorPoint({0, 0.5f});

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