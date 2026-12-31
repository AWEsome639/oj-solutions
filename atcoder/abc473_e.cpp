#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    long long K;
    if (!(cin >> N >> K)) return 0;
    vector<long long> pref(N + 1, 0);
    for (int i = 1; i <= N; i++) {
        long long a; cin >> a;
        pref[i] = (pref[i - 1] + a) % K;
    }
    unordered_map<long long, long long> best;
    best.reserve((size_t)N * 2 + 10);
    long long NEG = -1000000000LL;
    long long globalMax = 0; // dp[0] = 0
    best[0] = 0;
    for (int i = 1; i <= N; i++) {
        long long r = pref[i];
        long long cur = globalMax;
        auto it = best.find(r);
        if (it != best.end()) cur = max(cur, it->second + 1);
        auto it2 = best.find(r);
        if (it2 == best.end() || it2->second < cur) best[r] = cur;
        if (cur > globalMax) globalMax = cur;
    }
    cout << globalMax << "\n";
    return 0;
}
