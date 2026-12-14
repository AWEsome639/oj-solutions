#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    int k, n;
    scanf("%d %d", &k, &n);
    vector<ll> cur(1, 0);
    for (int t = 0; t < k; t++) {
        int c;
        scanf("%d", &c);
        vector<ll> b(c);
        for (int i = 0; i < c; i++) scanf("%lld", &b[i]);
        sort(b.begin(), b.end(), greater<ll>());

        vector<ll> nxt;
        nxt.reserve(min((ll)n, (ll)cur.size() * c));
        priority_queue<tuple<ll,int,int>> pq;
        if (!cur.empty() && c > 0) pq.push(make_tuple(cur[0] + b[0], 0, 0));
        ll limit = min((ll)n, (ll)cur.size() * c);
        while ((ll)nxt.size() < limit && !pq.empty()) {
            tuple<ll,int,int> top = pq.top(); pq.pop();
            ll s = get<0>(top); int i = get<1>(top), j = get<2>(top);
            nxt.push_back(s);
            if (j == 0 && i + 1 < (int)cur.size())
                pq.push(make_tuple(cur[i+1] + b[0], i+1, 0));
            if (j + 1 < c)
                pq.push(make_tuple(cur[i] + b[j+1], i, j+1));
        }
        cur.swap(nxt);
    }
    for (int i = 0; i < n; i++) {
        printf("%lld%c", cur[i], i + 1 == n ? '\n' : ' ');
    }
    return 0;
}
// Time: O(n log n + sum c_i), Memory: O(n)
