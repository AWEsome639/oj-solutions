#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;
    vector<string> S(N);
    for (int i = 0; i < N; i++) cin >> S[i];
    unordered_set<string> banned;
    banned.reserve(M * 2);
    for (int i = 0; i < M; i++) {
        string t;
        cin >> t;
        banned.insert(t);
    }

    // total length of all S_i
    int sumLen = 0;
    for (auto &s : S) sumLen += (int)s.size();

    // try all permutations of the N strings
    vector<int> perm(N);
    iota(perm.begin(), perm.end(), 0);

    // we need to place at least one '_' between consecutive strings
    // total length = sumLen + (number of underscores)
    // number of underscores >= N-1, and total length <= 16
    // so max underscores = 16 - sumLen, min underscores = N-1

    do {
        // build the base string with exactly one '_' between each pair
        string base;
        for (int i = 0; i < N; i++) {
            if (i > 0) base += '_';
            base += S[perm[i]];
        }
        int baseLen = (int)base.size();
        if (baseLen > 16) continue;

        // we can add extra underscores at the gaps
        // gaps: after each S_i except the last, i.e., N-1 gaps
        // each gap currently has 1 underscore, we can add more
        // total extra underscores we can add: 16 - baseLen
        int extra = 16 - baseLen;

        // enumerate all distributions of extra underscores among N-1 gaps
        // use recursion or iterative method
        // N <= 8, so N-1 <= 7, extra <= 16
        // we can use a recursive function or nested loops
        // let's use a vector to hold the number of extra underscores per gap
        vector<int> gaps(N - 1, 0);

        // recursive lambda to try all distributions
        function<bool(int, int)> dfs = [&](int idx, int remaining) -> bool {
            if (idx == N - 1) {
                // all gaps assigned, build the string
                string X;
                for (int i = 0; i < N; i++) {
                    if (i > 0) {
                        // add 1 + gaps[i-1] underscores
                        X += string(1 + gaps[i - 1], '_');
                    }
                    X += S[perm[i]];
                }
                if ((int)X.size() < 3) return false;
                if (banned.find(X) == banned.end()) {
                    cout << X << '\n';
                    return true;
                }
                return false;
            }
            // try all possible extra underscores for this gap
            for (int k = 0; k <= remaining; k++) {
                gaps[idx] = k;
                if (dfs(idx + 1, remaining - k)) return true;
            }
            return false;
        };

        if (dfs(0, extra)) return 0;

    } while (next_permutation(perm.begin(), perm.end()));

    cout << -1 << '\n';
    return 0;
}
