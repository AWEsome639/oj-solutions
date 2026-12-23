#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (true) {
        int n;
        if (!(cin >> n)) break;   // end of input
        if (n == -1) break;       // sentinel

        vector<int> a(n);
        long long sum = 0;
        for (int i = 0; i < n; ++i) {
            cin >> a[i];
            sum += a[i];
        }

        // total candies must be evenly splittable among the packets
        if (sum % n != 0) {
            cout << -1 << "\n";
            continue;
        }

        long long avg = sum / n;
        long long moves = 0;
        for (int i = 0; i < n; ++i) {
            if (a[i] > avg) moves += a[i] - avg;
        }
        cout << moves << "\n";
    }

    return 0;
}
