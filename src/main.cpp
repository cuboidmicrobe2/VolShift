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

        // Calculate volume change
        float current_volume = FMODAudioEngine::sharedEngine()->getBackgroundMusicVolume();
        float new_volume = std::clamp(current_volume + static_cast<float>(yoff * step / 100), 0.0f, 1.0f);

        // Set new volume
        FMODAudioEngine::sharedEngine()->setBackgroundMusicVolume(new_volume);

        // Visual representation
        VolumeBox::get()->show(new_volume);

        // Slider changes with the scrolling
        auto* node = CCScene::get()->getChildByIDRecursive("music-slider");
        if(auto* slider = typeinfo_cast<Slider*>(node)) {
            slider->setValue(new_volume);
            slider->updateBar();
        }
        
        // Log the change
        log::info("Volume: {}", FMODAudioEngine::sharedEngine()->getBackgroundMusicVolume());

        return ListenerResult::Stop; })
        .leak();
}
