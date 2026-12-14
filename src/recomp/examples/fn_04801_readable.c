/*
 * fn_04801_readable.c - READABILITY EXPERIMENT, not behavior-preserving.
 *
 * Plain-C reading of fn_04801 (linear 0x04801): given one 16-bit word,
 * return 1 if it is a backslash (0x5C) or a forward slash (0x2F), else 0.
 *
 * This drops the recomp fidelity guarantees that the verified version in
 * src/recomp/examples/fn_04801_clean.c keeps: no flag effects, no stack
 * effects (the saved BP word, ret 2), and no CS/segment setup. It cannot
 * stand in for fn_04801 in the dispatch table. Not linked into the game.
 *
 * The name is_path_separator (now is_path_separator_plain, see below) is inferred from the function's observed
 * behavior (it checks whether a 16-bit word is a backslash or a forward
 * slash), not from any symbol or debug info.
 *
 * Renamed is_path_separator_plain on 2026-12-14, when the verified fn_04801
 * landed in the game as is_path_separator. The experiment stays as history.
 */
#include <stdint.h>

uint16_t is_path_separator_plain(uint16_t word)
{
    return (word == 0x5C || word == 0x2F) ? 1 : 0;   /* '\\' or '/' */
}
