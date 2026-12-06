#include "Icons.h"

// All icons are drawn around (centerX, centerY) inside a ~17x17 px box.
// Line icons use a 2 px stroke so they match the weight of the filled
// transport icons. Icons are purely additive: they never paint a
// background, so they work on both normal and highlighted (primary) rows.

namespace Icons
{
    namespace
    {
        constexpr int16_t kHalf = kIconSize;   // half of the icon box (8 px)
        constexpr int16_t kStroke = 2;         // line icon stroke width

        // 2 px line: the second pass is offset across the main direction.
        void drawThickLine(
            Adafruit_ST7789 &tft,
            int16_t x0,
            int16_t y0,
            int16_t x1,
            int16_t y1,
            uint16_t color)
        {
            tft.drawLine(x0, y0, x1, y1, color);

            if (abs(x1 - x0) >= abs(y1 - y0))
            {
                tft.drawLine(x0, y0 + 1, x1, y1 + 1, color);
            }
            else
            {
                tft.drawLine(x0 + 1, y0, x1 + 1, y1, color);
            }
        }

        // 2 px rectangle outline.
        void drawThickRect(
            Adafruit_ST7789 &tft,
            int16_t x,
            int16_t y,
            int16_t w,
            int16_t h,
            uint16_t color)
        {
            tft.fillRect(x, y, w, kStroke, color);
            tft.fillRect(x, y + h - kStroke, w, kStroke, color);
            tft.fillRect(x, y, kStroke, h, color);
            tft.fillRect(x + w - kStroke, y, kStroke, h, color);
        }

        // 2 px ring with no gaps on the diagonals. Two drawCircle() calls
        // one radius apart leave holes, so test each pixel's distance instead.
        // (2d)^2 is compared against (2r+1)^2 and (2r-3)^2 to stay in integers.
        void drawThickCircle(
            Adafruit_ST7789 &tft,
            int16_t centerX,
            int16_t centerY,
            int16_t radius,
            uint16_t color)
        {
            const int32_t outer = (2 * radius + 1) * (2 * radius + 1);
            const int32_t inner = (2 * radius - 3) * (2 * radius - 3);

            for (int16_t dy = -radius; dy <= radius; ++dy)
            {
                for (int16_t dx = -radius; dx <= radius; ++dx)
                {
                    const int32_t d = 4 * (dx * dx + dy * dy);

                    if (d <= outer && d > inner)
                    {
                        tft.drawPixel(centerX + dx, centerY + dy, color);
                    }
                }
            }
        }
    }

    // =========================
    // Transport
    // =========================

    static void drawPlayIcon(
        Adafruit_ST7789 &tft,
        int16_t centerX,
        int16_t centerY,
        uint16_t color)
    {
        // Base sits left of center so the triangle's visual weight is centered.
        tft.fillTriangle(
            centerX - kIconSize / 2,
            centerY - kIconSize,
            centerX - kIconSize / 2,
            centerY + kIconSize,
            centerX + kIconSize,
            centerY,
            color);
    }

    static void drawPauseIcon(
        Adafruit_ST7789 &tft,
        int16_t centerX,
        int16_t centerY,
        uint16_t color)
    {
        // Mirror-symmetric around centerX: bars at [-7,-5] and [+5,+7].
        tft.fillRect(
            centerX - kGap - kBarWidth,
            centerY - kIconHeight / 2,
            kBarWidth,
            kIconHeight,
            color);

        tft.fillRect(
            centerX + kGap + 1,
            centerY - kIconHeight / 2,
            kBarWidth,
            kIconHeight,
            color);
    }

    // Shared geometry for Previous / Next, so they are exact mirrors.
    // Triangle (10 px) + 1 px gap + bar (3 px), centered on centerX: [-7, +7].
    constexpr int16_t kSkipTriangleWidth = 10;
    constexpr int16_t kSkipGap = 1;
    constexpr int16_t kSkipHalfWidth = (kSkipTriangleWidth + kSkipGap + kBarWidth) / 2;

    static void drawPreviousIcon(
        Adafruit_ST7789 &tft,
        int16_t centerX,
        int16_t centerY,
        uint16_t color)
    {
        const int16_t barX = centerX - kSkipHalfWidth;
        const int16_t tipX = barX + kBarWidth + kSkipGap;

        tft.fillRect(
            barX,
            centerY - kIconHeight / 2,
            kBarWidth,
            kIconHeight + 1,
            color);

        tft.fillTriangle(
            tipX,
            centerY,
            tipX + kSkipTriangleWidth,
            centerY - kIconSize,
            tipX + kSkipTriangleWidth,
            centerY + kIconSize,
            color);
    }

    static void drawNextIcon(
        Adafruit_ST7789 &tft,
        int16_t centerX,
        int16_t centerY,
        uint16_t color)
    {
        const int16_t barX = centerX + kSkipHalfWidth - kBarWidth + 1;
        const int16_t tipX = barX - kSkipGap - 1;

        tft.fillTriangle(
            tipX,
            centerY,
            tipX - kSkipTriangleWidth,
            centerY - kIconSize,
            tipX - kSkipTriangleWidth,
            centerY + kIconSize,
            color);

        tft.fillRect(
            barX,
            centerY - kIconHeight / 2,
            kBarWidth,
            kIconHeight + 1,
            color);
    }

    static void drawRandomIcon(
        Adafruit_ST7789 &tft,
        int16_t centerX,
        int16_t centerY,
        uint16_t color)
    {
        // Shuffle: two paths that cross, each with short horizontal ends
        // and a small arrow head pointing right.
        constexpr int16_t halfHeight = 5;
        constexpr int16_t lead = 3;      // horizontal run at each end
        constexpr int16_t arrowSize = 3;

        const int16_t left = centerX - kHalf;
        const int16_t right = centerX + kHalf;
        const int16_t top = centerY - halfHeight;
        const int16_t bottom = centerY + halfHeight - 1;
        const int16_t arrowBase = right - arrowSize;

        // Bottom-left -> top-right
        tft.fillRect(left, bottom, lead + 1, kStroke, color);
        drawThickLine(tft, left + lead, bottom, arrowBase - lead, top, color);
        tft.fillRect(arrowBase - lead, top, lead + 1, kStroke, color);

        // Top-left -> bottom-right
        tft.fillRect(left, top, lead + 1, kStroke, color);
        drawThickLine(tft, left + lead, top, arrowBase - lead, bottom, color);
        tft.fillRect(arrowBase - lead, bottom, lead + 1, kStroke, color);

        // Arrow heads, vertically centered on the 2 px strokes
        tft.fillTriangle(
            right, top,
            arrowBase, top - arrowSize,
            arrowBase, top + arrowSize,
            color);
        tft.fillTriangle(
            right, top + 1,
            arrowBase, top + 1 - arrowSize,
            arrowBase, top + 1 + arrowSize,
            color);

        tft.fillTriangle(
            right, bottom,
            arrowBase, bottom - arrowSize,
            arrowBase, bottom + arrowSize,
            color);
        tft.fillTriangle(
            right, bottom + 1,
            arrowBase, bottom + 1 - arrowSize,
            arrowBase, bottom + 1 + arrowSize,
            color);
    }

    // =========================
    // Content
    // =========================

    static void drawMusicIcon(
        Adafruit_ST7789 &tft,
        int16_t centerX,
        int16_t centerY,
        uint16_t color)
    {
        // Eighth note: round head, 2 px stem, slanted flag.
        constexpr int16_t headRadius = 3;

        const int16_t headX = centerX - 2;
        const int16_t headY = centerY + kHalf - headRadius;
        const int16_t stemX = headX + headRadius - 1;
        const int16_t stemTop = centerY - kHalf;

        tft.fillCircle(headX, headY, headRadius, color);

        tft.fillRect(stemX, stemTop, kStroke, headY - stemTop, color);

        drawThickLine(tft, stemX + 1, stemTop, stemX + 6, stemTop + 5, color);
        drawThickLine(tft, stemX + 6, stemTop + 5, stemX + 6, stemTop + 8, color);
    }

    static void drawFolderIcon(
        Adafruit_ST7789 &tft,
        int16_t centerX,
        int16_t centerY,
        uint16_t color)
    {
        constexpr int16_t width = 17;
        constexpr int16_t height = 12;
        constexpr int16_t tabWidth = 7;

        const int16_t x = centerX - kHalf;
        const int16_t y = centerY - height / 2 + 1;

        // Tab
        tft.fillRect(x, y - 2, tabWidth, kStroke + 1, color);

        // Body
        drawThickRect(tft, x, y, width, height, color);
    }

    static void drawSearchIcon(
        Adafruit_ST7789 &tft,
        int16_t centerX,
        int16_t centerY,
        uint16_t color)
    {
        // Magnifying glass: lens up-left, handle to bottom-right.
        constexpr int16_t lensRadius = 5;

        const int16_t lensX = centerX - 2;
        const int16_t lensY = centerY - 2;

        drawThickCircle(tft, lensX, lensY, lensRadius, color);

        for (int16_t o = 0; o < 3; ++o)
        {
            tft.drawLine(
                lensX + 4 + o - 1, lensY + 4,
                centerX + 6 + o - 1, centerY + 6,
                color);
        }
    }

    // =========================
    // System
    // =========================

    static void drawBatteryIcon(
        Adafruit_ST7789 &tft,
        int16_t centerX,
        int16_t centerY,
        uint16_t color)
    {
        // Outline + terminal + three level segments (full).
        // A live battery widget should draw its own level instead.
        constexpr int16_t width = 15;
        constexpr int16_t height = 10;
        constexpr int16_t segmentWidth = 3;

        const int16_t x = centerX - kHalf;
        const int16_t y = centerY - height / 2;

        drawThickRect(tft, x, y, width, height, color);

        // Terminal nub
        tft.fillRect(x + width, y + 3, 2, height - 6, color);

        for (int16_t i = 0; i < 3; ++i)
        {
            tft.fillRect(
                x + 3 + i * (segmentWidth + 1),
                y + 3,
                segmentWidth,
                height - 6,
                color);
        }
    }

    static void drawBluetoothIcon(
        Adafruit_ST7789 &tft,
        int16_t centerX,
        int16_t centerY,
        uint16_t color)
    {
        // Bluetooth rune: a vertical spine with two "arrow" loops on the right.
        const int16_t top = centerY - kIconHeight / 2;
        const int16_t bottom = centerY + kIconHeight / 2;
        const int16_t left = centerX - kIconSize / 2 - 1;
        const int16_t right = centerX + kIconSize / 2 + 1;
        const int16_t upperY = top + kIconHeight / 4;
        const int16_t lowerY = bottom - kIconHeight / 4;

        // Drawn twice, one pixel apart, so the strokes stay bold.
        for (int16_t o = 0; o < 2; ++o)
        {
            tft.drawFastVLine(centerX + o, top, kIconHeight + 1, color);

            tft.drawLine(centerX + o, top, right + o, upperY, color);
            tft.drawLine(right + o, upperY, left + o, lowerY, color);

            tft.drawLine(centerX + o, bottom, right + o, lowerY, color);
            tft.drawLine(right + o, lowerY, left + o, upperY, color);
        }
    }

    static void drawSettingsIcon(
        Adafruit_ST7789 &tft,
        int16_t centerX,
        int16_t centerY,
        uint16_t color)
    {
        // "Sliders" settings icon: three tracks, each with a knob at a
        // different position. Reads much better than a gear at 17 px.
        constexpr int16_t rowGap = 6;
        constexpr int16_t knobWidth = 4;
        constexpr int16_t knobHeight = 6;
        constexpr int16_t knobOffsets[3] = {3, -5, 0};

        const int16_t left = centerX - kHalf;

        for (int16_t i = 0; i < 3; ++i)
        {
            const int16_t y = centerY + (i - 1) * rowGap;

            // Track (1 px, so the knobs stand out)
            tft.drawFastHLine(left, y, kHalf * 2 + 1, color);

            // Knob
            tft.fillRect(
                centerX + knobOffsets[i] - knobWidth / 2,
                y - knobHeight / 2 + 1,
                knobWidth,
                knobHeight - 1,
                color);
        }
    }

    static void drawDisplayIcon(
        Adafruit_ST7789 &tft,
        int16_t centerX,
        int16_t centerY,
        uint16_t color)
    {
        constexpr int16_t screenWidth = 17;
        constexpr int16_t screenHeight = 11;

        const int16_t x = centerX - kHalf;
        const int16_t y = centerY - kHalf + 1;

        drawThickRect(tft, x, y, screenWidth, screenHeight, color);

        // Stand
        tft.fillRect(centerX - 1, y + screenHeight, 3, 2, color);

        // Base
        tft.fillRect(centerX - 4, y + screenHeight + 2, 9, kStroke, color);
    }

    static void drawInfoIcon(
        Adafruit_ST7789 &tft,
        int16_t centerX,
        int16_t centerY,
        uint16_t color)
    {
        // Circle with a centered "i" (3 px wide so it is truly symmetric).
        drawThickCircle(tft, centerX, centerY, kHalf, color);

        // Dot
        tft.fillRect(centerX - 1, centerY - 4, 3, 2, color);

        // Stem
        tft.fillRect(centerX - 1, centerY - 1, 3, 6, color);
    }

    static void drawBackIcon(
        Adafruit_ST7789 &tft,
        int16_t centerX,
        int16_t centerY,
        uint16_t color)
    {
        // Left arrow: shaft + two arrow-head strokes.
        constexpr int16_t headSize = 5;

        const int16_t left = centerX - 7;
        const int16_t right = centerX + 7;

        tft.fillRect(left + 1, centerY, right - left, kStroke, color);

        for (int16_t o = 0; o < kStroke; ++o)
        {
            tft.drawLine(left + o, centerY, left + o + headSize, centerY - headSize, color);
            tft.drawLine(left + o, centerY + 1, left + o + headSize, centerY + 1 + headSize, color);
        }
    }

    // =========================
    // Dispatcher
    // =========================

    void draw(
        Adafruit_ST7789 &tft,
        int16_t centerX,
        int16_t centerY,
        Type icon,
        uint16_t color)
    {
        switch (icon)
        {
        case Type::Previous:
            drawPreviousIcon(tft, centerX, centerY, color);
            break;

        case Type::Play:
            drawPlayIcon(tft, centerX, centerY, color);
            break;

        case Type::Pause:
            drawPauseIcon(tft, centerX, centerY, color);
            break;

        case Type::Next:
            drawNextIcon(tft, centerX, centerY, color);
            break;

        case Type::Random:
            drawRandomIcon(tft, centerX, centerY, color);
            break;

        case Type::Folder:
            drawFolderIcon(tft, centerX, centerY, color);
            break;

        case Type::Music:
            drawMusicIcon(tft, centerX, centerY, color);
            break;

        case Type::Battery:
            drawBatteryIcon(tft, centerX, centerY, color);
            break;

        case Type::Bluetooth:
            drawBluetoothIcon(tft, centerX, centerY, color);
            break;

        case Type::Settings:
            drawSettingsIcon(tft, centerX, centerY, color);
            break;

        case Type::Display:
            drawDisplayIcon(tft, centerX, centerY, color);
            break;

        case Type::Info:
            drawInfoIcon(tft, centerX, centerY, color);
            break;

        case Type::Search:
            drawSearchIcon(tft, centerX, centerY, color);
            break;

        case Type::Back:
            drawBackIcon(tft, centerX, centerY, color);
            break;

        case Type::None:
        default:
            break;
        }
    }
}
