#include <bits/stdc++.h>
// LOPOV - Lopov
// 0/1 Knapsack with at most one item per bag, maximize total value

using namespace std;

typedef long long ll;
typedef pair<int, int> pii;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K;
    cin >> N >> K;

    vector<pii> jewels(N); // {mass, value}
    for (int i = 0; i < N; ++i) {
        cin >> jewels[i].first >> jewels[i].second;
    }

    vector<int> bags(K);
    for (int i = 0; i < K; ++i) {
        cin >> bags[i];
    }

    // Sort jewels by mass ascending
    sort(jewels.begin(), jewels.end());
    // Sort bags by capacity ascending
    sort(bags.begin(), bags.end());

    // Use a max-heap to always pick the most valuable available jewel
    priority_queue<int> pq;
    ll total = 0;
    int j = 0;
    for (int i = 0; i < K; ++i) {
        // For each bag, add all jewels that fit into it
        while (j < N && jewels[j].first <= bags[i]) {
            pq.push(jewels[j].second);
            ++j;
        }
        // Take the most valuable jewel that fits
        if (!pq.empty()) {
            total += pq.top();
            pq.pop();
        }
    }

    cout << total << '\n';
    return 0;
}
