
#include "menu.h"

#include "config.h"

// initializer list: all apps in the array and the manager get initialized
Menu::Menu(AppManager& manager, App& button_test, App& move_square)
    : manager(manager), apps{&button_test, &move_square} {}

void Menu::update(const InputManager& input, uint32_t delta_ms) {
    if (input.justPressed(Button::LEFT)) {
        selected_index = (selected_index + 1) % APP_COUNT;
    }

    if (input.justPressed(Button::RIGHT)) {
        // + APP_COUNT because 0 - 1 would wrap to 255 because it is unsigned
        selected_index = (selected_index + APP_COUNT - 1) % APP_COUNT;
    }

    if (input.justPressed(Button::C)) {
        manager.switchTo(apps[selected_index]);
    }
}

// returns cursor coordinate needed to center text
static uint8_t centeredTextCoordinate(uint8_t text_length, uint8_t scale = 1) {
    uint8_t text_width = text_length * 6 * scale;
    if (text_width >= (WIDTH - 24 * scale)) {
        return 0;
    } else {
        return (WIDTH - text_width) / 2;
    }
}

static void renderPage(Adafruit_SSD1306& display, char* title,
                       char* description) {
    display.setTextSize(1);
    display.setCursor(centeredTextCoordinate(strlen(title)), 0);

    display.print("< ");
    display.print(title);
    display.print(" >");

    display.drawLine(0, 9, 127, 13, SSD1306_WHITE);

    display.setCursor(0, 11);
    display.println(description);
}

void Menu::draw(Adafruit_SSD1306& display) const {
    const char* names[] = {
        "button test",
        "move square",
    };

    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    switch (selected_index) {
        case 0:
            display.setCursor(10, 2);
            display.println("CREPUNDIA");

            // a line below title
            display.drawLine(0, 11, 127, 11, SSD1306_WHITE);
    }
}
