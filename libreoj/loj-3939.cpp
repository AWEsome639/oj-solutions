#include <bits/stdc++.h>
using namespace std;

int n;
vector<long long> bit;
vector<long long> vals;

void add(int idx, long long delta) {
    for (++idx; idx < (int)bit.size(); idx += idx & -idx) bit[idx] += delta;
}

int kth(long long k) {
    int pos = 0;
    int logn = 1;
    while ((1 << logn) < (int)bit.size()) ++logn;
    for (int pw = 1 << logn; pw > 0; pw >>= 1) {
        if (pos + pw < (int)bit.size() && bit[pos + pw] < k) {
            pos += pw;
            k -= bit[pos];
        }
    }
    return pos;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    vector<long long> v(n), a(n);
    for (int i = 0; i < n; ++i) {
        cin >> v[i] >> a[i];
        vals.push_back(v[i]);
    }
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int m = vals.size();
    bit.assign(m + 2, 0);
    long long total = 0;
    for (int i = 0; i < n; ++i) {
        int idx = lower_bound(vals.begin(), vals.end(), v[i]) - vals.begin();
        add(idx, a[i]);
        total += a[i];
        long long rank = (total + 1) / 2;
        int pos = kth(rank);
        cout << vals[pos] << '\n';
    }
    return 0;
}
// Time: O(n log n), Memory: O(n)
