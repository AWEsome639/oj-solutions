#include <bits/stdc++.h>
using namespace std;

struct BIT {
    int n;
    vector<int> t;
    BIT(int n) : n(n), t(n + 2, 0) {}
    void add(int i) { for (; i <= n; i += i & -i) t[i]++; }
    int query(int i) { int s = 0; for (; i > 0; i -= i & -i) s += t[i]; return s; }
};

int compress(vector<long long> &v) {
    vector<long long> u = v;
    sort(u.begin(), u.end());
    u.erase(unique(u.begin(), u.end()), u.end());
    for (auto &x : v) x = lower_bound(u.begin(), u.end(), x) - u.begin() + 1;
    return (int)u.size();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n, p;
    cin >> n >> p;
    vector<long long> a(n + 1), d(n + 1), s(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        d[i] = a[i] - i;
        s[i] = a[i] + i;
    }
    vector<long long> dc(n + 1), sc(n + 1);
    for (int i = 1; i <= n; i++) { dc[i] = d[i]; sc[i] = s[i]; }
    int nd = compress(dc), ns = compress(sc);

    vector<int> beat(n + 1, 0);

    if (p == 1) {
        BIT bitD(nd), bitS(ns);
        for (int i = 1; i <= n; i++) {
            beat[i] += bitD.query((int)dc[i] - 1);
            bitD.add((int)dc[i]);
        }
        for (int i = n; i >= 1; i--) {
            beat[i] += bitS.query((int)sc[i] - 1);
            bitS.add((int)sc[i]);
        }
    } else {
        BIT bitD(nd), bitS(ns);
        for (int i = 1; i <= n; i++) { bitD.add((int)dc[i]); bitS.add((int)sc[i]); }
        for (int i = 1; i <= n; i++) {
            int cd = bitD.query((int)dc[i] - 1);
            int cs = bitS.query((int)sc[i] - 1);
            beat[i] = max(cd, cs);
        }
    }
    for (int i = 1; i <= n; i++) cout << beat[i] + 1 << "\n";
    return 0;
}
// Time: O(n log n), Memory: O(n)
