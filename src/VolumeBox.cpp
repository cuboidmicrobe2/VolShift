#include "VolumeBox.hpp"
#include <Geode/ui/OverlayManager.hpp>
#include <cmath>

using namespace geode::prelude;

bool VolumeBox::init()
{
    if (!CCNode::init())
        return false;
    auto *bg = CCScale9Sprite::create("square02b_small.png");
    bg->setContentSize({110.0f, 45.0f});
    bg->setColor({0, 0, 0});
    bg->setOpacity(150);
    this->addChild(bg);

    m_label = CCLabelBMFont::create("0", "bigFont.fnt");
    m_label->setScale(0.6f);
    m_label->setPosition(0.0f, 9.0f);
    this->addChild(m_label);

    m_slider = Slider::create(nullptr, nullptr, 0.4f);
    m_slider->setPosition({0.0f, -11.0f});
    m_slider->m_touchLogic->setTouchEnabled(false);
    this->addChild(m_slider);

    auto win_size = CCDirector::get()->getWinSize();
    constexpr float margin = 10.0f;

    this->setPosition({win_size.width - bg->getContentWidth() / 2 - margin,
                       bg->getContentHeight() / 2 + margin});

    return true;
}

VolumeBox *VolumeBox::get()
{
    static VolumeBox *instance = nullptr;
    if (!instance)
    {
        instance = new VolumeBox();
        instance->init();
        instance->autorelease();
        OverlayManager::get()->addChild(instance);
    }

    return instance;
}

void VolumeBox::show(char const *name, float volume)
{
    int percent = static_cast<int>(std::round(volume * 100.0f));
    m_label->setString(fmt::format("{}: {}", name, percent).c_str());

    m_slider->setValue(volume);
    m_slider->updateBar();

    this->setVisible(true);
    this->stopAllActions();
    this->runAction(CCSequence::create(
        CCDelayTime::create(1.0f),
        CCHide::create(),
        nullptr));
}