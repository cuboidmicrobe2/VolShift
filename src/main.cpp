#include "VolumeBox.hpp"

#include <Geode/Geode.hpp>
#include <Geode/utils/Keyboard.hpp>

#include <algorithm>

using namespace geode::prelude;

$on_mod(Loaded)
{
    ScrollWheelEvent().listen([](double xoff, double yoff)
                              {
        if (!CCKeyboardDispatcher::get()->getAltKeyPressed()) return ListenerResult::Propagate;

        // Calculate volume step
        auto* keyboard = CCKeyboardDispatcher::get();
        const int64_t step = keyboard->getShiftKeyPressed()
            ? 1
            : Mod::get()->getSettingValue<int64_t>("volume-step");

        // Ctrl switches from music to sfx
        auto* audio = FMODAudioEngine::sharedEngine();
        const bool is_sfx = keyboard->getControlKeyPressed();

        // Calculate volume change
        const float current_volume = is_sfx ? audio->m_sfxVolume : audio->getBackgroundMusicVolume();
        const float new_volume = std::clamp(current_volume + static_cast<float>(yoff * step / 100), 0.0f, 1.0f);

        // Set new volume
        if (is_sfx) audio->setEffectsVolume(new_volume);
        else audio->setBackgroundMusicVolume(new_volume);

        // Visual representation
        VolumeBox::get()->show(is_sfx ? "SFX" : "Music", new_volume);

        // Slider changes with the scrolling
        auto* node = CCScene::get()->getChildByIDRecursive(is_sfx ? "sfx-slider" : "music-slider");
        if(auto* slider = typeinfo_cast<Slider*>(node)) {
            slider->setValue(new_volume);
            slider->updateBar();
        }

        return ListenerResult::Stop; })
        .leak();
}
