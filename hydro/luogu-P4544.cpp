#include <bits/stdc++.h>
using namespace std;

struct Store {
    int x;
    int f;
    long long c;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int K, E, N;
    if (!(cin >> K >> E >> N)) return 0;

    vector<Store> stores(N);
    for (int i = 0; i < N; ++i) {
        cin >> stores[i].x >> stores[i].f >> stores[i].c;
        if (stores[i].f > K) stores[i].f = K;
    }

    sort(stores.begin(), stores.end(), [](const Store &a, const Store &b) {
        return a.x < b.x;
    });

    // Virtual store at home: no feed for sale, no buying needed.
    stores.push_back({E, 0, 0});

    const long long INF = (1LL << 62);
    vector<long long> dp(K + 1, INF), ndp(K + 1, INF), base(K + 1, INF);
    vector<int> q(K + 1);

    dp[0] = 0;
    int prevX = 0;

    for (const Store &s : stores) {
        long long dist = s.x - prevX;

        // Cost before buying at this store after travelling with k tons.
        for (int k = 0; k <= K; ++k) {
            if (dp[k] >= INF / 2) {
                base[k] = INF;
            } else {
                base[k] = dp[k] + dist * 1LL * k * k;
            }
        }

        int head = 0, tail = 0;
        long long price = s.c;

        for (int j = 0; j <= K; ++j) {
            if (base[j] < INF / 2) {
                long long value = base[j] - 1LL * j * price;
                while (head < tail) {
                    int last = q[tail - 1];
                    long long lastValue = base[last] - 1LL * last * price;
                    if (lastValue >= value) {
                        --tail;
                    } else {
                        break;
                    }
                }
                q[tail++] = j;
            }

            int lowest = j - s.f;
            while (head < tail && q[head] < lowest) ++head;

            if (head < tail) {
                int k = q[head];
                ndp[j] = 1LL * j * price + (base[k] - 1LL * k * price);
            } else {
                ndp[j] = INF;
            }
        }

        dp.swap(ndp);
        prevX = s.x;
    }

    cout << dp[K] << '\n';
    return 0;
}
