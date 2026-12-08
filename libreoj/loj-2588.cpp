/*
 * LOJ #2588  "NOIP 2009" Lurker (Qian Fu Zhe)
 * displayId = 2588, API problemId = 2588 (verified through meta of getProblem).
 * Input/output: standard IO, checker "lines", no file IO, no subtasks.
 * Constraints: every string consists of upper-case A-Z only, length 1..100,
 *              line 1 and line 2 have equal length.
 *
 * Problem restated.
 *   Line 1 is an encrypted message E, line 2 is the original message O of the
 *   same length, line 3 is another encrypted message T.  The cipher maps each
 *   plain letter x to exactly one cipher letter f(x), and different plain
 *   letters must get different cipher letters (f is injective).  The observed
 *   positions give the relation R = { (O[i], E[i]) }.  The deciphering stops
 *   with "Failed" iff
 *     (state 2) some plain letter never occurs in O, or
 *     (state 3) the observed relation violates the cipher rules.
 *   Otherwise translate T by the inverse mapping and print the plain text.
 *
 * Algorithm.
 *   Keep toCipher[x] = f(x) and fromCipher[y] = f^{-1}(y), both initialised
 *   to -1.  Scan the observed pairs once:
 *     - if x already had a different cipher letter, contradiction;
 *     - if y already came from a different plain letter, contradiction
 *       (this is exactly "different plain letters need different ciphers").
 *   Then require toCipher[x] != -1 for all 26 plain letters (state 2).
 *   Finally translate T with fromCipher.
 *
 * Why it is correct.
 *   (1) R is a set of pairs, so scanning all positions is exactly "scan the
 *       original message"; each position contributes one required pair.
 *   (2) After the scan, toCipher is a partial function and fromCipher is its
 *       partial inverse.  A violation of either rule makes some array entry
 *       disagree with a later pair, and the scan flags it.  Conversely, if no
 *       flag fires, every position is consistent with the final arrays, so R
 *       is a partial injective function in both directions.
 *   (3) If all 26 plain letters were seen, the domain of toCipher is all of
 *       A..Z.  An injective map from a 26-element set into the 26-element set
 *       of cipher letters is a bijection, hence fromCipher is total on A..Z
 *       and equals f^{-1}.  Translation of any cipher letter is therefore
 *       well defined and unique.
 *   (4) If a plain letter is missing, the statement's state 2 forces Failed;
 *       we check it after the consistency scan, and both conditions lead to
 *       the same output "Failed", so the order is irrelevant.
 *
 * Complexity: O(|E| + |T| + 26) time, O(1) extra memory.
 *
 * Edge cases covered by explicit tests:
 *   - same plain letter mapping to two different cipher letters;
 *   - two different plain letters mapping to the same cipher letter;
 *   - one or more of the 26 plain letters absent from line 2;
 *   - T containing every letter, T of length 1, T equal to a single letter;
 *   - identity cipher (plain letter may map to itself);
 *   - inconsistent pair appearing only in the last position of the message.
 *
 * ASCII only, standard IO.
 */
#include <cstdio>
#include <cstring>
#include <cctype>
#include <cmath>

static char encMsg[128];  /* line 1: encrypted text */
static char rawMsg[128];  /* line 2: corresponding plain text */
static char askMsg[128];  /* line 3: encrypted text to translate */

int main() {
    if (scanf("%127s", encMsg) != 1) return 0;
    if (scanf("%127s", rawMsg) != 1) return 0;
    if (scanf("%127s", askMsg) != 1) return 0;

    int toCipher[26];    /* toCipher[x] = cipher letter of plain x, or -1 */
    int fromCipher[26];  /* fromCipher[y] = plain letter of cipher y, or -1 */
    for (int i = 0; i < 26; ++i) {
        toCipher[i] = -1;
        fromCipher[i] = -1;
    }

    int len = (int)strlen(encMsg);
    int lenRaw = (int)strlen(rawMsg);
    if (len != lenRaw) {  /* guaranteed equal by the statement; defensive only */
        printf("Failed\n");
        return 0;
    }

    int bad = 0;
    for (int i = 0; i < len; ++i) {
        int x = rawMsg[i] - 'A';
        int y = encMsg[i] - 'A';
        if (x < 0 || x >= 26 || y < 0 || y >= 26) {  /* defensive: input is A-Z */
            bad = 1;
            break;
        }
        if (toCipher[x] != -1 && toCipher[x] != y) {  /* x has two cipher letters */
            bad = 1;
            break;
        }
        if (fromCipher[y] != -1 && fromCipher[y] != x) {  /* y has two sources */
            bad = 1;
            break;
        }
        toCipher[x] = y;
        fromCipher[y] = x;
    }
    if (bad) {
        printf("Failed\n");
        return 0;
    }

    /* State 2: every plain letter A..Z must occur in line 2. */
    for (int x = 0; x < 26; ++x) {
        if (toCipher[x] == -1) {
            printf("Failed\n");
            return 0;
        }
    }

    /* Complete bijection: fromCipher is total, so each cipher letter is known. */
    for (int i = 0; askMsg[i] != '\0'; ++i) {
        int y = askMsg[i] - 'A';
        if (y < 0 || y >= 26 || fromCipher[y] == -1) {  /* defensive */
            printf("Failed\n");
            return 0;
        }
        putchar('A' + fromCipher[y]);
    }
    putchar('\n');
    return 0;
}
