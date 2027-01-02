#include <iostream>
#include <set>
#include <vector>
#include <numeric>
using namespace std;

typedef long long ll;

static ll sumSet(const multiset<ll>& s) {
    return accumulate(s.begin(), s.end(), 0LL);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, d;
    while (cin >> n >> d) {
        if (n == 0 && d == 0) break;
        vector<ll> w(d);
        for (int i = 0; i < d; ++i) cin >> w[i];

        if (n == 1) {
            ll mn = w[0];
            for (int i = 1; i < d; ++i) mn = min(mn, w[i]);
            cout << mn << '\n';
            continue;
        }

        multiset<ll> s;
        for (int i = 0; i < d; ++i) s.insert(w[i]);
        while ((int)s.size() > n) s.erase(prev(s.end()));

        ll ans = (1LL << 60);
        for (int step = 0; step < n; ++step) {
            if ((int)s.size() == n) ans = min(ans, sumSet(s));
            ll x = *s.begin();
            if (n * x >= ans) break;
            s.erase(s.begin());
            for (int i = 0; i < d; ++i) s.insert(w[i] + x);
            while ((int)s.size() > n) s.erase(prev(s.end()));
        }
        cout << ans << '\n';
    }
    return 0;
}
