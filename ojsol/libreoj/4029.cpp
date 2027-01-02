#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n), b(n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    for (int i = 0; i < n; ++i) cin >> b[i];

    // ord[k]: departure order of the k-th arriving train (1-indexed)
    vector<int> ord(n + 1);
    for (int i = 0; i < n; ++i) ord[a[i]] = b[i];

    // In one stack departure orders must be decreasing; minimum number of
    // decreasing subsequences equals the length of the LIS.
    vector<int> tail;
    for (int k = 1; k <= n; ++k) {
        int x = ord[k];
        auto it = lower_bound(tail.begin(), tail.end(), x);
        if (it == tail.end()) tail.push_back(x);
        else *it = x;
    }
    cout << tail.size() << '\n';
    return 0;
}
