#include "BleRemote.h"
#include <BleKeyboard.h>

namespace
{
    constexpr const char *kDeviceName = "Helix";
    constexpr const char *kManufacturer = "Helix";
    constexpr uint8_t kBatteryLevel = 100;
}

void BleRemote::begin()
{
    if (started_)
    {
        return;
    }

    keyboard_ = new BleKeyboard(kDeviceName, kManufacturer, kBatteryLevel);
    keyboard_->begin();

    started_ = true;
}

bool BleRemote::isStarted() const
{
    return started_;
}

bool BleRemote::isConnected() const
{
    return started_ && keyboard_->isConnected();
}

bool BleRemote::sendMediaKey(MediaKey key)
{
    if (!isConnected())
    {
        return false;
    }

    switch (key)
    {
    case MediaKey::PlayPause:
        keyboard_->write(KEY_MEDIA_PLAY_PAUSE);
        break;

    case MediaKey::NextTrack:
        keyboard_->write(KEY_MEDIA_NEXT_TRACK);
        break;

    case MediaKey::PreviousTrack:
        keyboard_->write(KEY_MEDIA_PREVIOUS_TRACK);
        break;

    case MediaKey::VolumeUp:
        keyboard_->write(KEY_MEDIA_VOLUME_UP);
        break;

    case MediaKey::VolumeDown:
        keyboard_->write(KEY_MEDIA_VOLUME_DOWN);
        break;

    default:
        return false;
    }

    return true;
}
