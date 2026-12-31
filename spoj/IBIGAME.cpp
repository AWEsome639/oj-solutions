#include <bits/stdc++.h>
using namespace std;

static signed char memo[64][64]; // 0 unknown, 1 win, 2 lose

bool win(long long a, long long b) {
    if (a < 2 && b < 2) return false;
    if (memo[a][b]) return memo[a][b] == 1;
    bool r = false;
    for (long long x = 2; x <= 4; x++) {
        if (a >= x && !win(a - x, b + 1)) r = true;
        if (b >= x && !win(a + 1, b - x)) r = true;
    }
    memo[a][b] = r ? 1 : 2;
    return r;
}

int main() {
    memset(memo, 0, sizeof(memo));
    // precompute solid table on 0..31 (recursion may grow up to 62)
    for (int a = 0; a < 32; a++)
        for (int b = 0; b < 32; b++) win(a, b);
    static signed char tab[32][32];
    for (int a = 0; a < 32; a++)
        for (int b = 0; b < 32; b++) {
            if (a < 2 && b < 2) tab[a][b] = 2;
            else tab[a][b] = memo[a][b] ? memo[a][b] : 2;
        }

    int T;
    if (scanf("%d", &T) != 1) return 0;
    std::string out;
    out.reserve((size_t)T * 8);
    while (T--) {
        long long a, b;
        scanf("%lld %lld", &a, &b);
        long long ra = a >= 16 ? 16 + (a - 16) % 8 : a;
        long long rb = b >= 16 ? 16 + (b - 16) % 8 : b;
        int st = tab[ra][rb];
        out += (st == 2) ? "Farael\n" : "Ziya\n";
    }
    fputs(out.c_str(), stdout);
    return 0;
}
