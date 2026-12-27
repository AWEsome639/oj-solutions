#include <bits/stdc++.h>
using namespace std;

long long toAll(const vector<int>& config, int k, int target) {
    if (k == 0) return 0;
    if (config[k] == target) return toAll(config, k - 1, target);
    int s = config[k];
    int aux = 6 - s - target;
    return toAll(config, k - 1, aux) + (1LL << (k - 1));
}

long long fromAll(const vector<int>& final, int k, int source) {
    if (k == 0) return 0;
    if (final[k] == source) return fromAll(final, k - 1, source);
    int target = final[k];
    int aux = 6 - source - target;
    return (1LL << (k - 1)) + fromAll(final, k - 1, aux);
}

long long solve(const vector<int>& init, const vector<int>& final, int k) {
    if (k == 0) return 0;
    if (init[k] == final[k]) return solve(init, final, k - 1);
    int aux = 6 - init[k] - final[k];
    return toAll(init, k - 1, aux) + 1 + fromAll(final, k - 1, aux);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    while (cin >> N && N != 0) {
        vector<int> init(N + 1), final(N + 1);
        for (int i = 1; i <= N; ++i) cin >> init[i];
        for (int i = 1; i <= N; ++i) cin >> final[i];
        cout << solve(init, final, N) << '\n';
    }
    return 0;
}
