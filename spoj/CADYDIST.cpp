#include <bits/stdc++.h>
using namespace std;

// Greedy: match the largest class with the cheapest candy.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    while (cin >> n && n != 0) {
        vector<long long> c(n), p(n);
        for (int i = 0; i < n; ++i) cin >> c[i];
        for (int i = 0; i < n; ++i) cin >> p[i];

        sort(c.begin(), c.end());                 // classes ascending
        sort(p.begin(), p.end(), greater<long long>()); // prices descending

        long long total = 0;
        for (int i = 0; i < n; ++i) {
            total += c[i] * p[i];
        }
        cout << total << "\n";
    }
    return 0;
}
