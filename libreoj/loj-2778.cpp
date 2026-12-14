#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;

int main() {
    int N, M, K;
    if (scanf("%d %d %d", &N, &M, &K) != 3) return 0;
    vector<string> s(N);
    for (int i = 0; i < N; i++) {
        static char buf[4105];
        scanf("%s", buf);
        s[i] = buf;
    }

    mt19937_64 rng(20261212ULL);
    vector<ull> w(N);
    ull sumW = 0;
    for (int i = 0; i < N; i++) {
        w[i] = rng();
        sumW += w[i];
    }

    // D[j][c]: sum of weights of rows whose j-th character is c
    vector<array<ull, 4>> D(M);
    for (int j = 0; j < M; j++) {
        D[j].fill(0);
    }
    auto cid = [](char ch) {
        if (ch == 'A') return 0;
        if (ch == 'C') return 1;
        if (ch == 'G') return 2;
        return 3; // T
    };
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            D[j][cid(s[i][j])] += w[i];
        }
    }

    vector<int> survivors;
    for (int i = 0; i < N; i++) {
        ull S = 0;
        for (int j = 0; j < M; j++) {
            int ci = cid(s[i][j]);
            for (int c = 0; c < 4; c++) {
                if (c != ci) S += D[j][c];
            }
        }
        ull target = (ull)K * (sumW - w[i]);
        if (S == target) survivors.push_back(i);
    }

    // Exact verification against every other row.
    for (int idx : survivors) {
        bool ok = true;
        for (int j = 0; j < N && ok; j++) {
            if (j == idx) continue;
            int d = 0;
            for (int k = 0; k < M; k++) {
                if (s[idx][k] != s[j][k]) {
                    d++;
                    if (d > K) break;
                }
            }
            if (d != K) ok = false;
        }
        if (ok) {
            printf("%d\n", idx + 1);
            return 0;
        }
    }
    return 0;
}
