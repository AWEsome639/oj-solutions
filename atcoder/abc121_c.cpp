#include <bits/stdc++.h>
using namespace std;

// Structure to store price and available cans for each store
struct Store {
    long long price;
    long long cans;
};

int main() {
    // Fast IO
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    long long M;
    cin >> N >> M;

    vector<Store> stores(N);
    for (int i = 0; i < N; ++i) {
        cin >> stores[i].price >> stores[i].cans;
    }

    // Sort stores by price ascending
    sort(stores.begin(), stores.end(), [](const Store &a, const Store &b) {
        return a.price < b.price;
    });

    long long total_cost = 0;
    long long cans_needed = M;

    for (int i = 0; i < N && cans_needed > 0; ++i) {
        long long buy = min(cans_needed, stores[i].cans);
        total_cost += buy * stores[i].price;
        cans_needed -= buy;
    }

    cout << total_cost << '\n';
    return 0;
}
