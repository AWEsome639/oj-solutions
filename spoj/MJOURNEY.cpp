#include <bits/stdc++.h>
using namespace std;

struct Pig {
    long long w;
    int idx;
};

struct Village {
    long long q;
    int idx;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long t;
    cin >> n >> t;

    vector<Pig> pigs(n);
    for (int i = 0; i < n; ++i) {
        cin >> pigs[i].w;
        pigs[i].idx = i;
    }

    vector<long long> d(n), p(n);
    for (int i = 0; i < n; ++i) cin >> d[i];
    for (int i = 0; i < n; ++i) cin >> p[i];

    vector<Village> villages(n);
    for (int i = 0; i < n; ++i) {
        villages[i].q = p[i] - t * d[i];
        villages[i].idx = i;
    }

    sort(pigs.begin(), pigs.end(), [](const Pig& a, const Pig& b) {
        return a.w < b.w;
    });

    sort(villages.begin(), villages.end(), [](const Village& a, const Village& b) {
        return a.q < b.q;
    });

    vector<int> ans(n);
    for (int i = 0; i < n; ++i) {
        ans[villages[i].idx] = pigs[i].idx + 1;
    }

    for (int i = 0; i < n; ++i) {
        if (i) cout << ' ';
        cout << ans[i];
    }
    cout << '\n';

    return 0;
}
