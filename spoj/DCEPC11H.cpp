#include <bits/stdc++.h>
using namespace std;

// Compute mex (minimum excludant) of a set
int mex(const unordered_set<int>& s) {
    for (int i = 0;; ++i)
        if (!s.count(i)) return i;
}

int main() {
    // Precompute Grundy numbers up to 300
    const int MAXN = 300;
    vector<int> g(MAXN + 1, 0);
    for (int n = 1; n <= MAXN; ++n) {
        unordered_set<int> s;
        // Remove one pin at position i
        for (int i = 0; i < n; ++i) {
            int left = i;
            int right = n - 1 - i;
            s.insert(g[left] ^ g[right]);
        }
        // Remove two adjacent pins at position i and i+1
        for (int i = 0; i < n - 1; ++i) {
            int left = i;
            int right = n - 2 - i;
            s.insert(g[left] ^ g[right]);
        }
        g[n] = mex(s);
    }
    // For n >= 71, Grundy numbers repeat every 12
    vector<int> period(12);
    for (int i = 0; i < 12; ++i) {
        period[i] = g[71 + i];
    }

    int T;
    cin >> T;
    while (T--) {
        long long N;
        cin >> N;
        int grundy;
        if (N < 300) {
            grundy = g[N];
        } else {
            grundy = period[(N - 71) % 12];
        }
        cout << (grundy ? "Alice" : "Bob") << '\n';
    }
    return 0;
}
