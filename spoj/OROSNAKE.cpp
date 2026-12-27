#include <bits/stdc++.h>
using namespace std;

vector<int> seq[16];

void gen(int n) {
    vector<int> a(2 * n + 2, 0);
    vector<int> s;
    function<void(int,int)> db = [&](int t, int p) {
        if (t > n) {
            if (n % p == 0) {
                for (int j = 1; j <= p; ++j) s.push_back(a[j]);
            }
        } else {
            a[t] = a[t - p];
            db(t + 1, p);
            for (int j = a[t - p] + 1; j <= 1; ++j) {
                a[t] = j;
                db(t + 1, t);
            }
        }
    };
    db(1, 1);
    seq[n] = s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    for (int n = 1; n <= 15; ++n) gen(n);

    int n, k;
    while (cin >> n >> k) {
        if (n == 0 && k == 0) break;
        int len = 1 << n;
        int val = 0;
        for (int j = 0; j < n; ++j) {
            val = val * 2 + seq[n][(k + j) % len];
        }
        cout << val << '\n';
    }
    return 0;
}
