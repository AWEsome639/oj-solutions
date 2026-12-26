#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Multiset to store the integers
    multiset<long long> S;

    int Q;
    cin >> Q;
    while (Q--) {
        int t;
        cin >> t;
        if (t == 1) {
            // Insert x
            long long x;
            cin >> x;
            S.insert(x);
        } else if (t == 2) {
            // Remove x up to c times
            long long x;
            int c;
            cin >> x >> c;
            // Find the first occurrence of x
            auto it = S.lower_bound(x);
            // Remove up to c occurrences
            while (c > 0 && it != S.end() && *it == x) {
                it = S.erase(it);
                --c;
            }
        } else if (t == 3) {
            // Output max - min
            long long mn = *S.begin();
            long long mx = *S.rbegin();
            cout << mx - mn << '\n';
        }
    }
    return 0;
}
