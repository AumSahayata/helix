#pragma once

#include <Arduino.h>
#include <Adafruit_ST7789.h>

#include <App.h>
#include <Input.h>
#include <UI.h>
#include <BleRemote.h>

enum class RemoteState
{
    Waiting,
    Connected
};

class RemoteApp : public App
{
public:
    RemoteApp(
        Adafruit_ST7789 &display,
        UI &ui,
        BleRemote &remote);

    void begin() override;
    void draw() override;
    void update() override;
    bool handleInput(InputEvent event) override;

    void onEnter() override;
    void onExit() override;

    const ControlHint *getControlHints(size_t &count) const override;

private:
    // On-screen buttons of the connected layout.
    enum class Control : uint8_t
    {
        None,
        VolumeUp,
        VolumeDown,
        Previous,
        PlayPause,
        Next
    };

    struct Box
    {
        int16_t x;
        int16_t y;
        int16_t w;
        int16_t h;
    };

    Adafruit_ST7789 &tft;
    UI &ui;
    BleRemote &remote;

    RemoteState state_ = RemoteState::Waiting;
    bool wasConnected_ = false;
    bool startPending_ = false;

    // Waiting animation
    uint8_t animFrame_ = 0;
    uint32_t lastAnimAt_ = 0;

    // Button press feedback
    Control highlighted_ = Control::None;
    uint32_t highlightAt_ = 0;
    const char *lastAction_ = "";

    void changeState(RemoteState newState);

    void drawWaitingScreen();
    void drawWaitingAnimation();

    void drawConnectedScreen();
    void drawControl(Control control, bool highlighted);
    void drawLastAction();
    void drawFooter();

    void press(Control control, MediaKey key, const char *action);

    static Box boxFor(Control control);
    void drawTextInBox(const Box &box, const char *text, uint8_t size, uint16_t color);
};
