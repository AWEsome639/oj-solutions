#include <cstdio>
#include <cstring>
#include <string>
#include <algorithm>
#include <cctype>
#include <iostream>
using namespace std;

static int cnt[26];

static void countLetters(const string &s, int c[26]) {
    for (int i = 0; i < 26; ++i) c[i] = 0;
    for (size_t i = 0; i < s.size(); ++i) {
        if (isalpha((unsigned char)s[i])) {
            int x = tolower((unsigned char)s[i]) - 'a';
            c[x]++;
        }
    }
}

// Build the lexicographically smallest palindrome for a non-negative count vector.
// Returns empty string if the vector cannot form a palindrome.
static string buildPalindrome(int v[26]) {
    int odd = 0, oddIdx = -1;
    for (int i = 0; i < 26; ++i) {
        if (v[i] < 0) return "";
        if (v[i] & 1) { odd++; oddIdx = i; }
    }
    if (odd > 1) return "";
    string half, center;
    for (int i = 0; i < 26; ++i) {
        half += string(v[i] / 2, (char)('a' + i));
    }
    if (odd == 1) center = string(1, (char)('a' + oddIdx));
    string rev = half;
    reverse(rev.begin(), rev.end());
    return half + center + rev;
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    getchar();
    while (T--) {
        string s1, s2;
        getline(cin, s1);
        getline(cin, s2);
        int a[26], b[26];
        countLetters(s1, a);
        countLetters(s2, b);

        bool same = true;
        for (int i = 0; i < 26; ++i) {
            if (a[i] != b[i]) { same = false; break; }
        }
        if (same) { printf("YES\n"); continue; }

        int d[26];
        for (int i = 0; i < 26; ++i) d[i] = a[i] - b[i];

        string best;
        bool has = false;

        // Option 1: append to s2, vector x = d (A has surplus over B).
        bool ok1 = true;
        for (int i = 0; i < 26; ++i) if (d[i] < 0) { ok1 = false; break; }
        if (ok1) {
            int v[26];
            for (int i = 0; i < 26; ++i) v[i] = d[i];
            string p = buildPalindrome(v);
            if (!p.empty()) {
                if (!has || p < best) { best = p; has = true; }
            }
        }

        // Option 2: append to s1, vector x = -d (B has surplus over A).
        bool ok2 = true;
        for (int i = 0; i < 26; ++i) if (d[i] > 0) { ok2 = false; break; }
        if (ok2) {
            int v[26];
            for (int i = 0; i < 26; ++i) v[i] = -d[i];
            string p = buildPalindrome(v);
            if (!p.empty()) {
                if (!has || p < best) { best = p; has = true; }
            }
        }

        if (has) printf("%s\n", best.c_str());
        else printf("NO LUCK\n");
    }
    return 0;
}
