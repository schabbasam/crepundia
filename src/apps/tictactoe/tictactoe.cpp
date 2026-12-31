
#include "tictactoe.h"

#include "shared/gfx.h"

// cells have to be odd for a proper center
static int16_t cellX(uint8_t col) { return col * 21; }
static int16_t cellY(uint8_t row) { return row * 21; }

// all winning 8 combinations
static const uint8_t LINES[8][3] = {
    {0, 1, 2}, {3, 4, 5}, {6, 7, 8},  // rows
    {0, 3, 6}, {1, 4, 7}, {2, 5, 8},  // columns
    {0, 4, 8}, {2, 4, 6}              // diagonals
};

void TicTacToe::enter() {
    wins_x = 0;
    wins_o = 0;
    reset();
}

void TicTacToe::update(const InputManager& input, uint32_t delta_ms) {
    ring_ms += delta_ms;

    // first animate the vertical lines, then the horizontal ones
    if (grid_v < 1.0f) {
        grid_v += delta_ms / 250.0f;
        if (grid_v > 1.0f) grid_v = 1.0f;
    } else if (grid_h < 1.0f) {
        // the actual animation is the same
        grid_h += delta_ms / 250.0f;
        if (grid_h > 1.0f) grid_h = 1.0f;
    }

    // every animation mark gets updated
    for (uint8_t row = 0; row < 3; row++) {
        for (uint8_t col = 0; col < 3; col++) {
            if (board[row][col] != 0 && mark_progress[row][col] < 1.0f) {
                mark_progress[row][col] += delta_ms / 150.0f;
                if (mark_progress[row][col] > 1.0f) {
                    mark_progress[row][col] = 1.0f;
                }
            }
        }
    }

    // win line animation
    if ((status == Status::XWins || status == Status::OWins) &&
        win_progress < 1.0f) {
        win_progress += delta_ms / 300.0f;
        if (win_progress > 1.0f) win_progress = 1.0f;
    }

    // ignore input part if animation is still playing
    if (grid_h < 1.0f) return;

    // B starts new round
    if (input.justPressed(Button::B)) {
        reset();
        return;
    }

    if (status != Status::Playing) return;

    // move the selection, and always stay 0 < cursor < 3
    if (input.justPressed(Button::UP) && cursor_y > 0) cursor_y--;
    if (input.justPressed(Button::DOWN) && cursor_y < 2) cursor_y++;
    if (input.justPressed(Button::LEFT) && cursor_x > 0) cursor_x--;
    if (input.justPressed(Button::RIGHT) && cursor_x < 2) cursor_x++;

    // place the mark
    if ((input.justPressed(Button::A) || input.justPressed(Button::C)) &&
        board[cursor_y][cursor_x] == 0) {
        board[cursor_y][cursor_x] = currentPlayer();
        mark_progress[cursor_y][cursor_x] = 0.0f;
        moves++;

        checkWin();

        if (status == Status::XWins) {
            wins_x++;
        } else if (status == Status::OWins) {
            wins_o++;
        } else if (moves == 9) {
            status = Status::Draw;
        }
    }
}

void TicTacToe::draw(Adafruit_SSD1306& display) const {
    // grid: 2 * 2px lines + 3 * 19px cells
    gfx::line(display, 19, 0, 19, 60, 2, grid_v);
    gfx::line(display, 40, 0, 40, 60, 2, grid_v);
    gfx::line(display, 0, 20, 60, 20, 2, grid_h);
    gfx::line(display, 0, 41, 60, 41, 2, grid_h);

    // marks
    for (uint8_t row = 0; row < 3; row++) {
        for (uint8_t col = 0; col < 3; col++) {
            if (board[row][col] != 0) {
                drawMark(display, col, row, board[row][col],
                         mark_progress[row][col]);
            }
        }
    }

    // cursor ring only if game is running and grid has finished animated
    if (status == Status::Playing && grid_h >= 1.0f) {
        gfx::focusRing(display, cellX(cursor_x), cellY(cursor_y), 19, 19,
                       static_cast<uint16_t>(0 - ring_ms / 50));
    }

    // win line
    if (status == Status::XWins || status == Status::OWins) {
        gfx::line(display, win_x0, win_y0, win_x1, win_y1, 2, win_progress);
    }

    // right half with turn and win counts
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    // wins at the top and bottom edges
    display.setCursor(84, 0);
    display.print("O: ");
    display.print(wins_o);

    display.setCursor(84, 56);
    display.print("X: ");
    display.print(wins_x);

    // determine current mark for turn or win
    uint8_t turn_mark = 0;
    if (status == Status::Playing) {
        turn_mark = currentPlayer();
    } else if (status == Status::XWins) {
        turn_mark = 1;
    } else if (status == Status::OWins) {
        turn_mark = 2;
    }

    if (turn_mark == 1) {
        // big X
        gfx::line(display, 88, 24, 104, 40, 2, 1.0f);
        gfx::line(display, 104, 24, 88, 40, 2, 1.0f);
    } else if (turn_mark == 2) {
        // big O
        gfx::circle(display, 96, 32, 8, 2, 1.0f);
    } else {
        // draw
        display.setCursor(84, 28);
        display.print("draw");
    }
}

void TicTacToe::reset() {
    // reset board
    for (uint8_t row = 0; row < 3; row++) {
        for (uint8_t col = 0; col < 3; col++) {
            board[row][col] = 0;
            mark_progress[row][col] = 0.0f;
        }
    }

    cursor_x = 1;
    cursor_y = 1;

    moves = 0;
    ring_ms = 0;

    // esp_random returns any uint32
    starter = (esp_random() % 2) + 1;

    // reset animations
    grid_v = 0.0f;
    grid_h = 0.0f;
    win_progress = 0.0f;

    win_x0 = 0;
    win_y0 = 0;
    win_x1 = 0;
    win_y1 = 0;

    status = Status::Playing;
}

void TicTacToe::checkWin() {
    if (moves < 5) return;

    for (uint8_t i = 0; i < 8; i++) {
        // the three fields for each of the 8 combis
        uint8_t a = LINES[i][0];
        uint8_t b = LINES[i][1];
        uint8_t c = LINES[i][2];

        // this devision is a trick to convert the 0..8 fields
        // into a 2x2 matrix again
        uint8_t mark = board[a / 3][a % 3];

        if (mark != 0 && board[b / 3][b % 3] == mark &&
            board[c / 3][c % 3] == mark) {
            status = (mark == 1) ? Status::XWins : Status::OWins;

            // set the win lines
            // +9 because it is the center
            win_x0 = cellX(a % 3) + 9;
            win_y0 = cellY(a / 3) + 9;
            win_x1 = cellX(c % 3) + 9;
            win_y1 = cellY(c / 3) + 9;
            return;
        }
    }
}

void TicTacToe::drawMark(Adafruit_SSD1306& display, uint8_t col, uint8_t row,
                         uint8_t mark, float progress) const {
    int16_t cx = cellX(col) + 9;
    int16_t cy = cellY(row) + 9;

    if (mark == 1) {
        // for X, draw to diagonal lines at the same time
        gfx::line(display, cx - 5, cy - 5, cx + 5, cy + 5, 2, progress);
        gfx::line(display, cx + 5, cy - 5, cx - 5, cy + 5, 2, progress);
    } else {
        // circle for O
        gfx::circle(display, cx, cy, 5, 2, progress);
    }
}
