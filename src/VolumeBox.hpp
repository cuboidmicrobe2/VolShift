#pragma once

#include <Geode/Geode.hpp>

class VolumeBox : public cocos2d::CCNode
{
public:
    static VolumeBox *get();
    void show(float volume);

private:
    bool init() override;

    cocos2d::CCLabelBMFont *m_label = nullptr;
    Slider *m_slider = nullptr;
};