// bzoj-P1640 [Usaco2007 Nov] Best Cow Line (ID 1190)
// Greedy from both ends: repeatedly take the smaller end of the current interval.
// When the two ends are equal, compare the interval from the inside out to decide.
// Output the lexicographically smallest sequence; wrap every 80 letters.
#include <cstdio>
#include <string>
using namespace std;

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    string s;
    s.reserve(N);
    char c;
    int got = 0;
    while (got < N && scanf(" %c", &c) == 1) {
        if (c >= 'A' && c <= 'Z') { s.push_back(c); got++; }
    }

    string ans;
    ans.reserve(N);
    int l = 0, r = (int)s.size() - 1;
    while (l <= r) {
        int i = l, j = r;
        while (i < j && s[i] == s[j]) { i++; j--; }
        if (s[i] <= s[j]) { ans.push_back(s[l]); l++; }
        else { ans.push_back(s[r]); r--; }
    }

    for (int k = 0; k < (int)ans.size(); k++) {
        putchar(ans[k]);
        if ((k + 1) % 80 == 0) putchar('\n');
    }
    if ((int)ans.size() % 80 != 0) putchar('\n');
    return 0;
}
