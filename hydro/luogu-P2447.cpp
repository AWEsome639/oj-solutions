#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1005;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    bitset<MAXN> basis[MAXN];
    bool has[MAXN];
    memset(has, 0, sizeof(has));

    int rank = 0;
    int firstK = 0;

    for (int k = 1; k <= M; ++k) {
        string s;
        int b;
        cin >> s >> b;

        bitset<MAXN> row;
        for (int i = 0; i < N; ++i) {
            if (s[i] == '1') row.set(i);
        }
        if (b == 1) row.set(N);

        for (int p = N - 1; p >= 0; --p) {
            if (!row.test(p)) continue;

            if (has[p]) {
                row ^= basis[p];
            } else {
                basis[p] = row;
                has[p] = true;
                ++rank;
                break;
            }
        }

        if (rank == N && firstK == 0) {
            firstK = k;
        }
    }

    if (rank < N) {
        cout << "Cannot Determine\n";
        return 0;
    }

    bool x[MAXN];
    memset(x, 0, sizeof(x));

    for (int p = 0; p < N; ++p) {
        bool val = basis[p].test(N);
        for (int j = 0; j < p; ++j) {
            if (basis[p].test(j) && x[j]) {
                val = !val;
            }
        }
        x[p] = val;
    }

    cout << firstK << '\n';
    for (int i = 0; i < N; ++i) {
        cout << (x[i] ? "?y7M#" : "Earth") << '\n';
    }

    return 0;
}
