// MAGSUB1 - Lucifer and Magical Substrings
// A=1..Z=26; a character is "magical" when its value is prime.
// Answer = all substrings - substrings using only non-magical characters.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int primeOf[27];
    bool isPrime[27] = {false};
    for (int v = 2; v <= 26; ++v) {
        bool ok = true;
        for (int d = 2; d * d <= v; ++d) if (v % d == 0) { ok = false; break; }
        isPrime[v] = ok;
    }
    for (int v = 1; v <= 26; ++v) primeOf[v] = isPrime[v] ? 1 : 0;
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n;
        if (scanf("%d", &n) != 1) return 0;
        static char s[100005];
        scanf("%s", s);
        long long total = (long long)n * (n + 1) / 2;
        long long plain = 0;
        long long run = 0;
        for (int i = 0; i < n; ++i) {
            if (!primeOf[s[i] - 'A' + 1]) ++run;
            else { plain += run * (run + 1) / 2; run = 0; }
        }
        plain += run * (run + 1) / 2;
        printf("%lld\n", total - plain);
    }
    return 0;
}
