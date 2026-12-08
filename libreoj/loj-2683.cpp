// LOJ-2683 [BalticOI 2013] Palindrome-Free Numbers
//
// Task: count x in [L, R] whose decimal representation contains no palindromic
// substring of length >= 2.  0 <= L <= R <= 10^18.
//
// Lemma 1. A decimal string contains a palindromic substring of length >= 2 iff it
//   contains one of length 2 or 3.
// Proof. Let s[l..r] be a palindrome of length k >= 2.  If k is even, its two middle
//   characters are equal (palindrome symmetry), giving a length-2 palindrome.  If k is
//   odd and k >= 3, its three middle characters s[m-1], s[m], s[m+1] satisfy
//   s[m-1] = s[m+1], giving a length-3 palindrome.  So forbidding "aa" and "aba" is
//   equivalent to forbidding every palindrome of length >= 2.
//
// Lemma 2. By Lemma 1, a digit string is valid iff for every position i:
//   (i >= 1) d[i] != d[i-1]   and   (i >= 2) d[i] != d[i-2].
//   These two conditions are exactly "no length-2 palindrome" and "no length-3
//   palindrome".
//
// Algorithm.  Let F(N) be the number of valid x in [0, N]; the answer is
// F(R) - F(L-1), and F(N) = 0 for N < 0.  F is computed by a digit DP over the
// decimal digits of N.  State: (position, tight, started, last digit, second last
// digit).  Leading zeros are not digits: until the first nonzero digit no condition
// applies, and the path that never starts represents the number 0, which is valid.
// After the number has started, a digit c may be appended iff c differs from the last
// digit and from the second last digit (Lemma 2).
//
// Why every integer is counted exactly once: a non-negative integer has a unique
// decimal representation, so the unique path without leading zeros (or the all-zero
// path for 0) is the only path representing it.  The DP adds one at every leaf, hence
// counts exactly the valid integers in [0, N].
//
// Complexity: O(D * 10) transitions per call with D <= 19 digits; memory O(D * 11 * 11).
// Closed form check (used in testing): for k >= 1, F(10^k - 1) = 10 +
// sum_{L=2..k} 81 * 8^(L-2) = 10 + 81*(8^(k-1)-1)/7, because exactly 9 one-digit
// numbers are valid and 9*9*8^(L-2) L-digit numbers are valid for L >= 2.

#include <algorithm>
#include <cstdio>

int n;      // number of decimal digits of the current upper bound
int d[20];  // digits of the upper bound, most significant first

static const int STATES = 20 * 2 * 2 * 11 * 11;
long long memo[STATES];

// State index: last two digits are stored shifted by +1, 0 meaning "does not exist".
static int stateId(int pos, int tight, int started, int p1, int p2) {
    return ((((pos * 2 + tight) * 2 + started) * 11 + p1) * 11 + p2);
}

long long dfs(int pos, int tight, int started, int p1, int p2) {
    if (pos == n) return 1;
    long long &res = memo[stateId(pos, tight, started, p1, p2)];
    if (res != -1) return res;
    res = 0;
    int hi = tight ? d[pos] : 9;
    for (int c = 0; c <= hi; ++c) {
        int nt = (tight && c == hi) ? 1 : 0;
        if (!started) {
            if (c == 0) res += dfs(pos + 1, nt, 0, 0, 0);       // still a leading zero
            else res += dfs(pos + 1, nt, 1, c + 1, 0);          // first real digit
        } else {
            if (c == p1 - 1) continue;                          // would form "cc"
            if (p2 != 0 && c == p2 - 1) continue;               // would form "c?c"
            res += dfs(pos + 1, nt, 1, c + 1, p1);
        }
    }
    return res;
}

long long countUpTo(long long x) {
    if (x < 0) return 0;
    n = 0;
    if (x == 0) {
        d[n++] = 0;
    } else {
        while (x > 0) {
            d[n++] = static_cast<int>(x % 10);
            x /= 10;
        }
    }
    std::reverse(d, d + n);
    std::fill(memo, memo + STATES, -1LL);
    return dfs(0, 1, 0, 0, 0);
}

int main() {
    long long L, R;
    if (std::scanf("%lld %lld", &L, &R) != 2) return 0;
    std::printf("%lld\n", countUpTo(R) - countUpTo(L - 1));
    return 0;
}
