// DISTO - Streets of distortion
// Meteor at (r,c): Chebyshev distance d = max(|i-r|,|j-c|), multiplier m = max(1,5-d).
// On overlap, keep the GREATEST multiplier. Output char (ascii * mult) mod 93 + 33.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, K;
    if (scanf("%d %d", &N, &K) != 2) return 0;

    vector<string> a(N);
    vector<vector<int>> mult(N, vector<int>(N, 1));

    for (int i = 0; i < N; i++) {
        string row;
        row.reserve(N);
        while ((int)row.size() < N) {
            int c = getchar();
            if (c == ' ' || c == '\n' || c == '\r' || c == '\t' || c == '\f' || c == '\v') continue;
            row.push_back((char)c);
        }
        a[i] = row;
    }

    for (int k = 0; k < K; k++) {
        int r, c;
        scanf("%d %d", &r, &c);
        r--; c--;
        int r0 = max(0, r - 4), r1 = min(N - 1, r + 4);
        int c0 = max(0, c - 4), c1 = min(N - 1, c + 4);
        for (int i = r0; i <= r1; i++) {
            for (int j = c0; j <= c1; j++) {
                int d = max(abs(i - r), abs(j - c));
                int m = 5 - d;
                if (m < 1) m = 1;
                if (m > mult[i][j]) mult[i][j] = m;
            }
        }
    }

    string out;
    out.reserve(N * N * 2);
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            int v = (int)a[i][j] * mult[i][j];
            out.push_back((char)(v % 93 + 33));
            out.push_back(j == N - 1 ? '\n' : ' ');
        }
    }
    fputs(out.c_str(), stdout);
    return 0;
}
