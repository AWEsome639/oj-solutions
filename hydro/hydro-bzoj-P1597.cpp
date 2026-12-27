#include <bits/stdc++.h>
using namespace std;

struct Rect {
    long long l, w;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<Rect> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i].l >> a[i].w;
    }

    // sort by l ascending, w descending
    sort(a.begin(), a.end(), [](const Rect& x, const Rect& y) {
        if (x.l != y.l) return x.l < y.l;
        return x.w > y.w;
    });

    // remove dominated rectangles
    vector<Rect> b;
    long long max_w = 0;
    for (int i = n - 1; i >= 0; --i) {
        if (a[i].w > max_w) {
            b.push_back(a[i]);
            max_w = a[i].w;
        }
    }
    reverse(b.begin(), b.end());

    int m = (int)b.size();
    // b[0..m-1] has l increasing, w strictly decreasing

    // DP: f[i] = min_{0<=j<i} (f[j] + b[i].l * b[j].w)
    // lines: y = m*x + c, m = b[j].w, c = f[j], query at x = b[i].l
    // slopes b[j].w are decreasing, queries x increasing -> monotone CHT

    vector<long long> f(m + 1, 0);
    // deque of line indices (j)
    deque<int> dq;

    // add line for j=0: slope b[0].w, intercept f[0]=0
    dq.push_back(0);

    auto eval = [&](int j, long long x) -> long long {
        return b[j].w * x + f[j];
    };

    // check if line l2 is unnecessary between l1 and l3
    auto bad = [&](int l1, int l2, int l3) -> bool {
        // (f[l3]-f[l1])/(b[l1].w - b[l3].w) <= (f[l2]-f[l1])/(b[l1].w - b[l2].w)
        // cross multiply with positive denominators (b[l1].w > b[l2].w > b[l3].w)
        return (__int128)(f[l3] - f[l1]) * (b[l1].w - b[l2].w) <= (__int128)(f[l2] - f[l1]) * (b[l1].w - b[l3].w);
    };

    for (int i = 1; i <= m; ++i) {
        long long x = b[i - 1].l; // query for f[i]
        // pop front while next line is better
        while (dq.size() >= 2 && eval(dq[0], x) >= eval(dq[1], x)) {
            dq.pop_front();
        }
        f[i] = eval(dq.front(), x);

        // add new line for j=i (slope b[i].w, intercept f[i])
        // but only if i < m (we need b[i].w for future queries)
        if (i < m) {
            // remove last lines that become useless
            while (dq.size() >= 2 && bad(dq[dq.size() - 2], dq.back(), i)) {
                dq.pop_back();
            }
            dq.push_back(i);
        }
    }

    cout << f[m] << "\n";
    return 0;
}
