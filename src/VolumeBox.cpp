#include "VolumeBox.hpp"

#include <Geode/ui/OverlayManager.hpp>

#include <cmath>

using namespace geode::prelude;

constexpr GLubyte bg_opacity = 150;

bool VolumeBox::init()
{
    if (!CCNodeRGBA::init())
        return false;
    m_bg = CCScale9Sprite::create("square02b_small.png");
    m_bg->setContentSize({180.0f, 66.0f});
    m_bg->setColor({0, 0, 0});
    m_bg->setOpacity(bg_opacity);
    this->addChild(m_bg);

    m_music_slider = addRow("Music", 12.0f);
    m_sfx_slider = addRow("SFX", -12.0f);

    m_music_percent = addPercent(m_music_slider);
    m_sfx_percent = addPercent(m_sfx_slider);

    auto win_size = CCDirector::get()->getWinSize();
    constexpr float margin = 10.0f;

    this->setPosition({win_size.width - m_bg->getContentWidth() / 2 - margin,
                       m_bg->getContentHeight() / 2 + margin});

    this->setID("volume-box"_spr);

    return true;
}

Slider *VolumeBox::addRow(char const *name, float y)
{
    constexpr float stretch = 1.25f; // slider length
    auto *slider = Slider::create(nullptr, nullptr, 0.4f);
    slider->setPosition({22.0f, y});
    slider->setAnchorPoint({0.0f, 0.0f});
    slider->setScaleX(slider->getScaleX() * stretch);
    slider->m_touchLogic->setTouchEnabled(false);
    this->addChild(slider);

    auto *thumb = slider->getThumb();
    thumb->setScaleX(thumb->getScaleX() / stretch);
    thumb->setMaxOffset(200.0f * stretch);

    auto *label = CCLabelBMFont::create(name, "bigFont.fnt");
    label->setScale(0.35f);
    label->setAnchorPoint({0.0f, 0.5f});
    label->setPosition({-80.0f, y});
    this->addChild(label);

    m_fade_parts.push_back(label);
    m_fade_parts.push_back(slider->m_groove);
    m_fade_parts.push_back(slider->m_sliderBar);
    if (auto *knob = typeinfo_cast<CCSprite *>(thumb->getNormalImage()))
        m_fade_parts.push_back(knob);

    return slider;
}

cocos2d::CCLabelBMFont *VolumeBox::addPercent(Slider *slider)
{
    auto *label = CCLabelBMFont::create("0", "bigFont.fnt");
    label->setScale(0.25f);
    label->setPosition({slider->getPositionX(), slider->getPositionY() + 12.0f});
    label->setOpacity(0);
    this->addChild(label);
    return label;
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

void VolumeBox::show(bool is_sfx)
{
    auto *audio = FMODAudioEngine::sharedEngine();
    const float music = audio->getBackgroundMusicVolume();
    const float sfx = audio->getEffectsVolume();

    m_music_slider->setValue(music);
    m_music_slider->updateBar();
    m_sfx_slider->setValue(sfx);
    m_sfx_slider->updateBar();

    auto *label = is_sfx ? m_sfx_percent : m_music_percent;
    const int percent = static_cast<int>(std::round((is_sfx ? sfx : music) * 100.0f));
    label->setString(fmt::format("{}", percent).c_str());

    label->stopAllActions();
    label->setOpacity(255);
    label->runAction(CCSequence::create(
        CCDelayTime::create(0.3f),
        CCFadeOut::create(0.7f),
        nullptr));

    this->setVisible(true);
    this->stopAllActions();
    this->setOpacity(255);
    this->runAction(CCSequence::create(
        CCDelayTime::create(0.3f),
        CCFadeOut::create(0.7f),
        CCHide::create(),
        nullptr));
}

void VolumeBox::setOpacity(GLubyte opacity)
{
    CCNodeRGBA::setOpacity(opacity);
    m_bg->setOpacity(static_cast<GLubyte>(opacity * bg_opacity / 255));
    for (auto *part : m_fade_parts)
        part->setOpacity(opacity);
}
