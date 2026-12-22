#include <bits/stdc++.h>
using namespace std;

vector<int> fatnums;

bool is_fat(int n) {
    int sum = 0, prod = 1, m = n;
    while (m) {
        int d = m % 10;
        sum += d;
        prod *= d;
        m /= 10;
    }
    return sum == prod;
}

void precompute() {
    // All single digit numbers 1 to 9 are fat
    for (int i = 1; i <= 9; ++i) fatnums.push_back(i);
    // Check rest up to 1e7
    for (int i = 10; i <= 10000000; ++i) {
        if (is_fat(i)) fatnums.push_back(i);
    }
}

int main() {
    ios::sync_with_stdio(0); cin.tie(0);
    precompute();
    int t; cin >> t;
    while (t--) {
        int a, b;
        cin >> a >> b;
        if (a > b) swap(a, b);
        auto l = lower_bound(fatnums.begin(), fatnums.end(), a);
        auto r = upper_bound(fatnums.begin(), fatnums.end(), b);
        bool first = true;
        for (auto it = l; it != r; ++it) {
            if (!first) cout << ' ';
            cout << *it;
            first = false;
        }
        cout << '\n';
    }
    return 0;
}