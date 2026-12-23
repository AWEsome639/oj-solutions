#include <bits/stdc++.h>
using namespace std;
static char S[1000005];
int main() {
    if (scanf("%s", S) != 1) return 0;
    int L = (int)strlen(S);
    int first[26], last[26];
    for (int i = 0; i < 26; ++i) { first[i] = -1; last[i] = -1; }
    for (int i = 0; i < L; ++i) {
        int c = S[i] - 'A';
        if (c >= 0 && c < 26) {
            if (first[c] == -1) first[c] = i;
            last[c] = i;
        }
    }
    int Q;
    scanf("%d", &Q);
    string out;
    out.reserve((size_t)Q * 6);
    while (Q--) {
        char X, Y;
        scanf(" %c %c", &X, &Y);
        int x = X - 'A', y = Y - 'A';
        bool ok = (x >= 0 && x < 26 && y >= 0 && y < 26 && first[x] != -1 && last[y] != -1 && first[x] < last[y]);
        out += ok ? "YA\n" : "TIDAK\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
