#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * Terminal two-player tic-tac-toe.
 *
 * Complete the three TODO functions below. The driver handles the board,
 * input, turns, and final result.
 */

int place_mark(char board[9], int position, char mark);
char check_winner(const char board[9]);
int is_board_full(const char board[9]);

/*
 * Places mark at position (1-9) if that square is empty.
 * Returns 1 on success and 0 when position is out of range or occupied.
 * On failure the board must remain unchanged.
 */
int place_mark(char board[9], int position, char mark) {
    if(position<1 || position>9){
        return 0;
    }
    if(board[position-1]!='.'){
        return 0;
    }
    board[position-1]=mark;
    return 1;
    /* TODO: validate the move, write the mark, and return the result. */
}

/*
 * Returns 'X' or 'O' if that player occupies a complete row, column, or
 * diagonal; returns '\0' otherwise. Only legal, reachable boards matter.
 */
char check_winner(const char board[9]) {
    static const int l[8][3]={
    {0,1,2},{3,4,5},{6,7,8},{0,3,6},{1,4,7},{2,5,8},{0,4,8},{2,4,6}
    }
    int i;
    for(i=0;i<8;i++){
        char mark=board[i][0];
        if((mark=='O' || mark=='X') && board[l[i][1]]==mark && board[l[i][2]]==mark){
            return mark;
        }
    }
    /* TODO: check the three rows, three columns, and two diagonals. */
    return '\0';
}

/*
 * Returns 1 when all nine squares are occupied, otherwise 0.
 * This function does not judge a winner.
 */
int is_board_full(const char board[9]) {
    int i;
    for(i=0;i<9;i++){
        if(board[i]=='.'){
            return 1;
        }
    }
    /* TODO: return whether any empty square remains. */
    return 0;
}

/*
 * The direct function tests define TTT_UNIT_TEST, which leaves out the
 * interactive driver; they provide their own main.
 */
#ifndef TTT_UNIT_TEST

static void print_board(const char board[9]) {
    int row;

    for (row = 0; row < 9; row += 3) {
        printf(" %c | %c | %c\n", board[row], board[row + 1], board[row + 2]);
        if (row < 6) {
            puts("---+---+---");
        }
    }
}

/*
 * Reads one line as a whole base-10 integer.
 * Returns 1 and stores the value in *position on success, 0 on invalid input,
 * and -1 at end of input. A valid line has at most 127 characters, not
 * counting the line ending, with optional surrounding whitespace, an optional
 * sign, and decimal digits that fit in int. The rest of an overlong line is
 * discarded.
 */
static int read_position(int *position) {
    char line[129];
    char *end;
    long value;
    int c;

    if (fgets(line, sizeof line, stdin) == NULL) {
        return -1;
    }

    if (strchr(line, '\n') == NULL) {
        c = getchar();
        if (c != EOF) {
            while (c != '\n' && c != EOF) {
                c = getchar();
            }
            return 0;
        }
        if (strlen(line) == sizeof line - 1) {
            return 0;
        }
    }

    errno = 0;
    value = strtol(line, &end, 10);
    if (end == line) {
        return 0;
    }
    while (isspace((unsigned char) *end)) {
        end++;
    }
    if (*end != '\0' || errno == ERANGE || value < INT_MIN || value > INT_MAX) {
        return 0;
    }

    *position = (int) value;
    return 1;
}

/*
 * Game driver: prints the initial board, prompts the current player for one
 * line per attempt, and prints one result at the end. Invalid input leaves the
 * board and player unchanged. EOF before a result exits with status 0.
 */
int main(void) {
    char board[9];
    char player = 'X';
    int i;

    for (i = 0; i < 9; i++) {
        board[i] = '.';
    }
    print_board(board);

    for (;;) {
        int position;
        int status;
        char winner;

        printf("Player %c, choose a position (1-9):\n", player);
        fflush(stdout);
        status = read_position(&position);

        if (status == -1) {
            return 0;
        }
        if (status == 0 || place_mark(board, position, player) == 0) {
            puts("Invalid move. Try again.");
            continue;
        }

        print_board(board);
        winner = check_winner(board);
        if (winner != '\0') {
            printf("%c wins!\n", winner);
            return 0;
        }
        if (is_board_full(board)) {
            puts("Draw!");
            return 0;
        }
        player = (player == 'X') ? 'O' : 'X';
    }
}

#endif
