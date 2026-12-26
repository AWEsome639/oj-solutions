#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long N;
    int M;
    if (!(cin >> N >> M)) return 0;

    map<long long, pair<long long, long long>> bounds;
    for (int i = 0; i < M; i++) {
        long long x, y;
        char c;
        cin >> x >> y >> c;
        auto it = bounds.find(x);
        if (it == bounds.end()) {
            bounds[x] = {0, N};
            it = bounds.find(x);
        }
        if (c == 'B') {
            it->second.first = max(it->second.first, y);
        } else {
            it->second.second = min(it->second.second, y - 1);
        }
    }

    long long cur = N;
    for (auto &kv : bounds) {
        long long L = kv.second.first;
        long long U = kv.second.second;
        if (L > U) {
            cout << "No\n";
            return 0;
        }
        long long r = min(U, cur);
        if (r < L) {
            cout << "No\n";
            return 0;
        }
        cur = r;
    }

    cout << "Yes\n";
    return 0;
}
