
#include "menu.h"

#include "config.h"

// initializer list: all apps in the array and the manager get initialized
Menu::Menu(AppManager& manager, App& home, App& button_test, App& move_square,
           App& demo, App& tictactoe, App& tetris, App& chess)
    : manager(manager), apps{&home,      &button_test, &move_square, &demo,
                             &tictactoe, &tetris,      &chess} {}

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

// since constexpr don't use any additional resources, I don't need to thrifty
constexpr uint8_t SYMBOL_HEIGHT = 7;
constexpr uint8_t LINE_GAP = 2;
constexpr uint8_t LINE_HEIGHT = SYMBOL_HEIGHT + LINE_GAP;

static void printWrappedText(Adafruit_SSD1306& display, const char* text,
                             int16_t y) {
    constexpr uint8_t MAX_CHARS = WIDTH / 6;

    while (*text != '\0') {
        display.setCursor(0, y);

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
            text += last_space + 1;
        } else {
            // no break point -> hard split at MAX_CHARS
            display.write(reinterpret_cast<const uint8_t*>(text), MAX_CHARS);
            text += MAX_CHARS;
        }
        y += LINE_HEIGHT;
    }
}

void Menu::draw(Adafruit_SSD1306& display) const {
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    const App* current = apps[selected_index];
    const char* title = current->title();

    // arrows pinned to the left and right screen edges
    display.setCursor(0, 0);
    display.print("<");
    display.setCursor(WIDTH - 6, 0);  // symbol is 5px wide
    display.print(">");

    // title centered on the screen
    const uint8_t title_width = strlen(title) * 6;
    display.setCursor((WIDTH - title_width) / 2, 0);
    display.print(title);

    // line below the title
    display.drawLine(0, 9, 127, 9, SSD1306_WHITE);

    printWrappedText(display, current->description(), 18);
}
