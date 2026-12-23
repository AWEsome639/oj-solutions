#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n;
        cin >> n;
        vector<int> a(n);
        for (int i = 0; i < n; ++i) {
            string name;
            int p;
            cin >> name >> p;
            a[i] = p;
        }
        // Optimal: sort preferences, assign place i+1 to the i-th smallest.
        sort(a.begin(), a.end());
        long long badness = 0;
        for (int i = 0; i < n; ++i) {
            long long diff = (long long)a[i] - (long long)(i + 1);
            if (diff < 0) diff = -diff;
            badness += diff;
        }
        cout << badness << "\n";
    }
    return 0;
}
