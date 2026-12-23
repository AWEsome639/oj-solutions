#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct Item {
    int price, value;
};

int main() {
    // Fast input
    const int BUFFER_SIZE = 1 << 20;
    char buffer[BUFFER_SIZE], *p = buffer, *end = buffer;
    auto readInt = [&]() -> int {
        while (p == end || (*p < '0' || *p > '9') && *p != '-') {
            if (p == end) {
                end = buffer + fread(buffer, 1, BUFFER_SIZE, stdin);
                p = buffer;
            } else {
                ++p;
            }
        }
        bool neg = false;
        if (*p == '-') {
            neg = true;
            ++p;
        }
        int x = 0;
        while (p != end && *p >= '0' && *p <= '9') {
            x = x * 10 + (*p - '0');
            ++p;
        }
        return neg ? -x : x;
    };
    auto readChar = [&]() -> char {
        while (p == end || (*p != 'A' && *p != 'B')) {
            if (p == end) {
                end = buffer + fread(buffer, 1, BUFFER_SIZE, stdin);
                p = buffer;
            } else {
                ++p;
            }
        }
        return *p++;
    };

    // Input
    int n = readInt(), a = readInt(), b = readInt();
    vector<Item> typeA, typeB;
    for (int i = 0; i < n; ++i) {
        int v = readInt(), p = readInt();
        char c = readChar();
        if (c == 'A' && p <= a) {
            typeA.push_back({p, v});
        } else if (c == 'B' && p <= b) {
            typeB.push_back({p, v});
        }
    }

    // Helper function to calculate the best single and pair values for a type
    auto calculateBest = [](vector<Item>& items, int budget) -> pair<ll, ll> {
        if (items.empty()) return {0, 0};
        sort(items.begin(), items.end(), [](const Item& x, const Item& y) {
            return x.price < y.price;
        });
        int m = items.size();
        vector<ll> prefMax(m);
        prefMax[0] = items[0].value;
        for (int i = 1; i < m; ++i) {
            prefMax[i] = max(prefMax[i - 1], (ll)items[i].value);
        }
        ll bestSingle = 0, bestPair = 0;
        for (int i = 0; i < m; ++i) {
            if (items[i].price <= budget) {
                bestSingle = max(bestSingle, (ll)items[i].value);
            }
        }
        int ptr = m - 1;
        for (int j = 1; j < m; ++j) {
            ll limit = budget - items[j].price;
            while (ptr >= 0 && items[ptr].price > limit) {
                --ptr;
            }
            int r = min(j - 1, ptr);
            if (r >= 0) {
                bestPair = max(bestPair, (ll)items[j].value + prefMax[r]);
            }
        }
        return {bestSingle, bestPair};
    };

    // Calculate best values for type A and type B
    auto [bestA, bestAA] = calculateBest(typeA, a);
    auto [bestB, bestBB] = calculateBest(typeB, b);

    // Calculate the final answer
    ll result = max({0LL, bestA, bestB, bestAA, bestBB});
    if (bestA > 0 && bestB > 0) {
        result = max(result, bestA + bestB);
    }

    // Output the result
    printf("%lld\n", result);
    return 0;
}
