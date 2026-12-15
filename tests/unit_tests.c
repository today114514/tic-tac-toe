#include <limits.h>
#include <stdio.h>
#include <string.h>

int place_mark(char board[9], int position, char mark);
char check_winner(const char board[9]);
int is_board_full(const char board[9]);

static int checks = 0;
static int failures = 0;

static void expect_int(const char *name, int actual, int expected) {
    checks++;
    if (actual != expected) {
        failures++;
        fprintf(stderr, "FAIL %s: expected %d, got %d\n", name, expected, actual);
    }
}

static void expect_char(const char *name, char actual, char expected) {
    checks++;
    if (actual != expected) {
        failures++;
        fprintf(stderr, "FAIL %s: expected byte %d, got byte %d\n", name,
                (int) (unsigned char) expected, (int) (unsigned char) actual);
    }
}

static void expect_board(const char *name, const char board[9], const char expected[9]) {
    int i;

    checks++;
    for (i = 0; i < 9; i++) {
        if (board[i] != expected[i]) {
            failures++;
            fprintf(stderr,
                    "FAIL %s: square %d expected '%c' (byte %d), "
                    "got '%c' (byte %d)\n",
                    name, i + 1, expected[i], (int) (unsigned char) expected[i], board[i],
                    (int) (unsigned char) board[i]);
            return;
        }
    }
}

static void empty_board(char board[9]) {
    int i;

    for (i = 0; i < 9; i++) {
        board[i] = '.';
    }
}

/*
 * Fill board by alternating X and O according to positions in moves.
 * This only arranges test data; it does not call any function under test.
 */
static void board_from_moves(char board[9], const char *moves) {
    int i;
    char mark = 'X';

    empty_board(board);
    for (i = 0; moves[i] != '\0'; i++) {
        board[moves[i] - '1'] = mark;
        mark = (mark == 'X') ? 'O' : 'X';
    }
}

static void test_place_mark_accepts_empty_square(void) {
    static const char marks[] = {'X', 'O'};
    int position;
    int m;

    for (position = 1; position <= 9; position++) {
        for (m = 0; m < 2; m++) {
            char board[9];
            char expected[9];
            char name[96];
            int result;

            empty_board(board);
            empty_board(expected);
            expected[position - 1] = marks[m];
            snprintf(name, sizeof name, "place_mark(%c, %d) on empty board", marks[m], position);

            result = place_mark(board, position, marks[m]);
            expect_int(name, result, 1);
            expect_board(name, board, expected);
        }
    }

    {
        char board[9];
        char expected[9];
        int result;

        board_from_moves(board, "1526");
        memcpy(expected, board, sizeof expected);
        expected[8] = 'X';
        result = place_mark(board, 9, 'X');
        expect_int("place_mark(X, 9) on a game in progress", result, 1);
        expect_board("place_mark(X, 9) changes only square 9", board, expected);
    }
}

static void test_place_mark_rejects_occupied_square(void) {
    static const char marks[] = {'X', 'O'};
    int position;
    int m;

    for (position = 1; position <= 9; position++) {
        for (m = 0; m < 2; m++) {
            char board[9];
            char expected[9];
            char name[96];
            char attempt = (marks[m] == 'X') ? 'O' : 'X';
            int result;

            empty_board(board);
            board[position - 1] = marks[m];
            memcpy(expected, board, sizeof expected);
            snprintf(name, sizeof name, "place_mark(%c, %d) on occupied square", attempt, position);

            result = place_mark(board, position, attempt);
            expect_int(name, result, 0);
            expect_board(name, board, expected);
        }
    }
}

static void test_place_mark_rejects_out_of_range(void) {
    static const int positions[] = {INT_MIN, -100, -1, 0, 10, 11, 100, INT_MAX};
    char board[9];
    char expected[9];
    int i;

    board_from_moves(board, "1526");
    memcpy(expected, board, sizeof expected);

    for (i = 0; i < (int) (sizeof positions / sizeof positions[0]); i++) {
        char name[96];
        int result;

        snprintf(name, sizeof name, "place_mark(X, %d) out of range", positions[i]);
        result = place_mark(board, positions[i], 'X');
        expect_int(name, result, 0);
        expect_board(name, board, expected);
    }
}

struct winner_case {
    const char *name;
    const char *moves;
    char winner;
};

static void test_check_winner(void) {
    static const struct winner_case cases[] = {
        {"X wins top row", "14253", 'X'},           {"X wins middle row", "1243576", 'X'},
        {"X wins bottom row", "124385967", 'X'},    {"X wins left column", "1235467", 'X'},
        {"X wins middle column", "1324568", 'X'},   {"X wins right column", "123457689", 'X'},
        {"X wins main diagonal", "123456879", 'X'}, {"X wins anti-diagonal", "1234567", 'X'},
        {"O wins top row", "415273", 'O'},          {"O wins middle row", "12347586", 'O'},
        {"O wins bottom row", "12374859", 'O'},     {"O wins left column", "21345697", 'O'},
        {"O wins middle column", "12346578", 'O'},  {"O wins right column", "12435689", 'O'},
        {"O wins main diagonal", "21346579", 'O'},  {"O wins anti-diagonal", "12436587", 'O'}};
    char board[9];
    int i;

    for (i = 0; i < (int) (sizeof cases / sizeof cases[0]); i++) {
        board_from_moves(board, cases[i].moves);
        expect_char(cases[i].name, check_winner(board), cases[i].winner);
    }

    empty_board(board);
    expect_char("check_winner(empty board)", check_winner(board), '\0');

    board_from_moves(board, "1526");
    expect_char("check_winner(board in progress)", check_winner(board), '\0');

    board_from_moves(board, "987653412");
    expect_char("check_winner(full draw)", check_winner(board), '\0');
}

static void test_is_board_full(void) {
    char board[9];
    int missing;

    empty_board(board);
    expect_int("is_board_full(empty board)", is_board_full(board), 0);

    board_from_moves(board, "1526");
    expect_int("is_board_full(board in progress)", is_board_full(board), 0);

    board_from_moves(board, "987653412");
    expect_int("is_board_full(full draw)", is_board_full(board), 1);
    for (missing = 0; missing < 9; missing++) {
        char name[96];
        int result;

        board_from_moves(board, "987653412");
        board[missing] = '.';
        snprintf(name, sizeof name, "is_board_full(full board missing square %d)", missing + 1);
        result = is_board_full(board);
        expect_int(name, result, 0);
    }

    board_from_moves(board, "123456879");
    expect_int("is_board_full(full winning board)", is_board_full(board), 1);
}

int main(void) {
    test_place_mark_accepts_empty_square();
    test_place_mark_rejects_occupied_square();
    test_place_mark_rejects_out_of_range();
    test_check_winner();
    test_is_board_full();

    if (failures != 0) {
        fprintf(stderr, "%d of %d unit checks failed.\n", failures, checks);
        return 1;
    }
    printf("All %d unit checks passed.\n", checks);
    return 0;
}
