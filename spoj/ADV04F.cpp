#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int N = 20;
    vector<int> dist(1 << N, -1);
    queue<int> q;

    int start = 0;
    for (int i = 1; i <= 4; ++i) start |= (1 << (i - 1));
    dist[start] = 0;
    q.push(start);

    auto encode = [&](const array<int,4>& a) {
        int mask = 0;
        for (int x : a) mask |= (1 << (x - 1));
        return mask;
    };

    auto decode = [&](int mask, array<int,4>& a) {
        int idx = 0;
        for (int i = 0; i < N; ++i) {
            if (mask & (1 << i)) a[idx++] = i + 1;
        }
    };

    while (!q.empty()) {
        int mask = q.front();
        q.pop();
        int d = dist[mask];
        array<int,4> a;
        decode(mask, a);

        for (int i = 0; i < 4; ++i) {
            int x = a[i];
            // move left
            if (x > 1) {
                int nx = x - 1;
                if (!(mask & (1 << (nx - 1)))) {
                    int nmask = mask ^ (1 << (x - 1)) ^ (1 << (nx - 1));
                    if (dist[nmask] == -1) {
                        dist[nmask] = d + 1;
                        q.push(nmask);
                    }
                }
            }
            // move right
            if (x < N) {
                int nx = x + 1;
                if (!(mask & (1 << (nx - 1)))) {
                    int nmask = mask ^ (1 << (x - 1)) ^ (1 << (nx - 1));
                    if (dist[nmask] == -1) {
                        dist[nmask] = d + 1;
                        q.push(nmask);
                    }
                }
            }
            // symmetric relative to other chips
            for (int j = 0; j < 4; ++j) {
                if (i == j) continue;
                int y = a[j];
                int nx = 2 * y - x;
                if (nx >= 1 && nx <= N && nx != x) {
                    if (!(mask & (1 << (nx - 1)))) {
                        int nmask = mask ^ (1 << (x - 1)) ^ (1 << (nx - 1));
                        if (dist[nmask] == -1) {
                            dist[nmask] = d + 1;
                            q.push(nmask);
                        }
                    }
                }
            }
        }
    }

    int T;
    cin >> T;
    while (T--) {
        array<int,4> a;
        for (int i = 0; i < 4; ++i) cin >> a[i];
        int mask = encode(a);
        cout << dist[mask] << '\n';
    }

    return 0;
}
