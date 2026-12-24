#include <bits/stdc++.h>
using namespace std;
int main() {
    const int LIM = 1000000;
    vector<char> win(LIM + 1, 0);
    int squares[1001], nsq = 0;
    for (int k = 1; k * k <= LIM; ++k) squares[nsq++] = k * k;
    for (int n = 0; n <= LIM; ++n) {
        if (win[n]) continue;
        // n is losing, every n + square is winning
        for (int i = 0; i < nsq && n + squares[i] <= LIM; ++i) win[n + squares[i]] = 1;
    }
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int n;
        scanf("%d", &n);
        out += (win[n] ? "Win\n" : "Lose\n");
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
