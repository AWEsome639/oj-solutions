#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    // Accepted intervals, kept disjoint, ordered by start (and end).
    set<pair<int, int> > s;

    string op;
    for (int i = 0; i < n; ++i) {
        if (!(cin >> op)) break;
        if (op == "A" || op == "a") {
            int l, r;
            cin >> l >> r;
            if (l > r) swap(l, r);

            int cnt = 0;
            set<pair<int, int> >::iterator it = s.lower_bound(make_pair(l, INT_MIN));
            if (it != s.begin()) {
                set<pair<int, int> >::iterator jt = it;
                --jt;
                if (jt->second >= l) {
                    s.erase(jt);
                    ++cnt;
                }
            }
            it = s.lower_bound(make_pair(l, INT_MIN));
            while (it != s.end() && it->first <= r) {
                it = s.erase(it);
                ++cnt;
            }
            s.insert(make_pair(l, r));
            cout << cnt << '\n';
        } else {
            cout << (long long)s.size() << '\n';
        }
    }
    return 0;
}
