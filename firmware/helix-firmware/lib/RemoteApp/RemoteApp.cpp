#include "RemoteApp.h"

namespace
{
    constexpr ControlHint kRemoteHints[] =
        {
            {"SELECT", "Press", "Play / Pause"},
            {"UP", "Press", "Next track"},
            {"UP", "Hold", "Volume up"},
            {"DOWN", "Press", "Previous track"},
            {"DOWN", "Hold", "Volume down"},
            {"BACK", "Press", "Return"},
    };

    constexpr size_t kRemoteHintCount =
        sizeof(kRemoteHints) / sizeof(kRemoteHints[0]);

    // Timing
    constexpr uint32_t kAnimIntervalMs = 400;
    constexpr uint32_t kHighlightMs = 150;

    // Shared layout
    constexpr int16_t kScreenCenterX = 120;
    constexpr int16_t kCornerRadius = 5;
    constexpr int16_t kFooterY = 302;

    // Waiting screen
    constexpr int16_t kRingY = 115;
    constexpr int16_t kRingRadius = 28;
    constexpr int16_t kStatusTextY = 180;
    constexpr int16_t kPairTextY = 205;
    constexpr int16_t kDotsY = 250;
    constexpr int16_t kDotSpacing = 16;
    constexpr int16_t kDotRadius = 4;
    constexpr uint8_t kDotCount = 3;

    // Connected screen
    constexpr int16_t kConnectedY = 70;
    constexpr int16_t kVolumeWidth = 90;
    constexpr int16_t kVolumeHeight = 34;
    constexpr int16_t kVolumeUpY = 98;
    constexpr int16_t kTransportY = 146;
    constexpr int16_t kTransportSize = 60;
    constexpr int16_t kTransportGap = 15;
    constexpr int16_t kVolumeDownY = 220;
    constexpr int16_t kActionY = 276;
    constexpr int16_t kActionHeight = 14;
}

RemoteApp::RemoteApp(
    Adafruit_ST7789 &display,
    UI &uiManager,
    BleRemote &bleRemote)
    : tft(display),
        ui(uiManager),
        remote(bleRemote)
{
}

void RemoteApp::begin()
{
    // Nothing to do at boot: BLE is started lazily in update().
}

void RemoteApp::onEnter()
{
    // Draw the screen first, start BLE on the next update() so the UI never freezes.
    startPending_ = !remote.isStarted();

    wasConnected_ = remote.isConnected();
    state_ = wasConnected_ ? RemoteState::Connected : RemoteState::Waiting;

    highlighted_ = Control::None;
    lastAction_ = "";
}

void RemoteApp::onExit()
{
    // BLE stays running so the device remains paired while using other apps.
    highlighted_ = Control::None;
}

void RemoteApp::draw()
{
    if (state_ == RemoteState::Connected)
    {
        drawConnectedScreen();
    }
    else
    {
        drawWaitingScreen();
    }
}

void RemoteApp::update()
{
    const uint32_t now = millis();

    if (startPending_)
    {
        startPending_ = false;

        const uint32_t startedAt = millis();
        remote.begin();

        return;
    }

    const bool connected = remote.isConnected();

    if (connected != wasConnected_)
    {
        wasConnected_ = connected;
        changeState(connected ? RemoteState::Connected : RemoteState::Waiting);
        return;
    }

    if (state_ == RemoteState::Waiting)
    {
        if (now - lastAnimAt_ >= kAnimIntervalMs)
        {
            lastAnimAt_ = now;
            animFrame_ = (animFrame_ + 1) % kDotCount;
            drawWaitingAnimation();
        }

        return;
    }

    if (highlighted_ != Control::None &&
        now - highlightAt_ >= kHighlightMs)
    {
        drawControl(highlighted_, false);
        highlighted_ = Control::None;
    }
}

bool RemoteApp::handleInput(InputEvent event)
{
    if (event == InputEvent::NONE)
    {
        return false;
    }

    if (event == InputEvent::BACK_PRESS)
    {
        return false; // main.cpp takes us home
    }

    if (state_ != RemoteState::Connected)
    {
        return true; // nothing to control yet
    }

    switch (event)
    {
    case InputEvent::SELECT_PRESS:
        press(Control::PlayPause, MediaKey::PlayPause, "Play / Pause");
        return true;

    case InputEvent::UP_PRESS:
        press(Control::Next, MediaKey::NextTrack, "Next track");
        return true;

    case InputEvent::DOWN_PRESS:
        press(Control::Previous, MediaKey::PreviousTrack, "Previous track");
        return true;

    case InputEvent::UP_REPEAT:
    case InputEvent::UP_HOLD:
        press(Control::VolumeUp, MediaKey::VolumeUp, "Volume up");
        return true;

    case InputEvent::DOWN_REPEAT:
    case InputEvent::DOWN_HOLD:
        press(Control::VolumeDown, MediaKey::VolumeDown, "Volume down");
        return true;

    // HOLD already skipped one track. Ignoring the repeats that follow
    // means one long press = exactly one skip, never a runaway.
    case InputEvent::SELECT_HOLD:
    case InputEvent::SELECT_REPEAT:
        return true;

    default:
        return false;
    }
}

void RemoteApp::press(Control control, MediaKey key, const char *action)
{
    if (!remote.sendMediaKey(key))
    {
        return;
    }

    // If another control is still lit, turn it off first.
    if (highlighted_ != Control::None && highlighted_ != control)
    {
        drawControl(highlighted_, false);
    }

    highlighted_ = control;
    highlightAt_ = millis();
    drawControl(control, true);

    lastAction_ = action;
    drawLastAction();
}

void RemoteApp::changeState(RemoteState newState)
{
    state_ = newState;
    highlighted_ = Control::None;
    lastAction_ = "";
    draw();
}

const ControlHint *RemoteApp::getControlHints(size_t &count) const
{
    count = kRemoteHintCount;
    return kRemoteHints;
}

// =========================
// Waiting screen
// =========================

void RemoteApp::drawWaitingScreen()
{
    const auto &colors = Theme::colors();

    ui.clear();
    ui.drawHeader("REMOTE");

    // Bluetooth icon inside a ring (2 px thick)
    tft.drawCircle(kScreenCenterX, kRingY, kRingRadius, colors.primary);
    tft.drawCircle(kScreenCenterX, kRingY, kRingRadius - 1, colors.primary);
    Icons::draw(tft, kScreenCenterX, kRingY, Icons::Type::Bluetooth, colors.text);

    ui.drawCenteredText(
        remote.isStarted() ? "Not Connected" : "Starting...",
        kStatusTextY,
        2,
        colors.text);

    ui.drawCenteredText("Pair with \"Helix\" in your", kPairTextY, 1, colors.muted);
    ui.drawCenteredText("device's Bluetooth settings", kPairTextY + 12, 1, colors.muted);

    drawWaitingAnimation();
    drawFooter();
}

void RemoteApp::drawWaitingAnimation()
{
    const auto &colors = Theme::colors();

    // Every dot is fully redrawn in one of two colors, so no erase is needed.
    for (uint8_t i = 0; i < kDotCount; ++i)
    {
        const int16_t x = kScreenCenterX + (i - 1) * kDotSpacing;

        tft.fillCircle(
            x,
            kDotsY,
            kDotRadius,
            i == animFrame_ ? colors.primary : colors.muted);
    }
}

// =========================
// Connected screen
// =========================

void RemoteApp::drawConnectedScreen()
{
    const auto &colors = Theme::colors();

    ui.clear();
    ui.drawHeader("REMOTE");

    // Status: [BT icon] Connected
    const char *status = "Connected";
    UI::Position pos = ui.centeredTextPosition(status, kConnectedY, 2);

    Icons::draw(tft, pos.x - 14, kConnectedY, Icons::Type::Bluetooth, colors.success);
    ui.drawCenteredText(status, kConnectedY, 2, colors.success);

    drawControl(Control::VolumeUp, false);
    drawControl(Control::Previous, false);
    drawControl(Control::PlayPause, false);
    drawControl(Control::Next, false);
    drawControl(Control::VolumeDown, false);

    drawLastAction();
    drawFooter();
}

RemoteApp::Box RemoteApp::boxFor(Control control)
{
    constexpr int16_t volumeX = kScreenCenterX - kVolumeWidth / 2;
    constexpr int16_t playX = kScreenCenterX - kTransportSize / 2;

    switch (control)
    {
    case Control::VolumeUp:
        return {volumeX, kVolumeUpY, kVolumeWidth, kVolumeHeight};

    case Control::VolumeDown:
        return {volumeX, kVolumeDownY, kVolumeWidth, kVolumeHeight};

    case Control::Previous:
        return {playX - kTransportGap - kTransportSize, kTransportY, kTransportSize, kTransportSize};

    case Control::PlayPause:
        return {playX, kTransportY, kTransportSize, kTransportSize};

    case Control::Next:
        return {playX + kTransportSize + kTransportGap, kTransportY, kTransportSize, kTransportSize};

    case Control::None:
    default:
        return {0, 0, 0, 0};
    }
}

void RemoteApp::drawControl(Control control, bool highlighted)
{
    if (control == Control::None)
    {
        return;
    }

    const auto &colors = Theme::colors();
    const Box box = boxFor(control);

    // Same look as a selected menu item: filled primary when active.
    if (highlighted)
    {
        tft.fillRoundRect(box.x, box.y, box.w, box.h, kCornerRadius, colors.primary);
    }
    else
    {
        tft.fillRoundRect(box.x, box.y, box.w, box.h, kCornerRadius, colors.background);
        tft.drawRoundRect(box.x, box.y, box.w, box.h, kCornerRadius, colors.muted);
    }

    const uint16_t contentColor = highlighted ? colors.background : colors.text;
    const int16_t cx = box.x + box.w / 2;
    const int16_t cy = box.y + box.h / 2;

    switch (control)
    {
    case Control::VolumeUp:
        drawTextInBox(box, "VOL +", 2, contentColor);
        break;

    case Control::VolumeDown:
        drawTextInBox(box, "VOL -", 2, contentColor);
        break;

    case Control::Previous:
        Icons::draw(tft, cx, cy, Icons::Type::Previous, contentColor);
        break;

    case Control::Next:
        Icons::draw(tft, cx, cy, Icons::Type::Next, contentColor);
        break;

    case Control::PlayPause:
    {
        // HID can't read the phone's playback state, so show both symbols.
        const uint16_t accent = highlighted ? colors.background : colors.primary;
        Icons::draw(tft, cx - 10, cy, Icons::Type::Play, accent);
        Icons::draw(tft, cx + 8, cy, Icons::Type::Pause, accent);
        break;
    }

    default:
        break;
    }
}

void RemoteApp::drawLastAction()
{
    const auto &colors = Theme::colors();

    tft.fillRect(0, kActionY - kActionHeight / 2, tft.width(), kActionHeight, colors.background);

    if (lastAction_[0] != '\0')
    {
        ui.drawCenteredText(lastAction_, kActionY, 1, colors.muted);
    }
}

void RemoteApp::drawFooter()
{
    ui.drawCenteredText("Hold BACK for controls", kFooterY, 1, Theme::colors().muted);
}

void RemoteApp::drawTextInBox(const Box &box, const char *text, uint8_t size, uint16_t color)
{
    int16_t x1, y1;
    uint16_t w, h;

    tft.setTextSize(size);
    tft.getTextBounds(text, 0, 0, &x1, &y1, &w, &h);

    tft.setTextColor(color);
    tft.setCursor(box.x + (box.w - w) / 2, box.y + (box.h - h) / 2);
    tft.print(text);
}
