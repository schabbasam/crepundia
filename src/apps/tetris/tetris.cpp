
#include "tetris.h"

#include "pieces.h"
#include "shared/gfx.h"
#include "shared/storage.h"

void Tetris::resetGame() {
    status = Status::Playing;

    lines = 0;
    score = 0;
    level = 1;

    score_ms = 0;
    drop_ms = 0;
    move_ms = 0;
    side_ms = 0;

    rotation = 0;
    piece_x = (BOARD_COLS - 4) / 2;  // centers the 4x4 matrix
    piece_y = 0;

    // reset each field on the board
    for (uint8_t r = 0; r < BOARD_ROWS; r++) {
        for (uint8_t c = 0; c < BOARD_COLS; c++) {
            board[r][c] = 0;
        }
    }

    // pick the first next piece
    next_type = esp_random() % 7;

    // note: the rows and columns here are for the piece matrix
    for (uint8_t r = 0; r < 4; r++)
        for (uint8_t c = 0; c < 4; c++)
            next_piece[r][c] = PIECES[next_type][0][r][c];

    spawnPiece();
}

void Tetris::enter() {
    new_best = false;
    high_score = loadHighScore("tetris");
    resetGame();
}

void Tetris::exit() {
    if (new_best) saveHighScore("tetris", high_score);
}

void Tetris::draw(Adafruit_SSD1306& display) const {
    drawBoard(display);  // divider, locked blocks, frame
    drawShape(display, piece_x, piece_y, piece);
    drawPanel(display);    // score, level, next, high score
    drawOverlay(display);  // only for paused and game over
}

void Tetris::drawBoard(Adafruit_SSD1306& display) const {
    // seperator line
    // gfx::line is overkill because it isn't animated
    display.drawLine(81, 0, 81, 63, SSD1306_WHITE);

    // draw locked blocks
    for (uint8_t r = 0; r < BOARD_ROWS; r++)
        for (uint8_t c = 0; c < BOARD_COLS; c++)
            if (board[r][c] != 0) drawBlock(display, cellX(c), cellY(r));
}

void Tetris::drawShape(Adafruit_SSD1306& display, int8_t x, int8_t y,
                       const uint8_t shape[4][4]) const {
    for (uint8_t r = 0; r < 4; r++)
        for (uint8_t c = 0; c < 4; c++) {
            // skip empty blocks
            if (shape[r][c] == 0) continue;

            int8_t bx = x + c;
            int8_t by = y + r;

            // check if the shape is out of board range
            if (bx < 0 || bx >= BOARD_COLS) continue;
            if (by < 0 || by >= BOARD_ROWS) continue;

            drawBlock(display, cellX(bx), cellY(by));
        }
}

void Tetris::drawPanel(Adafruit_SSD1306& display) const {
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    // the three values
    display.setCursor(84, 0);
    display.print("S: ");
    display.print(score);

    display.setCursor(84, 9);
    display.print("L: ");
    display.print(level);

    display.setCursor(84, 18);
    display.print("HI:");
    display.print(high_score);

    // next block
    display.setCursor(84, 33);
    display.print("NEXT");

    for (uint8_t r = 0; r < 4; r++)
        for (uint8_t c = 0; c < 4; c++)
            if (next_piece[r][c] != 0)
                // position (88, 43)
                display.fillRect(88 + c * CELL, 43 + r * CELL, BLOCK, BLOCK,
                                 SSD1306_WHITE);
}

void Tetris::drawOverlay(Adafruit_SSD1306& display) const {
    // the overlay, only shows if game over or paused
    if (status == Status::Playing || status == Status::Clearing) return;

    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    if (status == Status::Paused) {
        display.fillRect(8, 22, 64, 16, SSD1306_BLACK);
        display.drawRect(8, 22, 64, 16, SSD1306_WHITE);
        display.setCursor(22, 26);
        display.print("PAUSED");
    } else {
        // the other case got to be GameOver
        display.fillRect(8, 16, 64, 28, SSD1306_BLACK);
        display.drawRect(8, 16, 64, 28, SSD1306_WHITE);

        display.setCursor(13, 20);
        display.print("GAME OVER");

        display.setCursor(19, 33);
        display.print("press B");
    }
}

void Tetris::drawBlock(Adafruit_SSD1306& display, uint8_t x, uint8_t y) const {
    display.fillRect(x, y, BLOCK, BLOCK, SSD1306_WHITE);
}

void Tetris::update(const InputManager& input, uint32_t delta_ms) {
    if (status == Status::GameOver) {
        // restart with B
        if (input.justPressed(Button::B)) {
            resetGame();
        }
        // skip the rest
        return;
    }

    // toggle paused/playing
    if (input.justPressed(Button::B)) {
        status = (status == Status::Playing) ? Status::Paused : Status::Playing;
        return;
    }

    // stop right here if paused
    if (status == Status::Paused) return;

    // score rises by one each second
    score_ms += delta_ms;
    while (score_ms >= 1000) {
        score_ms -= 1000;
        score += 1;

        if (score > high_score) {
            high_score = score;
            new_best = true;
        }

        // every 20s the level rises (basically just gets faster)
        uint8_t lvl = 1 + score / 20;
        if (lvl > 99) lvl = 99;  // capped at 99
        // to prevent the level from passing 255 even before the cap,
        // we first write the level in a temporary variable and assign it after
        // validation
        level = lvl;
    }

    // actual game controls
    if (input.pressed(Button::RIGHT) || input.pressed(Button::LEFT)) {
        int8_t dir = input.pressed(Button::LEFT) ? -1 : 1;

        // if just pressed, immediatly move
        if (input.justPressed(Button::RIGHT) ||
            input.justPressed(Button::LEFT)) {
            side_ms = 0;
            if (canPlace(piece_x + dir, piece_y, piece)) piece_x += dir;
        } else {
            // if pressed and held, move at an interval
            side_ms += delta_ms;
            if (side_ms >= 90) {
                side_ms = 0;
                if (canPlace(piece_x + dir, piece_y, piece)) piece_x += dir;
            }
        }
    } else {
        side_ms = 0;
    }

    // rotate already has the 'error' handling
    if (input.justPressed(Button::UP)) rotate();
    if (input.justPressed(Button::A)) {
        hardDrop();
        return;
    }

    // if user holds the DOWN, increase drop speed
    if (input.pressed(Button::DOWN)) {
        move_ms += delta_ms;
        // move it down at 20Hz
        if (move_ms >= 50) {
            move_ms = 0;
            stepDown();
        }
    }
    // only use normal gravity if not accelerated
    else {
        move_ms = 0;
        drop_ms += delta_ms;
        // dropInterval gives interval depending on level
        if (drop_ms >= dropInterval()) {
            drop_ms = 0;
            stepDown();
        }
    }
}

uint32_t Tetris::dropInterval() const { return 1000 - (9 * level); }

void Tetris::stepDown() {
    if (canPlace(piece_x, piece_y + 1, piece)) {
        piece_y += 1;
    } else {
        lock();
    }
}

void Tetris::hardDrop() {
    while (canPlace(piece_x, piece_y + 1, piece)) {
        piece_y += 1;
    }
    lock();
}

void Tetris::lock() {
    // loop over every block in the matrix
    for (uint8_t row = 0; row < 4; row++) {
        for (uint8_t col = 0; col < 4; col++) {
            // skip the non-occupied ones
            // it matters because otherwise it would overwrite stuff
            if (piece[row][col] == 0) continue;
            // write it to the board
            board[piece_y + row][piece_x + col] = piece[row][col];
        }
    }

    findFullRows();
    removeFullRows();
    spawnPiece();
}

void Tetris::findFullRows() {
    full_rows = 0;
    for (uint8_t r = 0; r < BOARD_ROWS; r++) {
        bool full = true;
        for (uint8_t c = 0; c < BOARD_COLS; c++) {
            if (board[r][c] == 0) {
                full = false;
                break;
            }
        }
        // turn the bit at position r to 1
        if (full) full_rows |= (1UL << r);
    }
}

void Tetris::removeFullRows() {
    // write pointer starts at the bottom
    int8_t write_row = BOARD_ROWS - 1;

    // from bottom to top
    for (int8_t r = BOARD_ROWS - 1; r >= 0; r--) {
        // skip full rows
        if (full_rows & (1UL << r)) continue;

        // copy the row only if not already in place
        if (write_row != r)
            for (int8_t c = 0; c < BOARD_COLS; c++)
                board[write_row][c] = board[r][c];

        // next iteration is the row higher
        write_row--;
    }

    // zero out the leftover row on the top
    // (the rows from 0..write_row)
    for (int8_t r = 0; r <= write_row; r++)
        for (int8_t c = 0; c < BOARD_COLS; c++) board[r][c] = 0;

    full_rows = 0;
}

void Tetris::spawnPiece() {
    for (uint8_t r = 0; r < 4; r++) {
        for (uint8_t c = 0; c < 4; c++) {
            piece[r][c] = next_piece[r][c];
        }
    }
    piece_type = next_type;

    rotation = 0;
    piece_x = 4;
    piece_y = 0;

    next_type = esp_random() % 7;

    for (uint8_t r = 0; r < 4; r++) {
        for (uint8_t c = 0; c < 4; c++) {
            next_piece[r][c] = PIECES[next_type][0][r][c];
        }
    }

    if (!canPlace(piece_x, piece_y, piece)) {
        status = Status::GameOver;
    }
}

bool Tetris::canPlace(int8_t x, int8_t y, const uint8_t shape[4][4]) const {
    for (uint8_t row = 0; row < 4; row++) {
        for (uint8_t col = 0; col < 4; col++) {
            // ignore and skip empty cells
            if (shape[row][col] == 0) continue;

            int8_t board_x = x + col;
            int8_t board_y = y + row;

            // reject if out of bounds
            if (board_x < 0 || board_x >= BOARD_COLS) return false;
            if (board_y < 0 || board_y >= BOARD_ROWS) return false;
            // reject if space is already occupied
            if (board[board_y][board_x] != 0) return false;
        }
    }
    return true;
}

void Tetris::rotate() {
    uint8_t candidate = (rotation + 1) % 4;
    const uint8_t (*shape)[4] = PIECES[piece_type][candidate];

    // offsets in case a shape collides with something and needs to move a bit
    // they are in a specific order
    static const int8_t offsets[6][2] = {{0, 0},  {-1, 0}, {1, 0},
                                         {0, -1}, {-2, 0}, {2, 0}};

    for (uint8_t i = 0; i < 6; i++) {
        int8_t ox = piece_x + offsets[i][0];
        int8_t oy = piece_y + offsets[i][1];

        // check each offset
        if (canPlace(ox, oy, shape)) {
            piece_x = ox;
            piece_y = oy;
            rotation = candidate;

            // copy new shape into piece
            for (uint8_t r = 0; r < 4; r++)
                for (uint8_t c = 0; c < 4; c++) piece[r][c] = shape[r][c];

            return;
        }
        // if none fit, do nothing
    }
}
