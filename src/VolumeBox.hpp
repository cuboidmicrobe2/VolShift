#pragma once

#include <Geode/Geode.hpp>

#include <vector>

class VolumeBox : public cocos2d::CCNodeRGBA
{
public:
    static VolumeBox *get();
    void show(bool is_sfx);

    void setOpacity(GLubyte opacity) override;

private:
    bool init() override;
    Slider *addRow(char const *name, float y);
    cocos2d::CCLabelBMFont *addPercent(Slider *slider);

    cocos2d::CCLabelBMFont *m_music_percent = nullptr;
    cocos2d::CCLabelBMFont *m_sfx_percent = nullptr;
    Slider *m_music_slider = nullptr;
    Slider *m_sfx_slider = nullptr;

    cocos2d::extension::CCScale9Sprite *m_bg = nullptr;
    std::vector<cocos2d::CCRGBAProtocol *> m_fade_parts;
};
