#!/usr/bin/env python3
"""End-to-end tests for the tic-tac-toe program."""

import difflib
import subprocess
import sys

INVALID = "Invalid move. Try again.\n"
PER_RUN_TIMEOUT_SECONDS = 2
WIN_LINES = (
    (0, 1, 2),
    (3, 4, 5),
    (6, 7, 8),
    (0, 3, 6),
    (1, 4, 7),
    (2, 5, 8),
    (0, 4, 8),
    (2, 4, 6),
)


def render_board(board):
    rows = []
    for start in (0, 3, 6):
        rows.append(
            " {} | {} | {}".format(
                board[start], board[start + 1], board[start + 2]
            )
            + "\n"
        )
    return rows[0] + "---+---+---\n" + rows[1] + "---+---+---\n" + rows[2]


def prompt(player):
    return "Player {}, choose a position (1-9):\n".format(player)


def winning_mark(board):
    for a, b, c in WIN_LINES:
        if board[a] in "XO" and board[a] == board[b] == board[c]:
            return board[a]
    return None


def expected_transcript(attempts):
    """Build the exact output expected for the supplied input attempts.

    Each attempt is (raw_line, value). value is None for text the input
    function rejects, or the integer passed to place_mark. If all attempts
    are consumed without a terminal result, the expected transcript ends
    with the prompt printed before the next read hits EOF.
    """
    board = ["."] * 9
    player = "X"
    output = [render_board(board)]
    finished = False

    for _raw, value in attempts:
        output.append(prompt(player))
        if value is None:
            output.append(INVALID)
            continue
        if value < 1 or value > 9 or board[value - 1] != ".":
            output.append(INVALID)
            continue

        board[value - 1] = player
        output.append(render_board(board))
        winner = winning_mark(board)
        if winner is not None:
            output.append("{} wins!\n".format(winner))
            finished = True
            break
        if "." not in board:
            output.append("Draw!\n")
            finished = True
            break
        player = "O" if player == "X" else "X"

    if not finished:
        output.append(prompt(player))
    return "".join(output)


def build_input(attempts, final_newline=True, extra_input=""):
    if not attempts:
        return extra_input
    text = "\n".join(raw for raw, _value in attempts)
    if final_newline or extra_input:
        text += "\n"
    return text + extra_input


def normalize(text):
    text = text.replace("\r\n", "\n").replace("\r", "\n")
    return "\n".join(line.rstrip(" \t") for line in text.split("\n"))


def make_cases():
    cases = []

    cases.append(
        {
            "name": "valid game: X wins the top row",
            "attempts": [("1", 1), ("4", 4), ("2", 2), ("5", 5), ("3", 3)],
        }
    )
    cases.append(
        {
            "name": "valid game: O wins the top row",
            "attempts": [("4", 4), ("1", 1), ("5", 5), ("2", 2), ("7", 7), ("3", 3)],
        }
    )
    cases.append(
        {
            "name": "valid game: draw after nine moves",
            "attempts": [
                ("9", 9),
                ("8", 8),
                ("7", 7),
                ("6", 6),
                ("5", 5),
                ("3", 3),
                ("4", 4),
                ("1", 1),
                ("2", 2),
            ],
        }
    )
    cases.append(
        {
            "name": "valid game: X wins on the ninth move",
            "attempts": [
                ("1", 1),
                ("2", 2),
                ("3", 3),
                ("4", 4),
                ("5", 5),
                ("6", 6),
                ("8", 8),
                ("7", 7),
                ("9", 9),
            ],
        }
    )
    cases.append(
        {
            "name": "accepted input: whitespace, sign, and leading zero",
            "attempts": [
                (" 1 ", 1),
                ("+4", 4),
                ("02", 2),
                ("5", 5),
                ("0003", 3),
            ],
        }
    )
    cases.append(
        {
            "name": "accepted input: line of exactly 127 characters",
            "attempts": [("0" * 126 + "1", 1)],
        }
    )
    cases.append(
        {
            "name": "invalid input: retry with the same player and board",
            "attempts": [
                ("5", 5),
                ("10", 10),
                ("0", 0),
                ("-1", -1),
                ("abc", None),
                ("", None),
                ("   ", None),
                ("1abc", None),
                ("1 2", None),
                ("999999999999999999999", None),
                ("5", 5),
                ("1", 1),
                ("1", 1),
                ("2", 2),
                ("4", 4),
                ("8", 8),
            ],
        }
    )
    cases.append(
        {
            "name": "invalid input: an overlong line is rejected once and discarded",
            "attempts": [
                ("0" * 127 + "9", None),
                ("5", 5),
            ],
        }
    )
    cases.append(
        {
            "name": "EOF: no input",
            "attempts": [],
            "final_newline": False,
        }
    )
    cases.append(
        {
            "name": "EOF: after one valid move",
            "attempts": [("5", 5)],
        }
    )
    cases.append(
        {
            "name": "EOF: after invalid input",
            "attempts": [("abc", None)],
        }
    )
    cases.append(
        {
            "name": "EOF: accepted line without a final newline",
            "attempts": [("5", 5)],
            "final_newline": False,
        }
    )
    cases.append(
        {
            "name": "EOF: rejected line without a final newline",
            "attempts": [("abc", None)],
            "final_newline": False,
        }
    )
    cases.append(
        {
            "name": "terminal: extra input is ignored",
            "attempts": [("1", 1), ("4", 4), ("2", 2), ("5", 5), ("3", 3)],
            "extra_input": "9\nabc\n2\n",
        }
    )
    return cases


def run_program(executable, input_text):
    try:
        completed = subprocess.run(
            [executable],
            input=input_text.encode("ascii"),
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            timeout=PER_RUN_TIMEOUT_SECONDS,
        )
    except subprocess.TimeoutExpired:
        return None, None, "timed out after {} seconds".format(
            PER_RUN_TIMEOUT_SECONDS
        )
    except OSError as error:
        return None, None, "could not run executable: {}".format(error)
    stdout = completed.stdout.decode("utf-8", errors="replace")
    stderr = completed.stderr.decode("utf-8", errors="replace")
    return completed.returncode, stdout, stderr


def show_diff(expected, actual):
    diff = list(
        difflib.unified_diff(
            expected.splitlines(keepends=True),
            actual.splitlines(keepends=True),
            fromfile="expected",
            tofile="actual",
            n=2,
        )
    )
    for line in diff[:60]:
        sys.stderr.write(line)
        if not line.endswith("\n"):
            sys.stderr.write("\n")
    if len(diff) > 60:
        sys.stderr.write("... diff truncated after 60 lines ...\n")


def main(argv):
    if len(argv) != 2:
        print("usage: python3 tests/run_tests.py EXECUTABLE", file=sys.stderr)
        return 2

    executable = argv[1]
    failures = 0
    cases = make_cases()

    for case in cases:
        attempts = case["attempts"]
        input_text = build_input(
            attempts,
            case.get("final_newline", True),
            case.get("extra_input", ""),
        )
        expected = normalize(expected_transcript(attempts))
        code, stdout, stderr = run_program(executable, input_text)

        if code is None:
            failures += 1
            print("FAIL [{}]\n  {}".format(case["name"], stderr), file=sys.stderr)
            continue
        actual = normalize(stdout)
        if code != 0 or actual != expected:
            failures += 1
            print("FAIL [{}]".format(case["name"]), file=sys.stderr)
            if code != 0:
                print("  exit code: expected 0, got {}".format(code), file=sys.stderr)
            if actual != expected:
                print("  output differs:", file=sys.stderr)
                show_diff(expected, actual)
            if stderr:
                print("  program stderr:", file=sys.stderr)
                print(stderr, file=sys.stderr)

    if failures:
        print(
            "{} of {} end-to-end tests failed.".format(failures, len(cases)),
            file=sys.stderr,
        )
        return 1
    print("All {} end-to-end tests passed.".format(len(cases)))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
