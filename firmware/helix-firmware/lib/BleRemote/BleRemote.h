#pragma once

class BleKeyboard;

enum class MediaKey
{
    PlayPause,
    NextTrack,
    PreviousTrack,
    VolumeUp,
    VolumeDown
};

class BleRemote
{
public:
    void begin();

    bool isStarted() const;
    bool isConnected() const;

    bool sendMediaKey(MediaKey key);

private:
    BleKeyboard *keyboard_ = nullptr;
    bool started_ = false;
};
