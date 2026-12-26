#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    string out;
    while (t--) {
        int N;
        scanf("%d", &N);
        vector<pair<ll, ll> > raw(N);
        for (int i = 0; i < N; i++) {
            ll d, f;
            scanf("%lld %lld", &d, &f);
            raw[i] = make_pair(d, f);
        }
        ll L, P;
        scanf("%lld %lld", &L, &P);
        vector<pair<ll, ll> > stops;
        stops.reserve(N + 1);
        for (int i = 0; i < N; i++) {
            stops.push_back(make_pair(L - raw[i].first, raw[i].second));
        }
        sort(stops.begin(), stops.end());
        stops.push_back(make_pair(L, 0LL));
        priority_queue<ll> pq;
        ll fuel = P, prev = 0;
        int count = 0;
        bool ok = true;
        for (size_t i = 0; i < stops.size(); i++) {
            ll x = stops[i].first, f = stops[i].second;
            fuel -= (x - prev);
            prev = x;
            while (fuel < 0) {
                if (pq.empty()) { ok = false; break; }
                fuel += pq.top();
                pq.pop();
                count++;
            }
            if (!ok) break;
            if (x == L) break;
            pq.push(f);
        }
        if (!ok) out += "-1\n";
        else {
            out += to_string(count);
            out.push_back('\n');
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
