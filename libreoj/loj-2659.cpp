#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    int n;
    scanf("%d", &n);
    vector<ll> wx(n), wy(n), rx(n), ry(n);
    ll sumWx = 0, sumWy = 0, sumRx = 0, sumRy = 0;
    for (int i = 0; i < n; i++) {
        scanf("%lld %lld", &wx[i], &wy[i]);
        sumWx += wx[i]; sumWy += wy[i];
    }
    for (int i = 0; i < n; i++) {
        scanf("%lld %lld", &rx[i], &ry[i]);
        sumRx += rx[i]; sumRy += ry[i];
    }
    vector<int> wOrder(n), rOrder(n);
    for (int i = 0; i < n; i++) wOrder[i] = i;
    for (int i = 0; i < n; i++) rOrder[i] = i;
    sort(wOrder.begin(), wOrder.end(), [&](int a, int b) {
        return wx[a] > wx[b];
    });
    sort(rOrder.begin(), rOrder.end(), [&](int a, int b) {
        return rx[a] > rx[b];
    });
    multimap<ll, int> avail;
    vector<int> matchR(n, -1);
    int ptr = 0;
    bool ok = true;
    for (int wi : wOrder) {
        while (ptr < n && rx[rOrder[ptr]] >= wx[wi]) {
            avail.insert(make_pair(ry[rOrder[ptr]], rOrder[ptr]));
            ptr++;
        }
        auto it = avail.upper_bound(wy[wi]);
        if (it == avail.begin()) { ok = false; break; }
        --it;
        matchR[wi] = it->second;
        avail.erase(it);
    }
    ll total = sumRx - sumWx + sumWy - sumRy;
    printf("%lld\n", total);
    for (int i = 0; i < n; i++) {
        printf("%d %d\n", i + 1, matchR[i] + 1);
    }
    (void)ok;
    return 0;
}
// Time: O(n log n), Memory: O(n)
