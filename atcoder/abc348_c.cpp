#include <bits/stdc++.h>
using namespace std;

// ABC348 C: For each color, the worst bean we can get is the one with the
// minimum deliciousness of that color. We choose the color maximizing that
// minimum, so the answer is max over colors of min deliciousness per color.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    cin >> N;
    unordered_map<long long, long long> minDel;
    minDel.reserve((size_t)N * 2);
    for (int i = 0; i < N; ++i) {
        long long A, C;
        cin >> A >> C;
        auto it = minDel.find(C);
        if (it == minDel.end()) minDel.emplace(C, A);
        else if (A < it->second) it->second = A;
    }
    long long ans = 0;
    for (const auto& entry : minDel) ans = max(ans, entry.second);
    cout << ans << '\n';
    return 0;
}
