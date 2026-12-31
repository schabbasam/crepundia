
#include "tetris.h"

#include "pieces.h"
#include "shared/storage.h"

void Tetris::resetGame() {
    score = 0;
    level = 1;

    score_ms = 0;
    drop_ms = 0;
    move_ms = 0;

    rotation = 0;
    piece_x = 4;
    piece_y = 0;

    // reset each field on the board
    for (uint8_t r = 0; r < BOARD_ROWS; r++) {
        for (uint8_t c = 0; c < BOARD_COLS; c++) {
            board[r][c] = 0;
        }
    }

    // pick the first next piece
    next_type = esp_random() % 7;
    // TODO select a random next_piece here?
    spawnPiece();
}

void Tetris::enter() {
    high_score = loadHighScore("tetris");
    resetGame();
}

void Tetris::exit() {
    if (new_best) saveHighScore("tetris", high_score);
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
        level = 1 + score / 20;
        if (level > 99) level = 99;  // capped at 99
    }

    // actual game controls
    if (input.justPressed(Button::RIGHT) &&
        canPlace(piece_x + 1, piece_y, piece)) {
        piece_x += 1;
    }
    if (input.justPressed(Button::LEFT) &&
        canPlace(piece_x - 1, piece_y, piece)) {
        piece_x -= 1;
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

void Tetris::draw(Adafruit_SSD1306& display) const {}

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
