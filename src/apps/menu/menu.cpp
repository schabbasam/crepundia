
#include "menu.h"

#include "config.h"

// initializer list: all apps in the array and the manager get initialized
Menu::Menu(AppManager& manager, App& home, App& button_test, App& move_square)
    : manager(manager), apps{&home, &button_test, &move_square} {}

void Menu::update(const InputManager& input, uint32_t delta_ms) {
    if (input.justPressed(Button::RIGHT)) {
        selected_index = (selected_index + 1) % APP_COUNT;
    }

    if (input.justPressed(Button::LEFT)) {
        // + APP_COUNT because 0 - 1 would wrap to 255 because it is unsigned
        selected_index = (selected_index + APP_COUNT - 1) % APP_COUNT;
    }

    // first entry is the home screen with info, nothing to enter
    if (input.justPressed(Button::C) && selected_index != 0) {
        manager.switchTo(apps[selected_index]);
    }
}

// returns cursor coordinate needed to center text
static uint8_t centeredTextCoordinate(uint8_t text_length, uint8_t scale = 1) {
    // space reserved for the arrows left and right
    const uint16_t side_space = 4 * 6 * scale;
    const uint16_t text_width = text_length * 6 * scale;
    if (text_width >= (WIDTH - 24 * scale)) {
        return side_space / 2;
    }
    return side_space / 2 + (WIDTH - side_space - text_width) / 2;
}

static void printWrappedText(Adafruit_SSD1306& display, const char* text) {
    constexpr uint8_t MAX_CHARS = WIDTH / 6;

    while (*text != '\0') {
        const size_t remaining = strlen(text);

        // if whole remaining text fits in one line
        if (remaining <= MAX_CHARS) {
            display.print(text);
            break;
        }

        int8_t last_space = -1;
        for (uint8_t i = 0; i < MAX_CHARS; i++) {
            if (text[i] == ' ') {
                last_space = i;
            }
        }

        if (last_space > 0) {
            // draw up to the space
            display.write(reinterpret_cast<const uint8_t*>(text), last_space);
            display.println();
            text += last_space + 1;
        } else {
            // no break point -> hard split at MAX_CHARS
            display.write(reinterpret_cast<const uint8_t*>(text), MAX_CHARS);
            display.println();
            text += MAX_CHARS;
        }
    }
}

void Menu::draw(Adafruit_SSD1306& display) const {
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    const App* current = apps[selected_index];

    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    display.setCursor(centeredTextCoordinate(strlen(current->title())), 0);
    display.print("< ");
    display.print(current->title());
    display.print(" >");

    // line below the title
    display.drawLine(0, 9, 127, 9, SSD1306_WHITE);

    display.setCursor(0, 11);
    printWrappedText(display, current->description());
}
