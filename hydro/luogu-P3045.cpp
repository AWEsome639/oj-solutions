#include <bits/stdc++.h>
using namespace std;

struct Cow {
    long long p, c;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K;
    long long M;
    if (!(cin >> N >> K >> M)) return 0;

    vector<Cow> cow(N);
    for (int i = 0; i < N; ++i) {
        cin >> cow[i].p >> cow[i].c;
    }

    vector<int> order(N);
    for (int i = 0; i < N; ++i) order[i] = i;

    sort(order.begin(), order.end(), [&](int x, int y) {
        if (cow[x].c != cow[y].c) return cow[x].c < cow[y].c;
        return cow[x].p < cow[y].p;
    });

    vector<char> bought(N, 0);

    // Extra money needed to take a coupon away from a currently couponed cow.
    priority_queue<long long, vector<long long>, greater<long long> > refund;

    int answer = 0;
    int initial = min(N, K);

    // Buy the K cows with the smallest coupon prices.
    for (int t = 0; t < initial; ++t) {
        int id = order[t];
        if (M < cow[id].c) {
            cout << answer << '\n';
            return 0;
        }
        M -= cow[id].c;
        bought[id] = 1;
        ++answer;
        refund.push(cow[id].p - cow[id].c);
    }

    // Unbought cows, ordered by full price and by coupon price.
    priority_queue<pair<long long, int>,
                   vector<pair<long long, int> >,
                   greater<pair<long long, int> > > byP, byC;

    for (int i = 0; i < N; ++i) {
        if (!bought[i]) {
            byP.push(make_pair(cow[i].p, i));
            byC.push(make_pair(cow[i].c, i));
        }
    }

    while (true) {
        while (!byP.empty() && bought[byP.top().second]) byP.pop();
        while (!byC.empty() && bought[byC.top().second]) byC.pop();

        long long best = (1LL << 62);
        int type = -1;

        // Option 1: buy the cheapest unbought cow at full price.
        if (!byP.empty()) {
            best = byP.top().first;
            type = 1;
        }

        // Option 2: move a coupon to the cheapest unbought cow by coupon price.
        if (!refund.empty() && !byC.empty()) {
            long long cost = refund.top() + byC.top().first;
            if (cost < best) {
                best = cost;
                type = 2;
            }
        }

        if (type == -1 || best > M) break;

        M -= best;
        ++answer;

        if (type == 1) {
            int id = byP.top().second;
            byP.pop();
            bought[id] = 1;
        } else {
            refund.pop();
            int id = byC.top().second;
            byC.pop();
            bought[id] = 1;
            refund.push(cow[id].p - cow[id].c);
        }
    }

    cout << answer << '\n';
    return 0;
}
