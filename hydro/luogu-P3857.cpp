#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, M;
    // Read test cases until EOF.
    while (cin >> N >> M) {
        int lim = max(N, 1);
        vector<bitset<64> > piv(lim + 1);
        vector<char> used(lim + 1, 0);
        int rank = 0;

        for (int i = 0; i < M; ++i) {
            string s;
            cin >> s;
            bitset<64> cur;
            for (int j = 0; j < N && j < (int)s.size(); ++j)
                if (s[j] == 'O') cur.set(j);

            // Gaussian elimination over GF(2), pivot by highest set bit.
            for (int j = N - 1; j >= 0; --j) {
                if (!cur.test(j)) continue;
                if (used[j]) {
                    cur ^= piv[j];
                } else {
                    piv[j] = cur;
                    used[j] = 1;
                    ++rank;
                    break;
                }
            }
        }

        // Number of reachable patterns is 2^rank, taken modulo 2008.
        long long ans = 1 % 2008;
        for (int i = 0; i < rank; ++i) ans = ans * 2 % 2008;
        cout << ans << "\n";
    }
    return 0;
}
